#include "common.h"
#include "enums/text_id_pal.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/vendor.h"
#include "game/gameplay.h"

/* Layouts measured from the selected-item panel. */
typedef struct { unsigned int word[4]; } PanelColors;
typedef struct { int price; int pad[3]; unsigned char *name; int pad2[2]; } ShopItem;
typedef struct { char prefix[0x144]; ShopItem items[0]; } ShopModel;
extern PanelColors g_menu_panel_colors;
extern int g_menu_call_state_words[] __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern int g_bolt_count __attribute__((sda));
/* PAL-only mode word and scale of the top counter, 0x120 and 0x124 past g_pal_aspect_scale_l00; the shared
   g_hud_mode_l00 is another variable in levels 5, 10, 15 and 25. */
extern int g_hud_mode __attribute__((sda));
extern float g_hud_scale __attribute__((sda));

extern void text_draw_centered_small_fitted(int, int, unsigned long long, unsigned char *, int, int, float);
extern unsigned char g_language __attribute__((sda));

extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));
extern void text_format_number_with_separators_pal(char *, int);

/* Draws the selected item's price with the bolt icon and its description text. */
void shop_draw_price_and_description_pal(void) {
    unsigned int colors[4];
    char text[256];
    int price = g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].price;
    int y;
    unsigned long long color;
    if (price > 0) {
        text_draw_right_aligned_medium(140, (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), 0x80F0F0F0ULL,
                      (unsigned char *)GetLocalizedString(TEXT_COST), -1);
        colors[0] = 0x60F0F0B0;
        colors[1] = 0x60F0F0B0;
        colors[2] = 0x60F0F0B0;
        colors[3] = 0x60F0F0B0;
        hud_draw_sprite_gradient(GetIconFrame(0x7567, 0), 156,
                      (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), 16,
                      (int)(g_pal_aspect_scale_l00 * 16.0f + 0.5f), colors);
        text_format_number_with_separators_pal(text, price);
        color = 0x80F0F0F0ULL;
        if (price > g_player_bolts) color = 0x802020F0ULL;
        text_draw_medium(176, (int)(g_pal_aspect_scale_l00 * 290.0f + 0.5f), color, (unsigned char *)text, -1);
        y = (int)(g_pal_aspect_scale_l00 * 363.0f + 0.5f) + 7;
        if (!g_is_pal_video) y -= 7;
        text_draw_centered_medium(256, y, 0x80F0F0F0ULL,
            (unsigned char *)GetLocalizedString(level_get_native_table_entry(g_vendor_menu_state_l00.rows.armor[g_vendor_menu_state_l00.selected].armor)), -1);
    } else {
        y = (int)(g_pal_aspect_scale_l00 * 363.0f + 0.5f) + 7;
        if (!g_is_pal_video) y -= 7;
        text_draw_centered_medium(256, y, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_CANT_BUY_ANY_ARMOR), -1);
    }
}

/* draw_selected_item_info_panel_pal, the PAL copy of DrawSelectedItemInfoPanel: the same C, where the top counter and
   its icon take PAL's vertical adjustments and the label text id becomes 0x10A0. */
void draw_selected_item_info_panel_pal(void) {
    PanelColors colors;
    char text[256];
    int index = g_vendor_menu_state_l00.selected;
    float v;
    int y;
    int h;
    int icon;
    int mode;
    colors = g_menu_panel_colors;
    g_menu_call_state_words[1] = 0;
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, (int)(g_pal_aspect_scale_l00 * 51.0f + 0.5f),
                  192, (int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, (int)(g_pal_aspect_scale_l00 * 51.0f + 0.5f),
                  -192, (int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, (int)(g_pal_aspect_scale_l00 * 243.0f + 0.5f),
                  192, -(int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, (int)(g_pal_aspect_scale_l00 * 243.0f + 0.5f),
                  -192, -(int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    text_draw_right_aligned_medium(270, (int)(g_pal_aspect_scale_l00 * 218.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_COST_RARITANIUM), -1);
    text_format_number_with_separators_pal(text, ((ShopModel *)&g_vendor_menu_state_l00)->items[index].price);
    text_draw_medium(270, (int)(g_pal_aspect_scale_l00 * 218.0f + 0.5f), 0x80F0F0F0ULL, (unsigned char *)text, -1);
    text_draw_centered_medium(g_screen_width >> 1, (int)(g_pal_aspect_scale_l00 * 277.0f + 0.5f), 0x80F0F0F0ULL,
                  ((ShopModel *)&g_vendor_menu_state_l00)->items[index].name, -1);
    colors.word[3] = 0x60F0F0B0;
    colors.word[2] = 0x60F0F0B0;
    colors.word[1] = 0x60F0F0B0;
    colors.word[0] = 0x60F0F0B0;
    text_format_number_with_separators_pal(text, g_bolt_count);
    v = g_hud_scale * 17.0f + 0.5f;
    text_draw_right_aligned_small(444, g_hud_mode == 1 ? (int)(v + -4.0f) : (int)v, 0x80FFFFFFULL, (unsigned char *)text, -1);
    icon = GetIconFrame(0xEAA2, 3);
    mode = g_is_pal_video;
    y = (int)(g_pal_aspect_scale_l00 * 15.0f + 0.5f);
    h = (int)(g_pal_aspect_scale_l00 * 32.0f + 0.5f);
    hud_draw_sprite_gradient(icon, 458, mode ? y - 3 : y, 32, mode ? h - 2 : h, colors.word);
}

/* draw_selected_item_purchase_panel_pal, the PAL copy of DrawSelectedItemPurchasePanel: the same panel, with its prompts drawn
   through text_draw_centered_small_fitted at scale 0.7 and moved up when g_is_pal_video is set. Retail really tests
   the language byte and carries both arms in full, although they draw the same two strings. */
void draw_selected_item_purchase_panel_pal(void) {
    int index = g_vendor_menu_state_l00.selected;
    int mode;
    int y;
    if (g_vendor_menu_state_l00.buy_step != 0) {
        if (g_vendor_menu_state_l00.rows.ship_parts[index].price <= g_bolt_count) {
            text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_YES), -1, 82, 0.7f);
            text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_NO), -1, 82, 0.7f);
        } else {
            int top;
            mode = g_is_pal_video;
            y = (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f);
            top = mode ? y - 11 : y;
            text_draw_centered_small_fitted(444, top, 0x80F0F0F0ULL,
                              (unsigned char *)GetLocalizedString(TEXT_BACK), -1, 82, 0.7f);
        }
    } else if (g_language == 2) {
        text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_BUY), -1, 82, 0.7f);
        text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_EXIT), -1, 82, 0.7f);
    } else {
        text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 190.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_BUY), -1, 82, 0.7f);
        text_draw_centered_small_fitted(444, (int)(g_pal_aspect_scale_l00 * 214.0f + 0.5f), 0x80F0F0F0ULL,
                          (unsigned char *)GetLocalizedString(TEXT_EXIT), -1, 82, 0.7f);
    }
    {
        int icon = GetIconFrame(0xEAA8, 1);
        mode = g_is_pal_video;
        y = (int)(g_pal_aspect_scale_l00 * 64.0f + 0.5f);
        hud_draw_sprite(icon, 402, mode ? y - 3 : y, 89, (int)(g_pal_aspect_scale_l00 * 115.0f + 0.5f), 64);
    }
    text_draw_centered_medium(445, (int)(g_pal_aspect_scale_l00 * 130.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_ROTATE), -1);
    text_draw_centered_medium(445, (int)(g_pal_aspect_scale_l00 * 148.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_SHIP), -1);
}
