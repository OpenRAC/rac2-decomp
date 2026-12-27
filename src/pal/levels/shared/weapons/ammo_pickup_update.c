#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/ammo_pickup2784.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_item_ammo_counts[];
typedef struct {
    char pad_00[0x38]; s16 multiple_sound; s16 single_sound;
    char pad_3C[2]; s16 moby_class;
    char pad_40[0x4E]; u16 capacity;
    char pad_90[0x50];
} PickupResource;
extern int g_spherical_world_l00[] __attribute__((sda));
extern int g_level_frame_count_l00[] __attribute__((sda));
extern int g_sound_last_frame[] MACRO_ADDR;
extern s32 cam_moby_update_pal(void *);
extern int weapon_add_ammo(int,int);
extern void part_reset_effects_pal(int,int,int);
extern int spheres_intersect(void *,void *);

/* Per-frame update of a dropped pickup (ammo and similar). It picks up its item when the player is close and not full, plays the pickup sound, and while collected flies toward the player before disappearing. */
void AmmoPickupUpdate_pal(Moby *moby)
{
    AmmoPickup2784Vars *vars=moby->pvars;
    PickupResource *entry;
    int j,i,can_pickup,moved,old_count,delta,sound;
    float speed,time,target_speed;
    float to_player[4] __attribute__((aligned(16)));
    float drift[4] __attribute__((aligned(16)));
    float to_target[4] __attribute__((aligned(16)));
    float spin_axis[4] __attribute__((aligned(16)));
    float up_before[4] __attribute__((aligned(16)));
    float up_after[4] __attribute__((aligned(16)));
    float up_delta[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    char matrix[48] __attribute__((aligned(16)));
    switch(moby->state) {
    case 0:
        moby->state=1;
        for(j=0;j<56;j++) {
            entry=(PickupResource *)&g_weapon_table_l00[g_item_slot_to_record[j]].is_weapon;
            if(entry->moby_class==moby->oclass)vars->item=j;
        }
        break;
    case 1:
        if(vars->unk_5C==3 && (g_level_frame_count_l00[0]&15)==(((int)moby>>8)&15)) {
            qzero(vars);vec_store_helper(vars->rotation);vars->unk_5C=0;
        }
        qcopy(to_player,vars);
        cam_moby_update_pal(moby);
        moved=0;
        if(fast_vec_dist(to_player,vars)>vars->wake_distance*2.0f)moved=1;
        can_pickup=1;
        if(vars->unk_5C||moved) {
            if(fast_dec_word_timer(&vars->timer)) {
                if(math_fabs(moby->position[2]-g_hero.motion.pos[2])>g_hero.reach_height)can_pickup=0;
                else if(vec_distance_xy(moby->position,g_hero.motion.pos)>g_hero.reach_distance)can_pickup=0;
            }
        } else {
            can_pickup=0;
            if(math_fabs(moby->position[2]-g_hero.motion.pos[2])<g_hero.reach_height &&
               vec_distance_xy(moby->position,g_hero.motion.pos)<g_hero.reach_distance)vars->timer=3;
        }
        if(g_item_ammo_counts[vars->item] >=
           g_weapon_table_l00[g_item_slot_to_record[vars->item]].max_ammo)can_pickup=0;
        if(g_spherical_world_l00[0]) {
            if(gravity_get_center_distance(moby->position)<vars->ground_z-2.0f)goto force_pickup;
        } else if(moby->position[2]<vars->ground_z-2.0f)goto force_pickup;
        if(!g_hero.quick_drops)goto check_enabled;
force_pickup:
        can_pickup=1;
check_enabled:
        if(!g_hero.health.hp)can_pickup=0;
        if(can_pickup) {
            i=vars->item;old_count=g_item_ammo_counts[i];
            weapon_add_ammo(i,vars->amount);
            if(old_count<g_item_ammo_counts[i]) {
                delta=g_item_ammo_counts[i]-old_count;
                if(delta==1) {
                    entry=(PickupResource *)&g_weapon_table_l00[g_item_slot_to_record[i]].is_weapon;
                    sound=entry->single_sound;
                } else {
                    entry=(PickupResource *)&g_weapon_table_l00[g_item_slot_to_record[i]].is_weapon;
                    sound=entry->multiple_sound;
                }
                part_reset_effects_pal(sound,delta,-1);
            }
            moby_set_state(moby,2,-1);
            vars->pull_speed=PAL_SPEED(PER_SEC(8));
            vec_clear_128(vars);
            if(subtract_integer_with_clamp(g_level_frame_count_l00[0]-g_sound_last_frame[0])>8) {
                PlayMobySound(0,0,moby);g_sound_last_frame[0]=g_level_frame_count_l00[0];
            }
        }
        break;
    case 2:
        FastVecSub(to_player,moby->position,g_hero.motion.pos);
        matrix_mul_vec3(to_player,to_player,g_hero.inv_rot_matrix);
        target_speed=8.0f;
        if(to_player[2]>0.0f)target_speed=0.0f;
        ApproachValue(&vars->pull_speed,target_speed,PAL_ACCEL(0.006666667f));
        vec_scale_to_length(drift,(&g_hero.rot_matrix[8]),vars->pull_speed);
        FastVecAdd(moby->position,moby->position,drift);
        FastVecAdd(moby->position,moby->position,g_hero.motion.platform_carry);
        speed=FastVecLength(vars);
        ApproachValue(&speed,PAL_SPEED(PER_SEC(64)),PAL_ACCEL(0.006666667f));
        FastVecSub(to_target,g_hero.motion.body_center,moby->position);
        time=FastVecLength(to_target)/speed;
        if(time<25.0f)ApproachValue(&moby->scale,0.0f,moby->pclass->scale*0.04f);
        if(moby->scale==0.0f) {DeleteMoby(moby);return;}
        if(time<=1.0f) {DeleteMoby(moby);return;}
        vec_scale_to_length(vars,to_target,speed);
        FastVecAdd(moby->position,moby->position,vars);
        FastVecCross(spin_axis,(&g_hero.rot_matrix[8]),vars);
        vec_set_direction_with_complement(spin_axis,spin_axis,PAL_SPEED(DEG(5)));
        *(VecQuad *)up=0;up[2]=0.3f;
        matrix_mul_vec3(up_before,up,moby->rot_rows);
        quaternion_to_rotation_basis(spin_axis,matrix);
        multiply_matrix3x3(moby->rot_rows,matrix,moby->rot_rows);
        matrix_mul_vec3(up_after,up,moby->rot_rows);
        FastVecSub(up_delta,up_after,up_before);
        FastVecSub(moby->position,moby->position,up_delta);
        break;
    }
    if(moby->state==1 && spheres_intersect(moby,g_hero.moby)) {
        moby->alpha=moby->alpha>36?moby->alpha-4:36;
    } else {
        moby->alpha=moby->alpha<124?moby->alpha+4:128;
    }
    if((s8)moby->alpha>=0)moby->flags|=0x2000;
    else moby->flags&=0xdfff;
}
