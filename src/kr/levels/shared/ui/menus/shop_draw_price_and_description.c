#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"
#include "game/gameplay.h"

extern void text_draw_right_aligned_small_l00_kr(int, int y, u64 style, void *text, int length);
extern void text_draw_small_l00_kr(int, int y, u64 style, void *text, int length);
extern int text_draw_centered_small_l00_kr(int, int y, u64 style, void *text, int length);

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));

/* Draws the selected item's price with a bolt icon (in red when too expensive) and the item's name below. */
void shop_draw_price_and_description_kr(void) {
    unsigned int colors[4];
    char text[256];
    int price = g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price;
    int y;
    unsigned long long color;
    if (price > 0) {
        text_draw_right_aligned_small_l00_kr(140, (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(TEXT_COST), -1);
        colors[0] = 0x60F0F0B0;
        colors[1] = 0x60F0F0B0;
        colors[2] = 0x60F0F0B0;
        colors[3] = 0x60F0F0B0;
        hud_draw_sprite_gradient(GetIconFrame(0x7567, 0), 156,
                      (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), 16,
                      (int)(g_pal_aspect_scale_l00 * 16.0f + 0.5f), colors);
        text_format_number_with_separators(text, price);
        color = 0x80F0F0F0ULL;
        if (price > g_player_bolts) color = 0x802020F0ULL;
        text_draw_small_l00_kr(176, (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), color, (unsigned char *)text, -1);
        y = (int)(g_pal_aspect_scale_l00 * 363.0f + 0.5f) + 7;
        if (!g_is_pal_video) y -= 7;
        text_draw_centered_small_l00_kr(256, y, 0x80F0F0F0ULL,
            (unsigned char *)GetLocalizedString(level_get_native_table_entry(g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].armor)), -1);
    } else {
        y = (int)(g_pal_aspect_scale_l00 * 363.0f + 0.5f) + 7;
        if (!g_is_pal_video) y -= 7;
        text_draw_centered_small_l00_kr(256, y, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_CANT_BUY_ANY_ARMOR), -1);
    }
}
