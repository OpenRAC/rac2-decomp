#include "enums/text_id_kr.h"
#include "names.h"
/* func_KR_002DB0A0: v2.00's copy of the menu list, where every size of text has the same font. */
#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "globals/page_level_select_one.h"
#include "structs/menu.h"
#include "structs/text/korean_font.h"
#include "structs/render/render_localized_ui_entry_list.h"

extern MenuSystem g_menu_system;
extern PageLevelSelectOne g_page_level_select_one, g_page_level_select;
extern MenuDescriptor g_menu_widget_a, g_menu_widget_b, g_menu_widget_c, g_menu_widget_d, g_menu_widget_e, g_menu_widget_f;
extern KoreanGlyph g_font_glyphs_medium_kr[];
/* Pairs of text ids: the id to look for, then the id of the text it is formatted with. */
extern int g_menu_text_id_table[];
extern char g_menu_text_buffer[], g_str_render_text_fmt[];
extern int g_text_shadow_offset_x __attribute__((sda)), g_text_shadow_offset_y __attribute__((sda));
extern void SetupGifPaging(int);
extern unsigned long GetEffectTextureDescriptor_kr(int);
extern int measure_text_width_kr(void *text, int count, KoreanGlyph *glyphs);
extern void text_draw_line_kr(int x, int y, u64 color, void *text, int count, u64 texture, KoreanGlyph *glyphs);
extern int sprintf(char *, char *, ...);

