#include "common.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;
extern int g_player_bolts;
extern unsigned int g_previous_pad_pressed __attribute__((sda));
extern int g_shop_purchase_state __attribute__((sda));
extern int g_shop_flag __attribute__((sda));
extern int g_shop_selected_value __attribute__((sda));
extern void shop_close_sub_menu(void);

/* Asks the player to confirm buying the selected item, then takes the bolts and gives the item. */
void UpdateSelectedItemPurchaseDialog(int *answer, int *unused) {
    VendorState *model = (VendorState *)&g_level_vendor_state;
    int index = model->selected;
    int price = model->rows.armor[index].price;
    int state = g_level_vendor_state.buy_step;
    if (state == 1) {
        *answer = 0;
        if (g_player_bolts < price) PlayMobySound(2, 17, g_level_vendor_state.moby);
        g_level_vendor_state.buy_step = 2;
    } else if (state == 2) {
        if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && !(g_previous_pad_pressed & 0x10)) {
            *answer = 0;
            g_level_vendor_state.buy_step = 3;
        } else if ((g_pad_state.pressed_unmasked & PAD_CROSS) && !(g_previous_pad_pressed & 0x40)) {
            *answer = 1;
            g_level_vendor_state.buy_step = 3;
        }
    } else if (state == 3) {
        if (*answer) {
            if (g_player_bolts >= price && g_shop_purchase_state != 4) {
                g_shop_flag = 1;
                g_shop_selected_value = model->rows.armor[index].armor;
                PlayMobySound(7, 17, g_level_vendor_state.moby);
                g_player_bolts -= price;
                shop_set_message_text((void *)GetLocalizedString(0x2DCB));
                PlayMobySound(7, 17, g_level_vendor_state.moby);
                shop_close_sub_menu();
            } else if (g_shop_purchase_state == 4) {
                shop_set_message_text((void *)GetLocalizedString(0x2DCC));
                PlayMobySound(0, 17, g_level_vendor_state.moby);
            } else {
                shop_set_message_text((void *)GetLocalizedString(0x2DCC));
                PlayMobySound(0, 17, g_level_vendor_state.moby);
            }
        } else PlayMobySound(0, 17, g_level_vendor_state.moby);
        g_level_vendor_state.buy_step = 0;
        PrepareVendorSelectionPreview();
    }
}
