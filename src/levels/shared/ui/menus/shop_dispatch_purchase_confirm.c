#include "common.h"
#include "structs/ship_item.h"
#include "globals/menu_reset_rows.h"
#include "structs/space_mission.h"
#include "globals/menu_reset_blocks.h"
#include "structs/vendor.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* -G8 unit: the two registry words this body passes by address are small data (the retail reaches
 * them with `addiu $a0,$gp,0x35A0`), so the function lives here; see config/cflags.txt. */

extern VendorState g_vendor_menu_state_l00;

extern int g_purchase_dialog_selection __attribute__((sda));

extern int g_purchase_dialog_result __attribute__((sda));

extern void UpdateItemPurchaseConfirmation(int *a, int *b);

/* Dispatch on a mode word held in the level's own data, once the module's registry word is set. */
/* Runs the purchase confirmation step that matches the current menu mode. */
void shop_dispatch_purchase_confirm(void)
{
    int mode;

    if (g_vendor_menu_state_l00.buy_step == 0)
        return;
    mode = g_vendor_menu_state_l00.mode;
    if (mode == 0)
        VendorPurchaseDialogUpdate(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 1)
        UpdateItemPurchaseConfirmation(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 2)
        UpdatePurchaseConfirmationDialog(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 3)
        UpdateSelectedItemPurchaseDialog(&g_purchase_dialog_selection, &g_purchase_dialog_result);
}

extern int g_table_entries_base __attribute__((sda));
/* Resets all 64 entries of a table to the same starting value. */
void table_reset_entries(void)
{
    int i = 0;
    do {
        set_scale_matrix((void *)(g_table_entries_base + i * 64), 1.0f);
        i++;
    } while (i < 64);
}

extern SpaceMissionState g_space_mission_state_l00;
extern ShipItem g_ship_items_l00[15];
extern MenuResetBlocks g_menu_reset_blocks[128];
extern int g_menu_state_word_a __attribute__((sda));
extern int g_level_random_object_index __attribute__((sda));

/* Sets the saved menu state back to its start values and clears the 128 menu slots. */
void menu_reset_state(void) {
    int i;

    g_space_mission_state_l00.unk_1C = 2;
    g_space_mission_state_l00.unk_18 = 3;
    g_space_mission_state_l00.max_attackers = 4;
    g_space_mission_state_l00.arena_sphere = -1;
    g_space_mission_state_l00.health = 100;
    g_space_mission_state_l00.race_path = -1;
    g_space_mission_state_l00.rumble_delay = 7;
    g_space_mission_state_l00.unk_04 = 0;
    g_space_mission_state_l00.enemies = 0;
    g_space_mission_state_l00.formations = 0;
    g_space_mission_state_l00.wave = 0;
    g_space_mission_state_l00.attackers = 0;
    g_space_mission_state_l00.controller = 0;
    g_space_mission_state_l00.enabled = 0;
    g_space_mission_state_l00.cease_fire = 0;
    g_space_mission_state_l00.no_enemies = 0;
    g_space_mission_state_l00.is_race = 0;
    g_space_mission_state_l00.ship_stopped = 0;
    g_space_mission_state_l00.reset = 0;
    g_space_mission_state_l00.reset_all = 0;
    g_space_mission_state_l00.on_hit = 0;
    g_space_mission_state_l00.pickups.total = 0;
    g_space_mission_state_l00.pickups.homing = 0;
    g_space_mission_state_l00.pickups.missiles = 0;
    g_space_mission_state_l00.pickups.shields = 0;
    g_space_mission_state_l00.pickups.torpedoes = 0;
    g_space_mission_state_l00.pickups.mines = 0;
    g_space_mission_state_l00.pickups.class_c = 0;
    g_space_mission_state_l00.was_hit = 0;
    g_space_mission_state_l00.keeps_target = 0;
    g_menu_state_word_a = 0;
    g_level_random_object_index = 0;
    for (i = 0; i < 15; i++)
        g_ship_items_l00[i].ammo = g_ship_items_l00[i].start_ammo;
    g_ship_items_l00[7].ammo = g_ship_items_l00[7].start_ammo;
    g_ship_items_l00[13].ammo = g_ship_items_l00[13].start_ammo;
    for (i = 127; i >= 0; i--)
        g_menu_reset_blocks[i].active = 0;
}
