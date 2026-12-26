#include "common.h"
#include "structs/vendor.h"
extern VendorState g_level_vendor_state;
extern int g_purchase_dialog_selection __attribute__((sda));
extern int g_purchase_dialog_result __attribute__((sda));
extern void VendorPurchaseDialogUpdate(int *a, int *b);
extern void UpdateItemPurchaseConfirmation(int *a, int *b);
extern void UpdatePurchaseConfirmationDialog(int *a, int *b);
extern void UpdateSelectedItemPurchaseDialog(int *a, int *b);

/* Dispatch on a mode word held in the level's own data, once the module's registry word is set. */
void shop_dispatch_purchase_confirm_pal(void)
{
    VendorState *d = &g_level_vendor_state;
    int v;

    if (d->buy_step == 0)
        return;
    v = d->mode;
    if (v == 0)
        VendorPurchaseDialogUpdate(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (v == 1)
        UpdateItemPurchaseConfirmation(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (v == 2)
        UpdatePurchaseConfirmationDialog(&g_purchase_dialog_selection, &g_purchase_dialog_result);
    else if (v == 3)
        UpdateSelectedItemPurchaseDialog(&g_purchase_dialog_selection, &g_purchase_dialog_result);
}
