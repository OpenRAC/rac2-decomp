#include "common.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;
extern float g_menu_slide_scale __attribute__((sda));
extern int g_bolt_count __attribute__((sda));
extern char g_str_menu_text_format[7];
extern char g_str_menu_text_short[5];

/* Draws the buy and back labels and the item picture and two text lines on the right of the panel. */
void DrawSelectedItemPurchasePanel(void) {
    VendorState *model = &g_level_vendor_state;
    int index = model->selected;
    if (model->buy_step != 0) {
        if (model->rows.ship_parts[index].price <= g_bolt_count) {
            text_draw_centered_medium(438, (int)(g_menu_slide_scale * 190.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(0x113B), -1);
            text_draw_centered_medium(438, (int)(g_menu_slide_scale * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(0x1138), -1);
        } else {
            text_draw_centered_medium(438, (int)(g_menu_slide_scale * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(0x1124), -1);
        }
    } else {
        text_draw_centered_medium(438, (int)(g_menu_slide_scale * 190.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(0x1125), -1);
        text_draw_centered_medium(438, (int)(g_menu_slide_scale * 214.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(0x2D4F), -1);
    }
    hud_draw_sprite(GetIconFrame(0xEAA8, 1), 402, (int)(g_menu_slide_scale * 64.0f + 0.5f), 89,
                  (int)(g_menu_slide_scale * 115.0f + 0.5f), 64);
    text_draw_centered_medium(445, (int)(g_menu_slide_scale * 130.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)g_str_menu_text_format, -1);
    text_draw_centered_medium(445, (int)(g_menu_slide_scale * 148.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)g_str_menu_text_short, -1);
}
