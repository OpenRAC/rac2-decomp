#include "common.h"
#include "structs/font_window.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/vendor.h"
extern VendorState g_level_vendor_state;
extern float g_menu_slide_scale __attribute__((sda));
extern int g_bolt_count __attribute__((sda));
/* Retail consumes a 24-byte layout and the complete 64-bit color word. */

/* Draws a text box telling the player whether the selected item is at its limit. */
void shop_draw_item_limit_text_box(void) {
    FontWindow copy;
    FontWindow layout;
    VendorState *model;
    int index;
    float scale;
    gfx_set_scissor_clamped(192, 488, 59, 195);
    model = &g_level_vendor_state;
    if (model->buy_step == 0) return;
    index = model->selected;
    memset(&layout, 0, 24);
    scale = g_menu_slide_scale;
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
    if (g_bolt_count >= model->rows.ship_parts[index].price) {
        copy.flags = 1;
        copy.y = (short)((float)(copy.top + 40) * scale + 0.5f);
        text_draw_window_medium(&copy, 0x80F0F0F0ULL, GetLocalizedString(0x1129), -1);
    } else {
        copy.flags = 1;
        copy.y = (short)((float)(copy.top + 60) * scale + 0.5f);
        text_draw_window_medium(&copy, 0x80F0F0F0ULL, GetLocalizedString(0x1128), -1);
    }
}
