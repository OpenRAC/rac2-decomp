#include "common.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/player_bolts.h"
#include "globals/menu_reset_rows.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;
extern MenuResetRows g_menu_reset_rows[15];

extern PlayerBolts g_player_bolts __attribute__((sda));
extern int g_previous_pad_pressed __attribute__((sda));
extern void shop_build_vendor_list_by_flags(void);

/* The purchase confirmation's state machine: warn about the price, wait for a button, then buy. */
void UpdatePurchaseConfirmationDialog(int *result, int *unused)
{
    VendorState *model = &g_level_vendor_state;
    int index = model->selected;
    int cost = model->rows.ship_parts[index].price;
    if (model->buy_step == 1) {
        *result = 0;
        if (g_player_bolts.counter < cost) PlayMobySound(2, 17, model->moby);
        model->buy_step = 2;
    } else if (model->buy_step == 2) {
        if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && !(g_previous_pad_pressed & 16)) {
            *result = 0;
            g_level_vendor_state.buy_step = 3;
        } else if ((g_pad_state.pressed_unmasked & PAD_CROSS) && !(g_previous_pad_pressed & 64)) {
            *result = 1;
            g_level_vendor_state.buy_step = 3;
        }
    } else if (model->buy_step == 3) {
        if (*result) {
            if (g_player_bolts.counter >= cost) {
                g_player_bolts.counter -= cost;
                g_player_bolts.last_item = model->ship_look;
                g_menu_reset_rows[g_level_vendor_state.rows.ship_parts[index].part].unk_000[6] = 1;
                shop_build_vendor_list_by_flags();
                if (model->row_count < model->selected) model->selected = model->row_count;
                PlayMobySound(7, 17, model->moby);
            } else PlayMobySound(0, 17, model->moby);
        } else PlayMobySound(0, 17, model->moby);
        g_level_vendor_state.buy_step = 0;
        PrepareVendorSelectionPreview();
    }
}
