#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/trooper.h"

/* path_hand_state_to_nearest_pal, the PAL copy of path_hand_state_to_nearest: the same C, with the value
   stored in f2E0 scaled to 50 Hz. A unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern u16 *g_moby_group_lists_l12[];

extern u8 *g_moby_pool_start_l12[3] __attribute__((sda));

extern s32 g_moby_group_count_l12;

extern s32 g_guard_cooldown_max __attribute__((sda));

extern u8 *g_paths_l12[];

/* Hands the object's path state to the nearest eligible entity of its group. */
void path_hand_state_to_nearest_pal(Moby *moby)
{
    TrooperVars *state = moby->pvars;
    Moby *bestEntity;
    f32 bestDistance;
    f32 origin[4];
    u16 *entry;
    Moby *entity;
    TrooperVars *entityState;
    f32 distance;

    if (state->woken_path != -1) {
        vec_copy(origin, g_paths_l12[state->woken_path] + 0x10);
        bestEntity = 0;
        bestDistance = 100000.0f;
        for (entry = g_moby_group_lists_l12[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l12 && entry != 0 &&
             ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_group_lists_l12[moby->group]);
             entry++) {
            entity = g_moby_pool_start_l12[0] + ((*entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            entityState = entity->pvars;
            distance = vec_distance_xy(entity->position, origin);
            if (entityState != 0 && (entityState->wake_flags & 1)) {
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestEntity = entity;
                }
            }
        }
        if (bestEntity != 0) {
            TrooperVars *target = bestEntity->pvars;

            target->entry_path = state->entry_path;
            target->start_path = state->start_path;
            target->fight_path = state->fight_path;
            target->after_entry_path = state->after_entry_path;
            target->woken_path = state->woken_path;
            target->sleep_area = state->sleep_area;
            target->awake_area = state->awake_area;
            target->alert_timer = PAL_FRAMES(g_guard_cooldown_max);
            target->path = state->woken_path;
            target->was_woken = 1;
            target->wake_flags = 2;
            target->keeps_moving = state->keeps_moving;
        }
    }
}
