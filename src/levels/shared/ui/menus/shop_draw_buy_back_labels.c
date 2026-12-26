#include "common.h"
#include "game/text.h"
#include "structs/vendor.h"
extern VendorState g_level_vendor_state;
extern int g_player_bolts;
extern float g_menu_slide_scale[] __attribute__((sda));
extern int g_buy_back_label_x __attribute__((sda));
extern int g_buy_back_label_x_step __attribute__((sda));
extern int g_buy_back_label_y;

/* Draws the buy and back labels for the selected item, showing buy only if the player has enough bolts. */
void shop_draw_buy_back_labels(void)
{
    VendorState *model = &g_level_vendor_state;

    if (model->buy_step != 0) {
        int index = model->selected;

        if (g_player_bolts >= g_level_vendor_state.rows.mods[index].price) {
            text_draw_centered_medium(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_menu_slide_scale[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(0x113B), -1);
            text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_menu_slide_scale[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(0x1138), -1);
        } else {
            text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_menu_slide_scale[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(0x1124), -1);
        }
    } else {
        text_draw_centered_medium(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_menu_slide_scale[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(0x1125), -1);
        text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_menu_slide_scale[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(0x2D4F), -1);
    }
}
