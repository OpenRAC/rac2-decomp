#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RidePlatformVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 speed_squared;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ f32 unk_98;
} RidePlatformVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgPlatformMove2Vars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 speed_squared;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ f32 unk_98;
} SmolgPlatformMove2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgPlatformVars {
    /* 0x00 */ u8 pad_00[0x12C];
    /* 0x12C */ f32 base_height;
} SmolgPlatformVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern char *g_path_l17_table[];
extern float g_platform_move_speed __attribute__((sda));
extern float g_platform_deceleration __attribute__((sda));
extern float g_platform_stop_angle_rate __attribute__((sda));
extern float g_platform_yaw_rate __attribute__((sda));
extern float g_platform_turn_rate __attribute__((sda));
extern float g_platform_turn_scale __attribute__((sda));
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
extern float func_002AAA00_yaw(void *,float,void *,float,float,float,int) __asm__("func_002AAA00");
extern int snd_is_voice_playing_for_owner(void *,int);
extern int snd_play_from_class_bank(int,int,void *,int);
extern void snd_stop_voice(int);

/* Moves along the selected path, turns smoothly, and manages its movement sound. */
int ride_platform_move_along_path_pal(Moby *object,int path_index,int *sound)
{
    Vec target,delta;
    RidePlatformVars *state=object->pvars;
    char **path=&g_path_l17_table[path_index];
    int complete=0;
    float speed_squared,deceleration,distance,pitch;
    qcopy(&target,*path+16+state->unk_94*16);
    FastVecSub(&delta,&target,object->position);
    if(FastVecLength(&delta)<(g_platform_move_speed*0.020000001f)*2.0f) {
        (state->unk_94)++;
        complete=state->unk_94==*(int *)*path;
    }
    distance=fast_vec_dist(object->position,*path+*(int *)*path*16);
    deceleration=g_platform_deceleration*0.00040000002f;
    speed_squared=state->speed_squared* state->speed_squared;
    if(distance<=speed_squared/(deceleration*2.0f))
        ApproachValue(&state->speed_squared,0.0f,speed_squared/(distance*2.0f));
    else ApproachValue(&state->speed_squared,g_platform_move_speed*0.020000001f,deceleration);
    vec_scale_to_length(&delta,&delta,state->speed_squared);
    FastVecAdd(object->position,&delta,object->position);
    pitch=-fast_arc_tan(vec_length_xy(&delta),delta.f[2]);
    if(pitch>0.261799425f) pitch=0.261799425f;
    else if(pitch< -0.261799425f) pitch= -0.261799425f;
    math_approach_target_with_direction_mode(&object->rot[1],pitch,(char *)state+0x9c,0,g_platform_stop_angle_rate*6.981318e-06f,g_platform_stop_angle_rate*6.981318e-06f,0.25132746f);
    func_002AAA00_yaw(&object->rot[2],fast_arc_tan(target.f[0]-object->position[0],target.f[1]-object->position[1]),&state->unk_98,g_platform_yaw_rate*6.981318e-06f,g_platform_yaw_rate*6.981318e-06f,0.25132746f,0);
    math_approach_target_with_direction_mode(object->rot,state->unk_98* state->speed_squared*g_platform_turn_scale,(char *)state+0xa0,0,g_platform_turn_rate*6.981318e-06f,g_platform_turn_rate*6.981318e-06f,0.25132746f);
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

/* Moves along the selected path, turns smoothly, and manages its movement sound. */
int platform_move_along_path_with_sound_pal(Moby *object,int path_index,int *sound)
{
    Vec target,delta;
    SmolgPlatformMove2Vars *state=object->pvars;
    char **path=&g_path_l17_table[path_index];
    int complete=0;
    float speed_squared,deceleration,distance,pitch;
    qcopy(&target,*path+16+state->unk_94*16);
    FastVecSub(&delta,&target,object->position);
    if(FastVecLength(&delta)<(g_platform_move_speed*0.020000001f)*2.0f) {
        (state->unk_94)--;
        complete=state->unk_94==-1;
    }
    distance=fast_vec_dist(object->position,*path+16);
    deceleration=g_platform_deceleration*0.00040000002f;
    speed_squared=state->speed_squared* state->speed_squared;
    if(distance<=speed_squared/(deceleration*2.0f))
        ApproachValue(&state->speed_squared,0.0f,speed_squared/(distance*2.0f));
    else ApproachValue(&state->speed_squared,g_platform_move_speed*0.020000001f,deceleration);
    vec_scale_to_length(&delta,&delta,state->speed_squared);
    FastVecAdd(object->position,&delta,object->position);
    pitch=-fast_arc_tan(vec_length_xy(&delta),delta.f[2]);
    if(pitch>0.261799425f) pitch=0.261799425f;
    else if(pitch< -0.261799425f) pitch= -0.261799425f;
    math_approach_target_with_direction_mode(&object->rot[1],pitch,(char *)state+0x9c,0,g_platform_stop_angle_rate*6.981318e-06f,g_platform_stop_angle_rate*6.981318e-06f,0.25132746f);
    func_002AAA00_yaw(&object->rot[2],fast_arc_tan(target.f[0]-object->position[0],target.f[1]-object->position[1]),&state->unk_98,g_platform_yaw_rate*6.981318e-06f,g_platform_yaw_rate*6.981318e-06f,0.25132746f,0);
    math_approach_target_with_direction_mode(object->rot,state->unk_98* state->speed_squared*g_platform_turn_scale,(char *)state+0xa0,0,g_platform_turn_rate*6.981318e-06f,g_platform_turn_rate*6.981318e-06f,0.25132746f);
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

extern float g_platform_bob_amplitude __attribute__((sda));
extern float g_platform_bob_period __attribute__((sda));
extern float g_platform_sway_amplitude __attribute__((sda));
extern float g_platform_sway_period __attribute__((sda));
extern float g_platform_tilt_period __attribute__((sda));
extern void math_update_wrapped_angle_offset(char *, char *, char *, float, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);

/* Re-aims one record's two angle pairs from the level's shared angle words: the 0x118/0x11C
   pair takes 0.000290888245f (arcseconds to radians) times the shared 0x1B0330 word, with the
   record's own 0x12C float as the third argument in the type-3 arm and -1.0f otherwise; the
   0x120/0x124 pair then takes the other two scaled words. */
void platform_update_bob_sway_pal(Moby *self)
{
    SmolgPlatformVars *state = self->pvars;

    if (self->state == 3) {
        math_update_wrapped_angle_offset(self, (char *)state + 0x11C, (char *)state + 0x118, g_platform_bob_amplitude,
                      g_platform_bob_period * 0.0003490659f,
                      state->base_height);
    } else {
        math_update_wrapped_angle_offset(self, (char *)state + 0x11C, (char *)state + 0x118, g_platform_bob_amplitude,
                      g_platform_bob_period * 0.0003490659f, -1.0f);
    }
    moby_scale_owner_words_by_angles(self, (char *)state + 0x120, (char *)state + 0x124, g_platform_sway_amplitude,
                  g_platform_sway_period * 0.0003490659f,
                  g_platform_tilt_period * 0.0003490659f);
}
