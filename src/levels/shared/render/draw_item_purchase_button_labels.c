#include "common.h"
#include "game/text.h"
#include "structs/vendor.h"

/* Draw purchase/back labels according to the selected 12-byte record and funds. */
extern VendorState g_level_vendor_state;
extern float g_menu_slide_scale __attribute__((sda));
extern int g_player_bolts __attribute__((sda));

#define L00_003781B0_X ((int)(g_menu_slide_scale * 312.0f + 0.5f))

/* Draws the buy and back button labels depending on the selected item and the player's bolts. */
void DrawItemPurchaseButtonLabels(void)
{
    if (g_level_vendor_state.buy_step != 0) {
        if (g_player_bolts >= g_level_vendor_state.rows.armor[g_level_vendor_state.selected].price) {
            text_draw_medium(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(0x113B), -1);
            text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(0x1138), -1);
        } else {
            text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(0x1124), -1);
        }
    } else {
        if (g_level_vendor_state.rows.armor[g_level_vendor_state.selected].price > 0)
            text_draw_medium(0x28, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(0x1125), -1);
        text_draw_right_aligned_medium(0x118, L00_003781B0_X, 0x80F0F0F0UL, GetLocalizedString(0x2D4F), -1);
    }
}
