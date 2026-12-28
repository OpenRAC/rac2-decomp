#include "common.h"
#include "enums/text_id_pal.h"
#include "game/text.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));
#define L00_003781B0_X ((int)(D_L00_001B25E0 * 312.0f + 0.5f))

/* Draws the buy and back prompts of the selected item, using the red text when the player
   cannot pay. */
void shop_draw_item_purchase_button_labels_jp(void)
{
    if (g_vendor_menu_state_l00.buy_step != 0) {
        if (g_player_bolts >= g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price) {
            ref_JP_L00_0037CAE8_00(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_YES), -1);
            text_draw_right_aligned_small_l00_jp(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_NO), -1);
        } else {
            text_draw_right_aligned_small_l00_jp(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_BACK), -1);
        }
    } else {
        if (g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price > 0)
            ref_JP_L00_0037CAE8_00(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_BUY), -1);
        text_draw_right_aligned_small_l00_jp(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_EXIT), -1);
    }
}