/* Draws a menu's list of text rows, as RAC1's render_localized_ui_entry_list, with RAC2's formatted rows. (Korea) */
int render_localized_ui_entry_list_kr(MenuDescriptor *menu) {
    int selection_index;
    int entry_index;
    int focused;
    KoreanGlyph *glyphs;
    int font_texture_index;
    int row_height;
    int half_width;
    int maximum_text_width;
    int font_height;
    int entry_count;
    MenuItem *entry;
    MenuItem *scan_entry;
    int selected_entry;
    int enabled;
    int color;
    char *text_id;
    char *secondary_text;
    int x;
    int y;
    int text_width;
    int flags;
    int menu_width;
    MenuItem *selected_item;
    int shadow_y;
    int shadow_x;
    font_height = KOREAN_LETTER_SIZE;
    font_texture_index = 1;
    glyphs = g_font_glyphs_medium_kr;
    focused = g_menu_system.current->focus == menu;
    if (menu->flags & 4) {
        font_height = KOREAN_LETTER_SIZE;
        font_texture_index = 1;
        glyphs = g_font_glyphs_medium_kr;
    }
    if (menu->flags & 8) {
        font_height = KOREAN_LETTER_SIZE;
        font_texture_index = 1;
        glyphs = g_font_glyphs_medium_kr;
    }
    /* FAKEMATCH: the one-pass group keeps the item count in its own register; it may be the authors' own macro */
    do {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    } while (0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    entry_count = 0;
    entry = menu->items;
    while (entry->text_id != 0) {
        entry++;
        entry_count++;
    }

    if (menu->flags & 0x10) {
        row_height = font_height + 3;
    } else {
        row_height = menu->height / (entry_count + 1);
    }
    half_width = menu->width >> 1;
    maximum_text_width = 0;
    /* FAKEMATCH: half the font height; the two extra terms are 0 and only change the order of two instructions */
    y = (row_height - ((font_height + font_height / 32 + (font_height >> 31)) >> 1)) - 1;
    if (menu->flags & 0x4000) {
        scan_entry = menu->items;
        if (scan_entry[0].text_id != 0) {
            entry_index = 0;
            do {
                text_width = measure_text_width_kr(
                    GetLocalizedString(scan_entry[entry_index].text_id), -1, glyphs);
                entry_index++;
                maximum_text_width =
                    (maximum_text_width < text_width) ? text_width : maximum_text_width;
                scan_entry = menu->items;
            } while (menu->items[entry_index].text_id != 0);
        }
    }
    flags = menu->flags;
    menu_width = menu->width;
    if (flags & 0x20000) {
        if (menu_width < (maximum_text_width + 6)) {
            if (!(flags & 8)) {
                menu->flags = flags | 8;
                return 1;
            }
        }
    }
    selection_index = 0;
    maximum_text_width = (menu_width < maximum_text_width) ? menu_width : maximum_text_width;
    if (menu->items[0].text_id != 0) {
        do {
            selected_entry = 0;
            if (focused) {
                selected_entry = menu->selected_entry == selection_index;
            }
            selected_item = (MenuItem *)((unsigned int)(selection_index * sizeof(MenuItem)) + (unsigned int)menu->items);
            enabled = selected_item->enabled != 0;
            if (menu->flags & 2) {
                color = 0x80FFA888;
            } else if (selected_entry) {
                if (enabled) {
                    goto fade_timer;
                }
                color = 0x80006060;
            } else if (enabled) {
            fade_timer:
                color = menu_blend_highlight_color(selected_item->fade_timer, -1, -1);

            } else {
                color = 0x80303030;
            }
            text_id = GetLocalizedString(menu->items[selection_index].text_id);
            if ((g_menu_system.current == &g_page_level_select_one || g_menu_system.current == &g_page_level_select) &&
                (menu == &g_menu_widget_a || menu == &g_menu_widget_b || menu == &g_menu_widget_c ||
                 menu == &g_menu_widget_d || menu == &g_menu_widget_e || menu == &g_menu_widget_f)) {
                int j, found = -1;
                j = 0;
                while (j < 14) {
                    if (g_menu_text_id_table[j] == menu->items[selection_index].text_id) {
                        found = j + 1;
                        break;
                    }
                    j += 2;
                }
                if (found >= 0) {
                    FastMemSet(g_menu_text_buffer, 0, 256);
                    text_id = GetLocalizedString(menu->items[selection_index].text_id);
                    sprintf(g_menu_text_buffer, g_str_render_text_fmt,
                                 GetLocalizedString(g_menu_text_id_table[found]), text_id);
                    text_id = g_menu_text_buffer;
                }
            }
            if (menu->items[selection_index].enabled == 2) {
                text_id = GetLocalizedString(TEXT_QUESTION_MARKS);
            }
            x = half_width - (measure_text_width_kr(text_id, -1, glyphs) >> 1);
            if (menu->flags & 0x40) {
                x = 4;
            } else if (menu->flags & 0x4000) {
                x = half_width - (maximum_text_width >> 1);
            }
            gfx_disable_screen_flag();
            text_draw_line_kr(x + g_text_shadow_offset_x, y + g_text_shadow_offset_y, 0x80000000L, text_id, -1,
                       GetEffectTextureDescriptor_kr(font_texture_index), glyphs);
            gfx_enable_screen_flag();
            if (menu->flags & 0x80) {
                gfx_disable_screen_flag();
            }
            text_draw_line_kr(x, y, color, text_id, -1, GetEffectTextureDescriptor_kr(font_texture_index), glyphs);
            y += row_height;
            if (menu->items[selection_index].secondary_text_id != 0) {
                gfx_disable_screen_flag();
                shadow_x = x + g_text_shadow_offset_x;
                shadow_y = y + g_text_shadow_offset_y;
                secondary_text = GetLocalizedString(menu->items[selection_index].secondary_text_id);
                text_draw_line_kr(shadow_x, shadow_y, 0x80000000L, secondary_text, -1,
                           GetEffectTextureDescriptor_kr(font_texture_index), glyphs);
                if (!(menu->flags & 0x80)) {
                    gfx_enable_screen_flag();
                }
                text_draw_line_kr(x, y, color,
                           GetLocalizedString(menu->items[selection_index].secondary_text_id), -1,
                           GetEffectTextureDescriptor_kr(font_texture_index), glyphs);
                y += row_height;
            }
            if (menu->flags & 0x80) {
                gfx_enable_screen_flag();
            }
            selection_index++;
        } while (menu->items[selection_index].text_id != 0);
    }
    DoGifPaging();
    return 2;
}
