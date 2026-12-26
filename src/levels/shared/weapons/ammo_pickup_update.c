/* Updates an ammo pickup: tests collection, awards ammo, then homes in and fades out. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AmmoPickupUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x28];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x10];
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 pad_5D[0x3];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ s32 timer;
} AmmoPickupUpdateVars;

extern u8 g_item_slot_to_record[];
extern int g_item_ammo_counts[];
typedef struct {
    char pad_00[0x38]; s16 multiple_sound; s16 single_sound;
    char pad_3C[2]; s16 moby_class;
    char pad_40[0x4E]; u16 capacity;
    char pad_90[0x50];
} PickupResource;
extern WeaponRow g_weapon_l00_table[];

extern int g_hero_locked_flag[] __attribute__((sda));
extern int g_frame_l00_counter[] __attribute__((sda));
extern int g_sound_last_frame[] MACRO_ADDR;

extern void vec_store_helper(void *);
extern s32 cam_moby_update(void *);
extern float fast_vec_dist(void *,void *);
extern int fast_dec_word_timer(void *);
extern float math_fabs(float);
extern float vec_distance_xy(void *,void *);
extern float gravity_get_center_distance(void *);
extern int weapon_add_ammo(int,int);
extern void part_reset_effects(int,int,int);
extern void moby_set_state(void *,int,int);
extern void vec_clear_128(void *);
extern int subtract_integer_with_clamp(int);
extern int PlayMobySound(int,int,void *);
extern void FastVecSub(void *,void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern f32 ApproachValue(void *,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float FastVecLength(void *);
extern void DeleteMoby(void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_set_direction_with_complement(void *,void *,float);
extern void quaternion_to_rotation_basis(void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);
extern int spheres_intersect(void *,void *);
/* Per-frame update of a dropped pickup (ammo and similar). It picks up its item when the player is close and not full, plays the pickup sound, and while collected flies toward the player before disappearing. */
void AmmoPickupUpdate(Moby *moby)
{
    AmmoPickupUpdateVars *vars=moby->pvars;
    PickupResource *resource;
    int j,i,can_pick_up,changed,old_count,delta,sound;
    float speed,time_left,target_speed;
    float work[4] __attribute__((aligned(16)));
    float push[4] __attribute__((aligned(16)));
    float to_target[4] __attribute__((aligned(16)));
    float axis_cross[4] __attribute__((aligned(16)));
    float before[4] __attribute__((aligned(16)));
    float after[4] __attribute__((aligned(16)));
    float shift[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    char matrix[48] __attribute__((aligned(16)));
    switch(*(u8 *)((u8 *)moby + 0x20)) {
    case 0:
        *(u8 *)((u8 *)moby + 0x20)=1;
        for(j=0;j<56;j++) {
            resource=(PickupResource *)&g_weapon_l00_table[g_item_slot_to_record[j]].is_weapon;
            if(resource->moby_class==*(s16 *)((u8 *)moby + 0xaa))vars->unk_68=j;
        }
        break;
    case 1:
        if(vars->unk_5C==3 && (g_frame_l00_counter[0]&15)==(((int)moby>>8)&15)) {
            qzero(vars);vec_store_helper(vars->unk_10);vars->unk_5C=0;
        }
        qcopy(work,vars);
        cam_moby_update(moby);
        changed=0;
        if(fast_vec_dist(work,vars)>vars->unk_48*2.0f)changed=1;
        can_pick_up=1;
        if(vars->unk_5C||changed) {
            if(fast_dec_word_timer(&vars->timer)) {
                if(math_fabs(*(float *)((u8 *)moby + 0x18)-g_hero.motion.pos[2])>g_hero.reach_height)can_pick_up=0;
                else if(vec_distance_xy(moby->position,g_hero.motion.pos)>g_hero.reach_distance)can_pick_up=0;
            }
        } else {
            can_pick_up=0;
            if(math_fabs(*(float *)((u8 *)moby + 0x18)-g_hero.motion.pos[2])<g_hero.reach_height &&
               vec_distance_xy(moby->position,g_hero.motion.pos)<g_hero.reach_distance)vars->timer=3;
        }
        if(g_item_ammo_counts[vars->unk_68] >=
           g_weapon_l00_table[g_item_slot_to_record[vars->unk_68]].max_ammo)can_pick_up=0;
        if(g_hero_locked_flag[0]) {
            if(gravity_get_center_distance(moby->position)<vars->unk_78-2.0f)goto force_pickup;
        } else if(*(float *)((u8 *)moby + 0x18)<vars->unk_78-2.0f)goto force_pickup;
        if(!g_hero.quick_drops)goto check_enabled;
force_pickup:
        can_pick_up=1;
check_enabled:
        if(!g_hero.health.hp)can_pick_up=0;
        if(can_pick_up) {
            i=vars->unk_68;old_count=g_item_ammo_counts[i];
            weapon_add_ammo(i,vars->unk_60);
            if(old_count<g_item_ammo_counts[i]) {
                delta=g_item_ammo_counts[i]-old_count;
                if(delta==1) {
                    resource=(PickupResource *)&g_weapon_l00_table[g_item_slot_to_record[i]].is_weapon;
                    sound=resource->single_sound;
                } else {
                    resource=(PickupResource *)&g_weapon_l00_table[g_item_slot_to_record[i]].is_weapon;
                    sound=resource->multiple_sound;
                }
                part_reset_effects(sound,delta,-1);
            }
            moby_set_state(moby,2,-1);
            vars->unk_74=0.13333334f;
            vec_clear_128(vars);
            if(subtract_integer_with_clamp(g_frame_l00_counter[0]-g_sound_last_frame[0])>10) {
                PlayMobySound(0,0,moby);g_sound_last_frame[0]=g_frame_l00_counter[0];
            }
        }
        break;
    case 2:
        FastVecSub(work,moby->position,g_hero.motion.pos);
        matrix_mul_vec3(work,work,g_hero.inv_rot_matrix);
        target_speed=8.0f;
        if(work[2]>0.0f)target_speed=0.0f;
        ApproachValue(&vars->unk_74,target_speed,0.0066666668f);
        vec_scale_to_length(push,&g_hero.rot_matrix[8],vars->unk_74);
        FastVecAdd(moby->position,moby->position,push);
        FastVecAdd(moby->position,moby->position,g_hero.motion.platform_carry);
        speed=FastVecLength(vars);
        ApproachValue(&speed,1.0666667f,0.0066666668f);
        FastVecSub(to_target,g_hero.motion.body_center,moby->position);
        time_left=FastVecLength(to_target)/speed;
        if(time_left<30.0f)ApproachValue(&moby->scale,0.0f,*(float *)((u8 *)moby->pclass + 0x24)*0.033333335f);
        if(*(float *)((u8 *)moby + 0x2c)==0.0f) {DeleteMoby(moby);return;}
        if(time_left<=1.0f) {DeleteMoby(moby);return;}
        vec_scale_to_length(vars,to_target,speed);
        FastVecAdd(moby->position,moby->position,vars);
        FastVecCross(axis_cross,&g_hero.rot_matrix[8],vars);
        vec_set_direction_with_complement(axis_cross,axis_cross,0.087266475f);
        *(VecQuad *)up=0;up[2]=0.3f;
        matrix_mul_vec3(before,up,moby->rot_rows);
        quaternion_to_rotation_basis(axis_cross,matrix);
        multiply_matrix3x3(moby->rot_rows,matrix,moby->rot_rows);
        matrix_mul_vec3(after,up,moby->rot_rows);
        FastVecSub(shift,after,before);
        FastVecSub(moby->position,moby->position,shift);
        break;
    }
    if(*(u8 *)((u8 *)moby + 0x20)==1 && spheres_intersect(moby,g_hero.moby)) {
        *(u8 *)((u8 *)moby + 0x23)=*(u8 *)((u8 *)moby + 0x23)>36?*(u8 *)((u8 *)moby + 0x23)-4:36;
    } else {
        *(u8 *)((u8 *)moby + 0x23)=*(u8 *)((u8 *)moby + 0x23)<124?*(u8 *)((u8 *)moby + 0x23)+4:128;
    }
    if((s8)moby->alpha>=0)moby->flags|=0x2000;
    else moby->flags&=0xdfff;
}
