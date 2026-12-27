#include "common.h"
#include "enums/text_id.h"
#include "game/text.h"
#include "structs/vendor.h"

/* Draw purchase/back labels according to the selected 12-byte record and funds. */
extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));

#define L00_003781B0_X ((int)(D_L00_001B25E0 * 312.0f + 0.5f))

/* Draws the buy and back button labels depending on the selected item and the player's bolts. */
void DrawItemPurchaseButtonLabels(void)
{
    if (g_vendor_menu_state_l00.buy_step != 0) {
        if (g_player_bolts >= g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price) {
            text_draw_medium(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_YES), -1);
            text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_NO), -1);
        } else {
            text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_BACK), -1);
        }
    } else {
        if (g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price > 0)
            text_draw_medium(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_BUY), -1);
        text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(TEXT_EXIT), -1);
    }
}
