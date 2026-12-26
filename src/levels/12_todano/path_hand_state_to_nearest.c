#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/trooper.h"

/* path_hand_state_to_nearest is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern u16 *g_moby_l12_group_lists[];

extern u8 *D_L12_001B2E9C_base[3] __asm__("D_L12_001B2E9C") __attribute__((sda));

extern s32 g_moby_l12_group_count;

extern u16 D_L12_001B1840_h __asm__("D_L12_001B1840") __attribute__((sda));

extern u8 *g_path_zone_table[];

/* Hands the object's path state to the nearest eligible entity of its group. */
void path_hand_state_to_nearest(Moby *moby)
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
        *(VecQuad *)origin = *(VecQuad *)(g_path_zone_table[state->woken_path] + 0x10);
        bestEntity = 0;
        bestDistance = 100000.0f;
        for (entry = g_moby_l12_group_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_l12_group_count && entry != 0 &&
             ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_l12_group_lists[moby->group]);
             entry++) {
            entity = D_L12_001B2E9C_base[0] + ((*entry & 0x7FFF) << 8);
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
            target->alert_timer = D_L12_001B1840_h;
            target->path = state->woken_path;
            target->was_woken = 1;
            target->wake_flags = 2;
            target->keeps_moving = (state->keeps_moving);
        }
    }
}
