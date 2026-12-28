#include "common.h"
#include "structs/ship_item.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/player_bolts.h"
#include "globals/menu_reset_rows.h"
#include "structs/vendor.h"
#include "game/ui.h"

extern void PrepareVendorSelectionPreview_jp(void);
extern VendorState g_vendor_menu_state_l00;
extern ShipItem g_ship_items_l00[15];

extern PlayerBolts g_player_bolts __attribute__((sda));
extern int g_previous_pad_pressed __attribute__((sda));

/* The purchase confirmation's state machine: warn about the price, wait for a button, then buy. */
void UpdatePurchaseConfirmationDialog_jp(int *result, int *unused)
{
    int index = g_vendor_menu_state_l00.selected;
    int cost = g_vendor_menu_state_l00.rows.ship_parts[index].price;
    if (g_vendor_menu_state_l00.buy_step == 1) {
        *result = 0;
        if (g_player_bolts.counter < cost) PlayMobySound(2, 17, g_vendor_menu_state_l00.moby);
        g_vendor_menu_state_l00.buy_step = 2;
    } else if (g_vendor_menu_state_l00.buy_step == 2) {
        if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && !(g_previous_pad_pressed & 16)) {
            *result = 0;
            g_vendor_menu_state_l00.buy_step = 3;
        } else if ((g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) && !(g_previous_pad_pressed & 96)) {
            *result = 1;
            g_vendor_menu_state_l00.buy_step = 3;
        }
    } else if (g_vendor_menu_state_l00.buy_step == 3) {
        if (*result) {
            if (g_player_bolts.counter >= cost) {
                g_player_bolts.counter -= cost;
                g_player_bolts.ship_parts_shown = g_vendor_menu_state_l00.ship_look;
                g_ship_items_l00[g_vendor_menu_state_l00.rows.ship_parts[index].part].is_owned = 1;
                shop_build_vendor_list_by_flags();
                if (g_vendor_menu_state_l00.row_count < g_vendor_menu_state_l00.selected) g_vendor_menu_state_l00.selected = g_vendor_menu_state_l00.row_count;
                PlayMobySound(7, 17, g_vendor_menu_state_l00.moby);
            } else PlayMobySound(0, 17, g_vendor_menu_state_l00.moby);
        } else PlayMobySound(0, 17, g_vendor_menu_state_l00.moby);
        g_vendor_menu_state_l00.buy_step = 0;
        PrepareVendorSelectionPreview_jp();
    }
}
