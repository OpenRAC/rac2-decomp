#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state_l00;
extern int g_player_bolts;
extern unsigned int g_previous_pad_pressed __attribute__((sda));
extern int g_shop_saved_bolts_level_l00 __attribute__((sda));
extern int g_shop_bolts_level_override_l00 __attribute__((sda));
extern int g_shop_bolts_level_alt_l00 __attribute__((sda));
extern void shop_close_sub_menu_kr(void);
extern void PrepareVendorSelectionPreview_kr(void);

/* Handles the selected-item purchase dialog: waits for the answer, then charges bolts and confirms or plays the refusal sound. */
void UpdateSelectedItemPurchaseDialog_kr(int *answer, int *unused) {
    VendorState *model = (VendorState *)&g_vendor_menu_state_l00;
    int index = model->selected;
    int price = model->rows.armor[index].price;
    int state = g_vendor_menu_state_l00.buy_step;
    if (state == 1) {
        *answer = 0;
        if (g_player_bolts < price) PlayMobySound(2, 17, g_vendor_menu_state_l00.moby);
        g_vendor_menu_state_l00.buy_step = 2;
    } else if (state == 2) {
        if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && !(g_previous_pad_pressed & 0x10)) {
            *answer = 0;
            g_vendor_menu_state_l00.buy_step = 3;
        } else if ((g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) && !(g_previous_pad_pressed & 0x60)) {
            *answer = 1;
            g_vendor_menu_state_l00.buy_step = 3;
        }
    } else if (state == 3) {
        if (*answer) {
            if (g_player_bolts >= price && g_shop_saved_bolts_level_l00 != 4) {
                g_shop_bolts_level_override_l00 = 1;
                g_shop_bolts_level_alt_l00 = model->rows.armor[index].armor;
                PlayMobySound(7, 17, g_vendor_menu_state_l00.moby);
                g_player_bolts -= price;
                shop_set_message_text((void *)GetLocalizedString(TEXT_THANK_YOU));
                PlayMobySound(7, 17, g_vendor_menu_state_l00.moby);
                shop_close_sub_menu_kr();
            } else if (g_shop_saved_bolts_level_l00 == 4) {
                shop_set_message_text((void *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_THAT));
                PlayMobySound(0, 17, g_vendor_menu_state_l00.moby);
            } else {
                shop_set_message_text((void *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_THAT));
                PlayMobySound(0, 17, g_vendor_menu_state_l00.moby);
            }
        } else PlayMobySound(0, 17, g_vendor_menu_state_l00.moby);
        g_vendor_menu_state_l00.buy_step = 0;
        PrepareVendorSelectionPreview_kr();
    }
}
