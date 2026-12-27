#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "structs/gameplay/elevator_update.h"
extern char g_sound_state[], g_camera_eye_l02[];
extern Cuboid *g_elevator_stop_cuboids __attribute__((sda));
extern Cuboid *g_elevator_stop_cuboids_abs MACRO_ADDR;
typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 pad_75[0x13];
    /* 0x88 */ u8 *unk_88;
} ElevatorUpdateSoundSlot;

/* Runs an elevator. It moves between its stops, changes direction when the player stands on it or calls it, and plays a sound while moving. */
void elevator_update_l02(Moby *moby) {
    LiftData *data = moby->pvars;
    int old_position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float target_z, speed;
    float far_stop_z;
    float *delta_out;
    Hero *h, *h2;
    qcopy(old_position,moby->position);
    switch (moby->state) {
    case 0:
        if (!data) { DeleteMoby(moby); return; }
        qcopy(data->origin,moby->position);
        moby_set_state(moby,1,-1);
        break;
    case 1:
        target_z = data->direction ? g_elevator_stop_cuboids[data->waypoint].position[2] : data->origin[2];
        if (math_fabs(target_z-moby->position[2]) < 2.0f) {
            far_stop_z = g_elevator_stop_cuboids_abs[data->waypoint].position[2];
            
            if (g_hero.ground_moby==moby && g_hero.grounded_frames) {
                if (!data->latched) data->direction=(data->direction+1)&1;
                data->latched=1;
            } else {
                if (g_hero.ground_moby!=moby || g_hero.ground_distance>0.2f) data->latched=0;
                if (data->direction) {
                        if (math_fabs(g_hero.motion.pos[2]-data->origin[2])<4.0f && vec_distance_xy(g_hero.motion.pos,moby->position)<24.0f) data->direction=0;
                    } else {
                        if (math_fabs(g_hero.motion.pos[2]-far_stop_z)<4.0f && vec_distance_xy(g_hero.motion.pos,moby->position)<24.0f) data->direction=1;
                    }
            }
        }
        speed=PER_SEC_SQ(14);
        delta_out=delta;
        if (data->direction) {
            if (g_hero.motion.pos[2]<moby->position[2]-1.0f || *(float *)((u8 *)g_camera_eye_l02 + 8)<moby->position[2]) {
                FastVecSub(delta_out,g_camera_eye_l02,(&g_elevator_stop_cuboids_abs[data->waypoint])->position);
                matrix_mul_vec3(delta_out,delta_out,(&g_elevator_stop_cuboids_abs[data->waypoint])->inverse[0]);
                if (IsPointInCuboid(g_hero.motion.pos,data->waypoint) || (math_fabs(delta[0])<1.0f && math_fabs(delta[1])<1.0f)) {
                    if (moby->oclass==MOBY_CLASS_ELEVATOR_2 ) target_z+=5.0f; else target_z+=3.0f;
                }
                speed+=speed;
            } else target_z+=0.15f;
        }
        math_step_value_toward_target(&moby->position[2],&data->velocity,target_z,PER_SEC_SQ(7),speed,0.5f);
        if (math_fabs(moby->position[2]-target_z)<=data->velocity) {
            moby->position[2]=target_z;
            if (data->velocity!=0.0f) data->velocity=0.0f;
        }
        break;
    }
    if (math_fabs(data->velocity)>0.01f) {
        char *sound_slot=g_sound_state+data->sound*0x70;
        if (((ElevatorUpdateSoundSlot *)sound_slot)->unk_88!=moby || !((ElevatorUpdateSoundSlot *)sound_slot)->unk_74) data->sound=PlayMobySound(0,4,moby);
    } else {
        if (data->sound!=-1) {
            char *sound_slot=g_sound_state+data->sound*0x70;
            if (((ElevatorUpdateSoundSlot *)sound_slot)->unk_88==moby && ((ElevatorUpdateSoundSlot *)sound_slot)->unk_74) snd_stop_voice(data->sound);
        }
        data->sound=-1;
    }
    FastVecSub(delta,moby->position,old_position);
    moby_ride_from_poses((char *)data+0x20,delta,moby->rot,moby->rot);
}
