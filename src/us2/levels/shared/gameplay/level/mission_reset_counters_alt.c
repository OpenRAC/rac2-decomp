#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/text.h"

extern char g_level_challenge_state_l10[];
extern ShipItem g_ship_items_l10[];
extern int g_selected_mission_kind __attribute__((sda));
extern int g_mission_initialized __attribute__((sda));
extern char *g_hud_blink_moby __attribute__((sda));
extern int g_feltzin_needs_reset_l10 __attribute__((sda));
extern int g_reward_active_flag __attribute__((sda));

/* mission_reset_counters_alt_us2, the v2.00 copy of mission_reset_counters_alt: the same C with the carried-object test
   of mission_reset_counters, the 0x2C store moved last, and without removing the two temporary objects. */
void mission_reset_counters_alt_us2(void) {
    char *state;
    int i;
    entry_init_all_registered();
    hero_set_state_value_a(1);
    state = g_level_challenge_state_l10;
    g_selected_mission_kind = -2;
    *(int *)(state + 0x10) = 0;
    *(int *)(state + 0xC) = 0;
    g_feltzin_needs_reset_l10 = 1;
    *(int *)(state + 0x2C) = 1;
    *(int *)(state + 0x28) = 100;
    g_mission_initialized = 0;
    *(int *)(state + 0x14) = 0;
    *(int *)(state + 0x2C) = 1;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_reward_active_flag = 0;
    *(float *)(state + 0x30) = 8.0f;
    g_ship_items_l10[i].ammo = g_ship_items_l10[i].max_ammo;
    hero_set_state_value_b(0);
    if (cam_is_mode_active()) {
        *(int *)(state + 0x2C) = 0;
        g_hud_blink_moby[0x20] = 1;
    }
    table_reset_working_values();
    level_clear_object_records();
    ship_save_transform_state();
}
