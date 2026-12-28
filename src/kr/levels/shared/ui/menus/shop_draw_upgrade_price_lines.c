#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/save.h"
#include "structs/vendor.h"

#include "structs/weapon_row.h"
#include "game/render.h"

extern int text_draw_centered_small_l00_kr(int, int y, u64 style, void *text, int length);
extern int text_measure_width_third_set_l00_kr(char *text, int length);
extern VendorState g_vendor_menu_state_l00;
extern unsigned char g_weapon_mods_owned[] __attribute__((sda));
extern int g_shop_upgrade_string_ids[] __attribute__((sda));
extern char g_str_shop_price_format[10];
extern char g_str_shop_price_line_format[9];
extern char g_str_shop_upgrade_format[9];
extern int g_shop_price_line_x __attribute__((sda));
extern int g_shop_price_line_y;
extern int g_shop_price_line_extra_y;
extern int g_shop_price_second_x __attribute__((sda));
extern int g_shop_price_second_y;
extern int g_shop_price_third_x __attribute__((sda));
extern int g_shop_price_third_y;
extern float g_pal_aspect_scale_l00;
extern int sprintf(char *, char *, ...);

/* Draws the upgrade name, its price and the player's current amount, each with a bolt icon, unless the upgrade is already owned. */
extern int text_measure_width_first_font_l00_kr(unsigned char *text, int count, float scale);

void shop_draw_upgrade_price_lines_kr(void) {
    char first[256];
    char second[256];
    unsigned int colors[4];
    int group = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item;
    int slot = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].mod;
    int handle;
    int width;
    if (((unsigned long)g_weapon_mods_owned[group] & ((1 << (slot * 2)) & 255UL)) != 0) return;
    if (group != 0) {
        sprintf(first, g_str_shop_price_format,
            (unsigned char *)GetLocalizedString(g_shop_upgrade_string_ids[slot]),
            (unsigned char *)GetLocalizedString((&g_weapon_table_l00[g_item_slot_to_record[g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].item]])->name_text));
        text_draw_centered_small_l00_kr(g_shop_price_second_x, (int)((float)g_shop_price_second_y * g_pal_aspect_scale_l00 + 0.5f),
                      0x80F0F0F0ULL, (unsigned char *)first, -1);
    }
    text_format_number_with_separators(first, g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.selected].price);
    sprintf(second, g_str_shop_price_line_format, (unsigned char *)GetLocalizedString(TEXT_COST), first,
        (unsigned char *)GetLocalizedString(TEXT_PLATINUM));
    text_draw_centered_small_l00_kr(g_shop_price_line_x, (int)((float)g_shop_price_line_y * g_pal_aspect_scale_l00 + 0.5f),
                  0x80F0F0F0ULL, (unsigned char *)second, -1);
    colors[0] = 0x60F0F0B0;
    colors[1] = 0x60F0F0B0;
    colors[2] = 0x60F0F0B0;
    colors[3] = 0x60F0F0B0;
    handle = GetIconFrame(0xEAA2, 0);
    width = text_measure_width_third_set_l00_kr((unsigned char *)second, -1);
    hud_draw_sprite_gradient(handle, g_shop_price_line_x + (width >> 1) + 4,
                  (int)((float)g_shop_price_line_extra_y * g_pal_aspect_scale_l00 + 0.5f), 16,
                  (int)(g_pal_aspect_scale_l00 * 16.0f + 0.5f), colors);
    sprintf(first, g_str_shop_upgrade_format, (unsigned char *)GetLocalizedString(TEXT_YOUVE_GOT),
        count_free_platinum_bolts(), (unsigned char *)GetLocalizedString(TEXT_PLATINUM));
    DrawCenteredScaledText(g_shop_price_third_x, (int)((float)g_shop_price_third_y * g_pal_aspect_scale_l00 + 0.5f),
                  0x80F0F0F0ULL, (unsigned char *)first, -1, 0.9f);
    handle = GetIconFrame(0xEAA2, 0);
    width = text_measure_width_first_font_l00_kr((unsigned char *)first, -1, 0.9f);
    hud_draw_sprite_gradient(handle, g_shop_price_third_x + (width >> 1) + 4,
                  (int)((float)g_shop_price_third_y * g_pal_aspect_scale_l00 + 0.5f), 16,
                  (int)(g_pal_aspect_scale_l00 * 16.0f + 0.5f), colors);
}
