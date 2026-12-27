#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/gorn_challenge_vars.h"

extern int g_selected_mission_kind_l15 __attribute__((sda));
extern int g_mission_initialized_l15 __attribute__((sda));
extern int g_feltzin_needs_reset_l15 __attribute__((sda));
extern GornChallengeVars g_level_challenge_state_l15;
extern ShipItem g_ship_items_l15[];

/* Resets the Gorn stage counters and restores the selected record's value. */
void ResetGornStageCounters(void)
{
    int recordIndex;

    g_selected_mission_kind_l15 = -2;
    g_feltzin_needs_reset_l15 = 1;
    g_level_challenge_state_l15.timer = 1;
    g_level_challenge_state_l15.health = 100;
    g_mission_initialized_l15 = 0;
    g_level_challenge_state_l15.rounds = 0;
    recordIndex = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_level_challenge_state_l15.scale = 8.0f;
    g_ship_items_l15[recordIndex].ammo = g_ship_items_l15[recordIndex].max_ammo;
    hero_set_state_value_b(0);
    table_reset_working_values();
    level_clear_object_records();
}
