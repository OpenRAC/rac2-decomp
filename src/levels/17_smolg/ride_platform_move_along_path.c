#include "common.h"
#include "units.h"
#include "pvars/ride_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

extern char *g_path_l17_table[];
extern float g_platform_move_speed __attribute__((sda));
extern float g_platform_deceleration __attribute__((sda));
extern float g_platform_stop_angle_rate __attribute__((sda));
extern float g_platform_yaw_rate __attribute__((sda));
extern float g_platform_turn_rate __attribute__((sda));
extern float g_platform_turn_scale __attribute__((sda));
/* Incomplete view, reading only the measured sound-bank byte at [0]. */
extern unsigned char g_platform_l17_sound_flag_2[];
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
/* Same target: p,q,mode in the integer bank; four floats in the FP bank. */
extern float func_002AAA00_yaw(void *,float,void *,float,float,float,int) __asm__("func_002AAA00");

/* Moves along the selected path, turns smoothly, and manages its movement sound. */
int ride_platform_move_along_path(Moby *object,int pathIndex,int *sound)
{
    Vec4 target,delta;
    RidePlatformVars *state=object->pvars;
    char **path=&g_path_l17_table[pathIndex];
    int complete=0;
    float speedSquared,deceleration,distance,pitch;
    qcopy(&target,*path+16+state->path_point*16);
    FastVecSub(&delta,&target,object->position);
    if(FastVecLength(&delta)<(g_platform_move_speed*PER_SEC(1))*2.0f) {
        state->path_point++;
        complete=state->path_point==*(int *)*path;
    }
    distance=fast_vec_dist(object->position,*path+*(int *)*path*16);
    deceleration=g_platform_deceleration*PER_SEC_SQ(1);
    speedSquared=state->speed_squared* state->speed_squared;
    if(distance<=speedSquared/(deceleration*2.0f))
        ApproachValue(&state->speed_squared,0.0f,speedSquared/(distance*2.0f));
    else ApproachValue(&state->speed_squared,g_platform_move_speed*PER_SEC(1),deceleration);
    vec_scale_to_length(&delta,&delta,state->speed_squared);
    FastVecAdd(object->position,&delta,object->position);
    pitch=-fast_arc_tan(vec_length_xy(&delta),delta.f[2]);
    if(pitch>DEG_PER_SEC(900)) pitch=DEG_PER_SEC(900);
    else if(pitch< -DEG_PER_SEC(900)) pitch= -DEG_PER_SEC(900);
    math_approach_target_with_direction_mode(&object->rot[1], pitch, &state->pitch_velocity, g_platform_stop_angle_rate*DEG_PER_SEC_SQ(1), g_platform_stop_angle_rate*DEG_PER_SEC_SQ(1), PER_SEC(DEG(720)), 0);
    func_002AAA00_yaw(&object->rot[2],fast_arc_tan(target.f[0]-object->position[0],target.f[1]-object->position[1]),&state->yaw_speed,g_platform_yaw_rate*DEG_PER_SEC_SQ(1),g_platform_yaw_rate*DEG_PER_SEC_SQ(1),PER_SEC(DEG(720)),0);
    math_approach_target_with_direction_mode(object->rot, state->yaw_speed* state->speed_squared*g_platform_turn_scale, &state->roll_velocity, g_platform_turn_rate*DEG_PER_SEC_SQ(1), g_platform_turn_rate*DEG_PER_SEC_SQ(1), PER_SEC(DEG(720)), 0);
    if(!complete) {
        if(!snd_is_voice_playing_for_owner(object,*sound) && g_platform_l17_sound_flag_2[0]!=255)
            *sound=snd_play_from_class_bank(0,4,object,0x922);
    } else {
        if(*sound!=-1) {
            VoicePoolRow *voice = VOICE_ROW(*sound);
            if((char *)voice->voice.moby==object && voice->voice.state) snd_stop_voice(*sound);
        }
        *sound=-1;
    }
    return complete;
}
