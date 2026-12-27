#include "common.h"
#include "enums/text_id.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_bolt_count __attribute__((sda));
extern char g_str_menu_text_format[7];
extern char g_str_menu_text_short[5];

/* Draws the buy and back labels and the item picture and two text lines on the right of the panel. */
void DrawSelectedItemPurchasePanel(void) {
    int index = g_vendor_menu_state_l00.selected;
    if (g_vendor_menu_state_l00.buy_step != 0) {
        if (g_vendor_menu_state_l00.rows.ship_parts[index].price <= g_bolt_count) {
            text_draw_centered_medium(438, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_YES), -1);
            text_draw_centered_medium(438, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_NO), -1);
        } else {
            text_draw_centered_medium(438, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_BACK), -1);
        }
    } else {
        text_draw_centered_medium(438, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(TEXT_BUY), -1);
        text_draw_centered_medium(438, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(TEXT_EXIT), -1);
    }
    hud_draw_sprite(GetIconFrame(0xEAA8, 1), 402, (int)(g_pal_aspect_scale_l00 * 64.0f + 0.5f), 89,
                  (int)(g_pal_aspect_scale_l00 * 115.0f + 0.5f), 64);
    text_draw_centered_medium(445, (int)(g_pal_aspect_scale_l00 * 130.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)g_str_menu_text_format, -1);
    text_draw_centered_medium(445, (int)(g_pal_aspect_scale_l00 * 148.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)g_str_menu_text_short, -1);
}
