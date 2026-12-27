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
    char target_pos[16] __attribute__((aligned(16)));
    char half_extent[16] __attribute__((aligned(16)));
    int i;
    char *position;
    for (i = 0; i < 128; i++) {
        BeamEntry *rec = &g_beam_records[i];
        FlightMotion *state;
        if (rec->owner != obj) continue;
        position = (char *)&rec->position;
        state = moby_get_motion_data(obj);
        if (g_level_challenge_state_l05.pending == 1 || state->is_active == 0) {
            rec->owner = 0;
            continue;
        }
        moby_transform_joint_to_world(obj, 0, (char *)&rec->origin);
        qcopy(target_pos, *(char **)(&state->target) + 0x10);
        FastVecAdd(target_pos, (char *)&rec->offset, target_pos);
        FastVecScale(half_extent, *(char **)(&state->target) + 0xC0, 0.5f);
        FastVecSub(target_pos, target_pos, half_extent);
        switch (rec->mode) {
        case 0: {
            float dist;
            qcopy(position, (char *)&rec->origin);
            lerp_vector((char *)&rec->next, rec, target_pos, rec->progress);
            dist = fast_vec_dist((char *)&rec->origin, target_pos);
            if (dist > 64.0f) dist = 64.0f;
            else if (dist < 1.0f) dist = 1.0f;
            rec->progress += 2.0f / dist;
            if (rec->progress >= 1.0f) {
                rec->progress = 1.0f;
                rec->mode = 1;
            }
            break;
        }
        case 1:
            qcopy((char *)&rec->next, target_pos);
            lerp_vector(rec, target_pos, (char *)&rec->origin, rec->progress);
            rec->progress -= 0.25f;
            if (rec->progress <= 0.0f) rec->owner = 0;
            break;
        }
        if (rec->hit == 0 && CollLine(rec, (char *)&rec->next, 4, obj, 0)) {
            Moby *hit = g_collision_hit_l05.moby;
            if (hit && hit->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
                g_camera_l05.shake[0].frames = 25;
                g_camera_l05.shake[0].amplitude = 0.05f;
                g_camera_l05.shake[0].frames_max = 0;
                hero_apply_damage_pal(1.0f);
                rec->hit = 1;
            }
        }
    }
}
