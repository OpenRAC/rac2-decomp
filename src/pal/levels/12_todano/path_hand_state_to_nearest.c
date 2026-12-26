#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/trooper.h"

/* path_hand_state_to_nearest_pal, the PAL copy of path_hand_state_to_nearest: the same C, with the value
   stored in f2E0 scaled to 50 Hz. A unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern u16 *g_moby_l12_group_lists[];

extern u8 *D_L12_001B2E9C_base[3] __asm__("D_L12_001B2E9C") __attribute__((sda));

extern s32 g_moby_l12_group_count;

extern s32 g_guard_cooldown_max __attribute__((sda));

extern u8 *g_path_zone_table[];

/* Hands the object's path state to the nearest eligible entity of its group. */
void path_hand_state_to_nearest_pal(Moby *moby)
{
    TrooperVars *state = moby->pvars;
    Moby *nearest;
    f32 nearest_dist;
    f32 vec[4];
    u16 *list_entry;
    Moby *other;
    TrooperVars *other_state;
    f32 dist;

    if (state->woken_path != -1) {
        *(VecQuad *)vec = *(VecQuad *)(g_path_zone_table[state->woken_path] + 0x10);
        nearest = 0;
        nearest_dist = 100000.0f;
        for (list_entry = g_moby_l12_group_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_l12_group_count && list_entry != 0 &&
             ((list_entry != 0 && (s16)list_entry[-1] >= 0) || list_entry == g_moby_l12_group_lists[moby->group]);
             list_entry++) {
            other = D_L12_001B2E9C_base[0] + ((*list_entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            other_state = other->pvars;
            dist = vec_distance_xy(other->position, vec);
            if (other_state != 0 && (other_state->wake_flags & 1)) {
                if (dist < nearest_dist) {
                    nearest_dist = dist;
                    nearest = other;
                }
            }
        }
        if (nearest != 0) {
            TrooperVars *dest_state = nearest->pvars;

            dest_state->entry_path = state->entry_path;
            dest_state->start_path = state->start_path;
            dest_state->fight_path = state->fight_path;
            dest_state->after_entry_path = state->after_entry_path;
            dest_state->woken_path = state->woken_path;
            dest_state->sleep_area = state->sleep_area;
            dest_state->awake_area = state->awake_area;
            dest_state->alert_timer = ((s32)g_guard_cooldown_max * 5 + 2) / 6;
            dest_state->path = state->woken_path;
            dest_state->was_woken = 1;
            dest_state->wake_flags = 2;
            dest_state->keeps_moving = (state->keeps_moving);
        }
    }
}
