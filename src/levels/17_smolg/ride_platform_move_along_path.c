#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RidePlatformVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 speed_squared;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ f32 unk_98;
} RidePlatformVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern char *g_path_l17_table[];
extern float g_platform_move_speed __attribute__((sda));
extern float g_platform_deceleration __attribute__((sda));
extern float g_platform_stop_angle_rate __attribute__((sda));
extern float g_platform_yaw_rate __attribute__((sda));
extern float g_platform_turn_rate __attribute__((sda));
extern float g_platform_turn_scale __attribute__((sda));
/* Incomplete view, reading only the measured sound-bank byte at [0]. */
extern unsigned char g_platform_l17_sound_flag_2[];
extern unsigned char g_sound_state[];
extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *,void *);
extern float vec_length_xy(void *);
extern float ApproachValue(void *,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float fast_arc_tan(float,float);
extern float math_approach_target_with_direction_mode(void *,float,void *,int,float,float,float);
/* Same target: p,q,mode in the integer bank; four floats in the FP bank. */
extern float func_002AAA00_yaw(void *,float,void *,float,float,float,int) __asm__("func_002AAA00");
extern int snd_is_voice_playing_for_owner(void *,int);
extern int snd_play_from_class_bank(int,int,void *,int);
extern void snd_stop_voice(int);

/* Moves along the selected path, turns smoothly, and manages its movement sound. */
int ride_platform_move_along_path(Moby *object,int pathIndex,int *sound)
{
    Vec target,delta;
    RidePlatformVars *state=object->pvars;
    char **path=&g_path_l17_table[pathIndex];
    int complete=0;
    float speedSquared,deceleration,distance,pitch;
    qcopy(&target,*path+16+state->unk_94*16);
    FastVecSub(&delta,&target,object->position);
    if(FastVecLength(&delta)<(g_platform_move_speed*0.016666668f)*2.0f) {
        (state->unk_94)++;
        complete=state->unk_94==*(int *)*path;
    }
    distance=fast_vec_dist(object->position,*path+*(int *)*path*16);
    deceleration=g_platform_deceleration*0.0002777777845f;
    speedSquared=state->speed_squared* state->speed_squared;
    if(distance<=speedSquared/(deceleration*2.0f))
        ApproachValue(&state->speed_squared,0.0f,speedSquared/(distance*2.0f));
    else ApproachValue(&state->speed_squared,g_platform_move_speed*0.016666668f,deceleration);
    vec_scale_to_length(&delta,&delta,state->speed_squared);
    FastVecAdd(object->position,&delta,object->position);
    pitch=-fast_arc_tan(vec_length_xy(&delta),delta.f[2]);
    if(pitch>0.261799425f) pitch=0.261799425f;
    else if(pitch< -0.261799425f) pitch= -0.261799425f;
    math_approach_target_with_direction_mode(&object->rot[1],pitch,(char *)state+0x9c,0,g_platform_stop_angle_rate*0.00000484813743f,g_platform_stop_angle_rate*0.00000484813743f,0.209439546f);
    func_002AAA00_yaw(&object->rot[2],fast_arc_tan(target.f[0]-object->position[0],target.f[1]-object->position[1]),&state->unk_98,g_platform_yaw_rate*0.00000484813743f,g_platform_yaw_rate*0.00000484813743f,0.209439546f,0);
    math_approach_target_with_direction_mode(object->rot,state->unk_98* state->speed_squared*g_platform_turn_scale,(char *)state+0xa0,0,g_platform_turn_rate*0.00000484813743f,g_platform_turn_rate*0.00000484813743f,0.209439546f);
    if(!complete) {
        if(!snd_is_voice_playing_for_owner(object,*sound) && g_platform_l17_sound_flag_2[0]!=255)
            *sound=snd_play_from_class_bank(0,4,object,0x922);
    } else {
        if(*sound!=-1) {
            char *voice=(char *)g_sound_state+*sound*0x70;
            if(*(char **)(voice+0x88)==object && ((u8 *)voice)[0x74]) snd_stop_voice(*sound);
        }
        *sound=-1;
    }
    return complete;
}
