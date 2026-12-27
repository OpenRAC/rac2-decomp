#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/text.h"

extern SpaceMissionState g_space_mission_state_l10;
extern ShipItem g_ship_items_l10[];
extern int g_selected_mission_kind __attribute__((sda));
extern int g_mission_initialized __attribute__((sda));
extern char *g_hud_blink_moby __attribute__((sda));
extern int g_feltzin_needs_reset_l10 __attribute__((sda));
extern int g_reward_active_flag __attribute__((sda));

/* mission_reset_counters_alt_us2, the v2.00 copy of mission_reset_counters_alt: the same C with the carried-object test
   of mission_reset_counters, the 0x2C store moved last, and without removing the two temporary objects. */
void mission_reset_counters_alt_us2(void) {
    SpaceMissionState *state;
    int i;
    space_reset_enemy_kinds();
    space_set_no_enemies(1);
    state = &g_space_mission_state_l10;
    g_selected_mission_kind = -2;
    state->enemies = 0;
    state->attackers = 0;
    g_feltzin_needs_reset_l10 = 1;
    state->cease_fire = 1;
    state->health = 100;
    g_mission_initialized = 0;
    state->wave = 0;
    state->cease_fire = 1;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_reward_active_flag = 0;
    state->ship_speed = 8.0f;
    g_ship_items_l10[i].ammo = g_ship_items_l10[i].max_ammo;
    space_set_is_race(0);
    if (ship_is_after_scene()) {
        state->cease_fire = 0;
        g_hud_blink_moby[0x20] = 1;
    }
    table_reset_working_values();
    space_clear_enemy_shots();
    ship_save_transform_state();
}
