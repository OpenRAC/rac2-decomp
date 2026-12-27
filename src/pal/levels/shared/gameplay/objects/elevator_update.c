#include "names.h"
#include "moby_classes.h"
/* elevator_l02_update_l02_pal, the PAL copy of elevator_update_l02: the same C, where
 * 0.003888889f becomes 0.0056000003f, 0.0019444445f becomes 0.0028000001f and 0.5f becomes 0.6f.
 */
#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
extern char g_sound_state[], g_camera_eye_l02[];
typedef struct LiftData {
    char pad0[0x60];
    int waypoint;
    char pad64[4];
    int direction;
    float velocity;
    float origin[4];
    int sound;
    int latched;
} LiftData;
extern Cuboid *g_elevator_stop_cuboids __attribute__((sda));
extern Cuboid *g_elevator_stop_cuboids_abs MACRO_ADDR;
/* Updates a lift platform: moves it between its waypoints, reverses when the hero stands on it
   or calls it, and plays its motion sound (PAL: 50 Hz rates). */
void elevator_l02_update_l02_pal(Moby *moby) {
    LiftData *data = moby->pvars;
    int oldpos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float target, speed;
    float endpoint;
    float *delta_ptr;
    Hero *h, *h2;
    qcopy(oldpos,moby->position);
    switch (moby->state) {
    case 0:
        if (!data) { DeleteMoby(moby); return; }
        qcopy(data->origin,moby->position);
        moby_set_state(moby,1,-1);
        break;
    case 1:
        target = data->direction ? g_elevator_stop_cuboids[data->waypoint].position[2] : data->origin[2];
        if (math_fabs(target-moby->position[2]) < 2.0f) {
            endpoint = g_elevator_stop_cuboids_abs[data->waypoint].position[2];
            
            if (g_hero.ground_moby==moby && g_hero.grounded_frames) {
                if (!data->latched) data->direction=(data->direction+1)&1;
                data->latched=1;
            } else {
                if (g_hero.ground_moby!=moby || g_hero.ground_distance>0.2f) data->latched=0;
                if (data->direction) {
                        if (math_fabs(g_hero.motion.pos[2]-data->origin[2])<4.0f && vec_distance_xy(g_hero.motion.pos,moby->position)<24.0f) data->direction=0;
                    } else {
                        if (math_fabs(g_hero.motion.pos[2]-endpoint)<4.0f && vec_distance_xy(g_hero.motion.pos,moby->position)<24.0f) data->direction=1;
                    }
            }
        }
        speed=0.0056000003f;
        delta_ptr=delta;
        if (data->direction) {
            if (g_hero.motion.pos[2]<moby->position[2]-1.0f || *(float *)((u8 *)g_camera_eye_l02 + 8)<moby->position[2]) {
                FastVecSub(delta_ptr,g_camera_eye_l02,(&g_elevator_stop_cuboids_abs[data->waypoint])->position);
                matrix_mul_vec3(delta_ptr,delta_ptr,(&g_elevator_stop_cuboids_abs[data->waypoint])->inverse[0]);
                if (IsPointInCuboid(g_hero.motion.pos,data->waypoint) || (math_fabs(delta[0])<1.0f && math_fabs(delta[1])<1.0f)) {
                    if (moby->oclass==MOBY_CLASS_ELEVATOR_2) target+=5.0f; else target+=3.0f;
                }
                speed+=speed;
            } else target+=0.15f;
        }
        math_step_value_toward_target(&moby->position[2],&data->velocity,target,0.0028000001f,speed,0.6f);
        if (math_fabs(moby->position[2]-target)<=data->velocity) {
            moby->position[2]=target;
            if (data->velocity!=0.0f) data->velocity=0.0f;
        }
        break;
    }
    if (math_fabs(data->velocity)>0.01f) {
        char *voice=g_sound_state+data->sound*0x70;
        if (*(char **)((u8 *)voice + 0x88)!=moby || !*(unsigned char *)(voice+0x74)) data->sound=PlayMobySound(0,4,moby);
    } else {
        if (data->sound!=-1) {
            char *voice=g_sound_state+data->sound*0x70;
            if (*(char **)((u8 *)voice + 0x88)==moby && *(unsigned char *)(voice+0x74)) snd_stop_voice(data->sound);
        }
        data->sound=-1;
    }
    FastVecSub(delta,moby->position,oldpos);
    moby_ride_from_poses((char *)data+0x20,delta,moby->rot,moby->rot);
}
