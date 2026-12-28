#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/render.h"

#include "structs/ui_kr.h"

extern int text_measure_width_large_2_kr(void *text, int length);
extern int text_draw_centered_small_kr(int, int y, u64 style, void *text, int length);
extern void SetupGifPaging(int);
extern UiState *g_ui;
extern int g_screen_width;
extern float g_menu_alpha_scale;
extern int g_eight_entry_cursor __attribute__((sda));
extern int g_entry_list_title_y __attribute__((sda));
extern unsigned char g_special_item_collected_flags[8] __attribute__((sda));
extern short g_entry_list_text_ids[] MACRO_ADDR;

/* Draws the list of eight entries with five rows around the cursor, uncollected ones as locked text. */
int short_cuts_page_draw_kr(void) {
    int i, y, entry_index, color;
    int r;
    char *row_text;
    float z;
    SetupGifPaging(0);
    z = 0.0f;
    r = image_table_find(g_ui->images, 0xD7);
    gfx_draw_scaled_object_two_axes(r, 0x60442D00, (float)(g_screen_width / 2), (float)g_entry_list_title_y, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xD8);
    gfx_draw_scaled_object_two_axes(r, 0x60241700, (float)(g_screen_width / 2), (float)g_entry_list_title_y, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xD9);
    gfx_draw_scaled_object_two_axes(r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_entry_list_title_y, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xDD);
    gfx_draw_scaled_object_two_axes(r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_entry_list_title_y, 1.0f, g_menu_alpha_scale, z);
    text_draw_centered_small(0xB3, 0x1B, 0x80F0F0F0ULL, GetLocalizedString(TEXT_SHORT_CUTS), -1);
    text_draw_centered_small(0x161, 0x177, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    text_draw_centered_small(0xB5, 0x177, 0x80F0F0F0ULL, GetLocalizedString(TEXT_SELECT), -1);
    menu_draw_scroll_arrows_and_frame();
    for (i = 0, y = 0x112; i < 5; i++, y += 20) {
        entry_index = i + g_eight_entry_cursor - 2;
        if (entry_index < 0) entry_index += 8;
        if (entry_index >= 8) entry_index -= 8;
        row_text = GetLocalizedString(g_special_item_collected_flags[entry_index] ? g_entry_list_text_ids[entry_index] : 0x2C56);
        if (i == 0 || i == 4) color = 0x10F0F0F0;
        else if (i == 1 || i == 3) color = 0x50F0F0F0;
        else {
            color = 0x70F0F0F0;
            menu_draw_text_highlight_frame(text_measure_width_large_2_kr(row_text, strlen(row_text)), 0x70F0F0F0);
        }
        text_draw_centered_small_kr(g_screen_width / 2, y, color, row_text, -1);
    }
    DoGifPaging();
    return 0;
}
