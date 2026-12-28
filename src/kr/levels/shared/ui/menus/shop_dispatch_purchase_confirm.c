#include "common.h"
#include "structs/ship_item.h"
#include "globals/menu_reset_rows.h"
#include "structs/space_mission.h"
#include "globals/menu_reset_blocks.h"
#include "structs/vendor.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void VendorPurchaseDialogUpdate_kr(int *cancel, int *confirm);
extern void UpdatePurchaseConfirmationDialog_kr(int *result, int *unused);
extern void UpdateSelectedItemPurchaseDialog_kr(int *answer, int *unused);

extern VendorState g_vendor_menu_state_l00;

extern int g_purchase_dialog_selection __attribute__((sda));

extern int g_purchase_dialog_result __attribute__((sda));

extern void UpdateItemPurchaseConfirmation_kr(int *a, int *b);

/* Dispatch on a mode word held in the level's own data, once the module's registry word is set. */
/* Runs the purchase confirmation step that matches the current menu mode. */
void shop_dispatch_purchase_confirm_kr(void)
{
    int mode;

    if (g_vendor_menu_state_l00.buy_step == 0)
        return;
    mode = g_vendor_menu_state_l00.mode;
    if (mode == 0)
        VendorPurchaseDialogUpdate_kr(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 1)
        UpdateItemPurchaseConfirmation_kr(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 2)
        UpdatePurchaseConfirmationDialog_kr(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (mode == 3)
        UpdateSelectedItemPurchaseDialog_kr(&g_purchase_dialog_selection, &g_purchase_dialog_result);
}
