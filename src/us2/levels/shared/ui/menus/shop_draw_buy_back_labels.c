#include "common.h"
#include "enums/text_id.h"
#include "game/text.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state_l00;
extern int g_player_bolts;
extern float g_pal_aspect_scale_l00[] __attribute__((sda));
extern int g_buy_back_label_x __attribute__((sda));
extern int g_buy_back_label_x_step __attribute__((sda));
extern int g_buy_back_label_y;

/* Draws the buy and back labels for the selected item, showing buy only if the player has enough bolts. */
void shop_draw_buy_back_labels_us2(void)
{

    if (g_vendor_menu_state_l00.buy_step != 0) {
        int index = g_vendor_menu_state_l00.selected;

        if (g_player_bolts >= g_vendor_menu_state_l00.rows.mods[index].price) {
            text_draw_centered_medium(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(0x31C7), -1);
            text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(0x31C4), -1);
        } else {
            text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                              0x80F0F0F0ULL, GetLocalizedString(TEXT_QWARK_STARTS_A_NEW_JOB), -1);
        }
    } else {
        text_draw_centered_medium(g_buy_back_label_x, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(TEXT_QWARK_GETS_TO_TEST_THE_CROTCHITIZER_OUCH), -1);
        text_draw_centered_medium(g_buy_back_label_x + g_buy_back_label_x_step, (int)((float)g_buy_back_label_y * g_pal_aspect_scale_l00[0] + 0.5f),
                          0x80F0F0F0ULL, GetLocalizedString(0x2BE5), -1);
    }
}
