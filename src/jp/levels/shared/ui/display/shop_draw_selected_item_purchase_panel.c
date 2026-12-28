#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/font_window.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/vendor.h"

extern int text_draw_centered_small_l00_jp(int, int y, u64 style, void *text, int length);

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));

extern int g_bolt_count __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));

extern void text_draw_shrunk_to_width_jp(int, int, unsigned long long, unsigned char *, int, int, float);

/* The Japanese copy of DrawSelectedItemPurchasePanel. */
void shop_draw_selected_item_purchase_panel_jp(void) {
    VendorState *model = &g_vendor_menu_state_l00;
    int index = model->selected;
    int mode;
    int y;
    if (model->buy_step != 0) {
        if (model->rows.ship_parts[index].price <= g_bolt_count) {
            text_draw_shrunk_to_width_jp(444, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_YES), -1, 82, 0.7f);
            text_draw_shrunk_to_width_jp(444, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_NO), -1, 82, 0.7f);
        } else {
            int top;
            mode = g_is_pal_video;
            y = (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f);
            top = mode ? y - 11 : y;
            text_draw_shrunk_to_width_jp(444, top, 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_BACK), -1, 82, 0.7f);
        }
    } else {
        text_draw_shrunk_to_width_jp(444, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_BUY), -1, 82, 0.7f);
        text_draw_shrunk_to_width_jp(444, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_EXIT), -1, 82, 0.7f);
    }
    {
        int icon = GetIconFrame(0xEAA8, 1);
        mode = g_is_pal_video;
        y = (int)(g_pal_aspect_scale_l00 * 64.0f + 0.5f);
        hud_draw_sprite(icon, 402, mode ? y - 3 : y, 89, (int)(g_pal_aspect_scale_l00 * 115.0f + 0.5f), 64);
    }
    text_draw_centered_small_l00_jp(445, (int)(g_pal_aspect_scale_l00 * 130.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_ROTATE), -1);
    text_draw_centered_small_l00_jp(445, (int)(g_pal_aspect_scale_l00 * 148.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_SHIP), -1);
}
