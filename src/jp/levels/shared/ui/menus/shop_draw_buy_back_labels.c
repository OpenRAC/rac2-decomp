#include "common.h"
#include "enums/text_id_pal.h"
#include "game/text.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state_l00;
extern int g_player_bolts;
extern float g_pal_aspect_scale_l00[] __attribute__((sda));
extern int g_buy_back_label_x __attribute__((sda));
extern int g_buy_back_label_x_step __attribute__((sda));
extern int g_buy_back_label_y;

/* Draws the buy and back button labels of the selected item. */
void shop_draw_buy_back_labels_jp(void)
{

    if (g_vendor_menu_state_l00.buy_step != 0) {
        int index = g_vendor_menu_state_l00.selected;

        if (g_player_bolts >= g_vendor_menu_state_l00.rows.mods[index].price) {
            text_draw_centered_small_l00_jp(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(TEXT_YES), -1);
            text_draw_centered_small_l00_jp(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(TEXT_NO), -1);
        } else {
            text_draw_centered_small_l00_jp(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(TEXT_BACK), -1);
        }
    } else {
        text_draw_centered_small_l00_jp(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(TEXT_BUY), -1);
        text_draw_centered_small_l00_jp(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    }
}
