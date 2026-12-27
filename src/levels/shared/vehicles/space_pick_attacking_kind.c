#include "common.h"
#include "structs/space_mission.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/text.h"
#include "game/vehicles.h"
extern int g_level_frame_count_l05[] __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern void *g_space_enemy_kinds[];
extern int g_space_enemy_kind_count __attribute__((sda));
extern int g_space_attacking_kind_l05 __attribute__((sda));
/* Picks at random the kind of enemy that attacks next; one with nobody left alive is passed over. */
void space_pick_attacking_kind(void)
{
    /* The initial state pointer and subsequent search flag have disjoint lifetimes. */
    union { SpaceMissionState *state; int found; } phase;
    SpaceMissionState *state;
    int *selection;
    if (g_level_frame_count_l05[0] < 10) ship_items_set_from_equipment();
    phase.state = &g_space_mission_state_l05;
    if (phase.state->keeps_target != 0) return;
    {
        if (g_space_enemy_kind_count >= 2) {
            g_space_attacking_kind_l05 = math_random_int_range(0,g_space_enemy_kind_count-1);
            selection = phase.state;
            phase.found = 0;
            while (!phase.found) {
                if (selection[4] == 0) phase.found = 1;
                if (space_count_active_in_group(g_space_enemy_kinds[g_space_attacking_kind_l05])) phase.found = 1;
                if (!phase.found) {
                    g_space_attacking_kind_l05++;
                    if (g_space_attacking_kind_l05 >= g_space_enemy_kind_count) g_space_attacking_kind_l05 = 0;
                }
            }
        } else g_space_attacking_kind_l05 = 0;
    }
    state = &g_space_mission_state_l05;
    state->damage = 0;
    state->health_damage = 0;
    if (state->controller) gfx_add_draw_callback_third(UpdateSpaceProjectilePool,(void *)state->controller);
}
