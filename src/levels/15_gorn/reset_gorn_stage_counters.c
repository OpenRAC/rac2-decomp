#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/gorn_challenge_vars.h"

extern int g_challenge_menu_choice __attribute__((sda));
extern int g_cutscene_l15_started_flag __attribute__((sda));
extern int g_gorn_enabled_flag __attribute__((sda));
extern GornChallengeVars g_gorn_challenge_vars;
extern ShipItem g_ship_items_l15[];

/* Resets the Gorn stage counters and restores the selected record's value. */
void ResetGornStageCounters(void)
{
    int recordIndex;

    g_challenge_menu_choice = -2;
    g_gorn_enabled_flag = 1;
    g_gorn_challenge_vars.timer = 1;
    g_gorn_challenge_vars.health = 100;
    g_cutscene_l15_started_flag = 0;
    g_gorn_challenge_vars.rounds = 0;
    recordIndex = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_gorn_challenge_vars.scale = 8.0f;
    g_ship_items_l15[recordIndex].ammo = g_ship_items_l15[recordIndex].max_ammo;
    hero_set_state_value_b(0);
    table_reset_working_values();
    level_clear_object_records();
}
