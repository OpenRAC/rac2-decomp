#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/camera.h"
#include "globals/beam_entry.h"
#include "structs/collision.h"

#include "structs/vector.h"
#include "structs/flight_motion.h"
#include "globals/feltzin_challenge_state.h"

extern BeamEntry g_beam_records[];
extern CameraSystem g_camera_l05;
extern CollisionHit g_collision_hit_l05;
extern FeltzinChallengeState g_level_challenge_state_l05;
extern void hero_apply_damage_pal(float value);

/* Updates the beam records owned by this object: each one sweeps from the object toward its target and back, and hurts the player on a hit. */
void beam_update_records_pal(char *obj)
{
    char aim_point[16] __attribute__((aligned(16)));
    char lift[16] __attribute__((aligned(16)));
    int i;
    char *position;
    for (i = 0; i < 128; i++) {
        BeamEntry *record = &g_beam_records[i];
        FlightMotion *state;
        if (record->owner != obj) continue;
        position = (char *)&record->position;
        state = moby_get_motion_data(obj);
        if (g_level_challenge_state_l05.pending == 1 || state->is_active == 0) {
            record->owner = 0;
            continue;
        }
        moby_transform_joint_to_world(obj, 0, &record->origin);
        qcopy(aim_point, *(char **)(&state->target) + 0x10);
        FastVecAdd(aim_point, &record->offset, aim_point);
        FastVecScale(lift, *(char **)(&state->target) + 0xC0, 0.5f);
        FastVecSub(aim_point, aim_point, lift);
        switch (record->mode) {
        case 0: {
            float distance;
            qcopy(position, &record->origin);
            lerp_vector((char *)&record->next, record, aim_point, record->progress);
            distance = fast_vec_dist((char *)&record->origin, aim_point);
            if (distance > 64.0f) distance = 64.0f;
            else if (distance < 1.0f) distance = 1.0f;
            record->progress += 2.0f / distance;
            if (record->progress >= 1.0f) {
                record->progress = 1.0f;
                record->mode = 1;
            }
            break;
        }
        case 1:
            qcopy((char *)&record->next, aim_point);
            lerp_vector(record, aim_point, &record->origin, record->progress);
            record->progress -= 0.25f;
            if (record->progress <= 0.0f) record->owner = 0;
            break;
        }
        if (record->hit == 0 && CollLine(record, &record->next, 4, obj, 0)) {
            Moby *hit = g_collision_hit_l05.moby;
            if (hit && hit->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
                g_camera_l05.shake[0].frames = 25;
                g_camera_l05.shake[0].amplitude = 0.05f;
                g_camera_l05.shake[0].frames_max = 0;
                hero_apply_damage_pal(1.0f);
                record->hit = 1;
            }
        }
    }
}
