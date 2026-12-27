#include "common.h"
#include "globals/menu_reset_rows.h"
#include "globals/menu_reset_state.h"
#include "globals/menu_reset_blocks.h"
#include "structs/vendor.h"

/* -G8 unit: the two registry words this body passes by address are small data (the retail reaches
 * them with `addiu $a0,$gp,0x35A0`), so the function lives here; see config/cflags.txt. */

extern VendorState g_vendor_menu_state_l00;

extern int g_purchase_dialog_selection __attribute__((sda));

extern int g_purchase_dialog_result __attribute__((sda));

extern void VendorPurchaseDialogUpdate(int *a, int *b);

extern void UpdateItemPurchaseConfirmation(int *a, int *b);

extern void UpdatePurchaseConfirmationDialog(int *a, int *b);

extern void UpdateSelectedItemPurchaseDialog(int *a, int *b);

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
extern void ref_L00_0036ADB0_00(void *, float);
/* Resets all 64 entries of a table to the same starting value. */
void table_reset_entries(void)
{
    int i = 0;
    do {
        ref_L00_0036ADB0_00((void *)(g_table_entries_base + i * 64), 1.0f);
        i++;
    } while (i < 64);
}

extern MenuResetState g_level_challenge_state_l00;
extern MenuResetRows g_ship_items_l00[15];
extern MenuResetBlocks g_menu_reset_blocks[128];
extern int g_menu_state_word_a __attribute__((sda));
extern int g_level_random_object_index __attribute__((sda));

/* Sets the saved menu state back to its start values and clears the 128 menu slots. */
void menu_reset_state(void) {
    int i;

    g_level_challenge_state_l00.unk_000[7] = 2;
    g_level_challenge_state_l00.unk_000[6] = 3;
    g_level_challenge_state_l00.unk_000[8] = 4;
    g_level_challenge_state_l00.unk_000[0] = -1;
    g_level_challenge_state_l00.unk_000[10] = 100;
    g_level_challenge_state_l00.unk_000[14] = -1;
    g_level_challenge_state_l00.unk_000[31] = 7;
    g_level_challenge_state_l00.unk_000[1] = 0;
    g_level_challenge_state_l00.unk_000[4] = 0;
    g_level_challenge_state_l00.unk_000[2] = 0;
    g_level_challenge_state_l00.unk_000[5] = 0;
    g_level_challenge_state_l00.unk_000[3] = 0;
    g_level_challenge_state_l00.unk_000[30] = 0;
    g_level_challenge_state_l00.unk_000[9] = 0;
    g_level_challenge_state_l00.unk_000[11] = 0;
    g_level_challenge_state_l00.unk_000[13] = 0;
    g_level_challenge_state_l00.unk_000[15] = 0;
    g_level_challenge_state_l00.unk_000[18] = 0;
    g_level_challenge_state_l00.unk_000[19] = 0;
    g_level_challenge_state_l00.unk_000[20] = 0;
    g_level_challenge_state_l00.unk_000[21] = 0;
    g_level_challenge_state_l00.unk_000[28] = 0;
    g_level_challenge_state_l00.unk_000[23] = 0;
    g_level_challenge_state_l00.unk_000[25] = 0;
    g_level_challenge_state_l00.unk_000[24] = 0;
    g_level_challenge_state_l00.unk_000[26] = 0;
    g_level_challenge_state_l00.unk_000[22] = 0;
    g_level_challenge_state_l00.unk_000[27] = 0;
    g_level_challenge_state_l00.unk_000[32] = 0;
    g_level_challenge_state_l00.unk_000[33] = 0;
    g_menu_state_word_a = 0;
    g_level_random_object_index = 0;
    for (i = 0; i < 15; i++)
        g_ship_items_l00[i].unk_000[5] = g_ship_items_l00[i].unk_000[3];
    g_ship_items_l00[7].unk_000[5] = g_ship_items_l00[7].unk_000[3];
    g_ship_items_l00[13].unk_000[5] = g_ship_items_l00[13].unk_000[3];
    for (i = 127; i >= 0; i--)
        g_menu_reset_blocks[i].active = 0;
}
