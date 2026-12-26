#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HeldPlatformVars {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ f32 unk_E0[4];
    /* 0xF0 */ void *held_moby;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ u8 pad_F8[0x10];
    /* 0x108 */ s32 slot;
} HeldPlatformVars;

typedef int TI128 __attribute__((mode(TI)));
extern float g_held_platform_turn_degrees __attribute__((sda)),g_held_platform_move_scale __attribute__((sda)),g_held_platform_other_move_scale __attribute__((sda)),g_held_platform_special_move_scale __attribute__((sda));
extern float g_held_platform_clamp_scale __attribute__((sda)),g_held_platform_other_clamp_scale __attribute__((sda)),g_held_platform_special_clamp_scale __attribute__((sda));
extern u8 g_held_platform_state_byte __attribute__((sda));
extern float g_hero_l03_aux_state NOT_SDA, g_collision_hit_height NOT_SDA;
typedef struct { char pad[0x74]; u8 active; char pad75[0x13]; char *owner; } L03ControlEntry;
extern u8 g_sound_state[];
extern float FastAddRotations(float,float);
extern void euler_rotation_basis(void *,void *);
extern float FastVecLength(void *);
extern int PlayMobySound(int,int,void *);
extern void snd_stop_voice(int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void vec_clear_128(void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_clamp_length(void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int path_push_point_away(int,void *,void *,float);
extern int CollLine(void *,void *,int,void *,int);
extern void moby_update_ground_check(void *);
/* Moves the held platform for one frame: reads the player input, pushes the platform around and checks the ground below it. */
void held_platform_move_by_input(Moby *moby)
{
    float target_velocity[4],b[4],c[4];
    union { float m[12]; struct { float pad[4], d[4]; } v; } scratch;
    HeldPlatformVars *vars=moby->pvars;
    char *held_moby;
    int slot;
    if(moby->state==2) {
        /* b and c first hold the angles for the rotation basis; b is later the velocity change
           and c a joint position. */
        *(TI128 *)c=0;
        c[2]=FastAddRotations(g_hero_l03_aux_state,g_held_platform_turn_degrees*0.017453294f);
        *(TI128 *)(b)=*(TI128 *)(c);
        euler_rotation_basis(scratch.m,b);
        qcopy(target_velocity,(&g_hero.stick_x));
        if(FastVecLength(target_velocity)>0.0f && g_hero.state.current==HERO_STATE_RIDE) {
            L03ControlEntry *control_entry=(L03ControlEntry *)(g_sound_state+vars->slot*0x70);
            if(control_entry->owner!=moby || !control_entry->active)
                vars->slot=PlayMobySound(0,4,moby);
        } else {
            slot=vars->slot;
            if(slot!=-1) {
                L03ControlEntry *control_entry=(L03ControlEntry *)(g_sound_state+slot*0x70);
                if(control_entry->owner==moby && control_entry->active) snd_stop_voice(slot);
            }
            vars->slot=-1;
        }
        target_velocity[0]=-target_velocity[0];
        matrix_mul_vec3(target_velocity,target_velocity,scratch.m);
        held_moby=vars->held_moby;
        if(held_moby) {
            if(*(short *)(held_moby+0xaa)==0xb85 /* moby class 2949 */) FastVecScale(target_velocity,target_velocity,g_held_platform_special_move_scale*(1.0f/60.0f));
            else FastVecScale(target_velocity,target_velocity,g_held_platform_other_move_scale*(1.0f/60.0f));
        } else FastVecScale(target_velocity,target_velocity,g_held_platform_move_scale*(1.0f/60.0f));
    } else {
        slot=vars->slot;
        if(slot!=-1) {
            L03ControlEntry *control_entry=(L03ControlEntry *)(g_sound_state+slot*0x70);
            if(control_entry->owner==moby && control_entry->active) snd_stop_voice(slot);
        }
        vars->slot=-1;
        vec_clear_128(target_velocity);
    }
    FastVecSub(b,target_velocity,vars->unk_E0);
    b[2]=0;
    held_moby=vars->held_moby;
    if(held_moby) {
        if(*(short *)(held_moby+0xaa)==0xb85 /* moby class 2949 */) vec_clamp_length(b,g_held_platform_special_clamp_scale*0.000277777785f);
        else vec_clamp_length(b,g_held_platform_other_clamp_scale*0.000277777785f);
    } else {
        vec_clamp_length(b,g_held_platform_clamp_scale*0.000277777785f);
    }
    FastVecAdd(vars->unk_E0,vars->unk_E0,b);
    FastVecAdd(moby->position,moby->position,vars->unk_E0);
    path_push_point_away(*(int *)vars,moby->position,moby->position,1.25f);
    moby_transform_joint_to_world(moby,2,c);
    qcopy(scratch.m,c);
    scratch.m[2]+=20.0f;
    qcopy(scratch.v.d,c);
    scratch.v.d[2]+=0.5f;
    if(CollLine(scratch.v.d,scratch.m,2,moby,0)) vars->unk_F4=g_collision_hit_height;
    moby_update_ground_check(moby);
    moby->shadow_light=g_held_platform_state_byte;
}
