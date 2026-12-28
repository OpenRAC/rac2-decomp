#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/font_window.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/vendor.h"

extern void text_draw_window_small_l00_kr(void *layout, u64 style, void *text, int length);

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_bolt_count __attribute__((sda));

/* Draws a text box telling the player whether the selected item is at its limit. */
void shop_draw_item_limit_text_box_kr(void) {
    FontWindow copy;
    FontWindow layout;
    int index;
    float scale;
    VU1_setScissor(192, 488, 59, 195);
    if (g_vendor_menu_state_l00.buy_step == 0) return;
    index = g_vendor_menu_state_l00.selected;
    memset(&layout, 0, 24);
    scale = g_pal_aspect_scale_l00;
    layout.left = 32;
    layout.right = 386;
    layout.x = 209;
    layout.top = (short)(scale * 63.0f + 0.5f);
    layout.bottom = (short)(scale * 231.0f + 0.5f);
    layout.y = (short)(scale * 204.0f + 0.5f);
    layout.text_width = 346;
    layout.text_height = (short)(scale * 160.0f + 0.5f);
    layout.line_height = 16;
    layout.flags = 3;
    copy = layout;
    if (g_bolt_count >= g_vendor_menu_state_l00.rows.ship_parts[index].price) {
        copy.flags = 1;
        copy.y = (short)((float)(copy.top + 40) * scale + 0.5f);
        text_draw_window_small_l00_kr(&copy, 0x80F0F0F0ULL, GetLocalizedString(TEXT_PURCHASE), -1);
    } else {
        copy.flags = 1;
        copy.y = (short)((float)(copy.top + 60) * scale + 0.5f);
        text_draw_window_small_l00_kr(&copy, 0x80F0F0F0ULL, GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
    }
}
