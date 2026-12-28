#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/pad.h"
#include "globals/monsterpedia_entry.h"

#include "structs/ui_kr.h"

extern void text_draw_small_jp(int, int y, u64 style, void *text, int length);
extern void text_draw_right_aligned_small_jp(int, int y, u64 style, void *text, int length);
extern int text_draw_centered_small_jp(int, int y, u64 style, void *text, int length);
extern UiState *g_ui;
extern int g_screen_width;
extern int g_monsterpedia_cursor __attribute__((sda));
extern int g_item_list_next_row __attribute__((sda));
extern int g_menu_title_y_a __attribute__((sda));
extern unsigned short g_kill_event_counts[][2];
extern MonsterpediaEntry g_monsterpedia_entries[];
extern float g_menu_alpha_scale;
extern int g_hud_mode;
extern char g_str_menu_line_fmt[], g_str_menu_plain_text[], g_str_count_fmt[];
extern void SetupGifPaging(long);
extern int sprintf(char *, char *, ...);

/* Draws the item stats screen: stat bars, names, description and kill count of the selected item. */
int monsterpedia_page_draw_jp(void)
{
    char text[64];
    int dim_color, button_color, bar_width, center_x, count;
    char *line_format, *count_format;
    int active = 1;
    float alpha, zero = 0.0f;

    dim_color = color_ping_pong(0x60442D00, 0x80FFDE8D, 25, 0, 0);
    SetupGifPaging(0);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xAE), 0x60442D00, (float)(g_screen_width / 2), (float)g_menu_title_y_a, 1.0f, g_menu_alpha_scale, zero);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xAF), 0x60241700, (float)(g_screen_width / 2), (float)g_menu_title_y_a, 1.0f, g_menu_alpha_scale, zero);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xB0), 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_a, 1.0f, g_menu_alpha_scale, zero);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xB1), 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_a, 1.0f, g_menu_alpha_scale, zero);
    text_draw_small_jp(31, 62, 0x80F0F0F0ULL, GetLocalizedString(TEXT_HEALTH), -1);
    text_draw_small_jp(31, 92, 0x80F0F0F0ULL, GetLocalizedString(TEXT_ARMOR), -1);
    text_draw_small_jp(31, 122, 0x80F0F0F0ULL, GetLocalizedString(TEXT_TOUGHNESS), -1);
    text_draw_small_jp(31, 152, 0x80F0F0F0ULL, GetLocalizedString(TEXT_DAMAGE), -1);

    line_format = g_str_menu_line_fmt;
    sprintf(text, line_format, GetLocalizedString(TEXT_SIZE));
    count = strlen(text);
    text_draw_small_jp(31, 184, 0x80F0F0F0ULL, text, count);
    sprintf(text, line_format, GetLocalizedString(TEXT_HOME_PLANET));
    count = strlen(text);
    text_draw_small_jp(31, 201, 0x80F0F0F0ULL, text, count);
    text_draw_right_aligned_small_jp(475, 373, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT_2F42), -1);
    text_draw_centered_small(154, 26, 0x80F0F0F0ULL, GetLocalizedString(TEXT_MONSTERPEDIA), -1);

    if (g_kill_event_counts[g_monsterpedia_cursor][0] != 0 || g_kill_event_counts[g_monsterpedia_cursor][1] != 0) {
        bar_width = (int)((float)g_monsterpedia_entries[g_monsterpedia_cursor].stats[0] * 2.44f);
        if (bar_width > 244)
            bar_width = 244;
        AppendScreenRectPacket(31, 78, bar_width + 31, 88, 0x55F0C070ULL, 0);
        bar_width = (int)((float)g_monsterpedia_entries[g_monsterpedia_cursor].stats[1] * 2.44f);
        if (bar_width > 244)
            bar_width = 244;
        AppendScreenRectPacket(31, 108, bar_width + 31, 118, 0x55F0C070ULL, 0);
        bar_width = (int)((float)g_monsterpedia_entries[g_monsterpedia_cursor].stats[2] * 2.44f);
        if (bar_width > 244)
            bar_width = 244;
        AppendScreenRectPacket(31, 139, bar_width + 31, 150, 0x55F0C070ULL, 0);
        bar_width = (int)((float)g_monsterpedia_entries[g_monsterpedia_cursor].stats[3] * 2.44f);
        if (bar_width > 244)
            bar_width = 244;
        AppendScreenRectPacket(31, 169, bar_width + 31, 180, 0x55F0C070ULL, 0);
        if (g_monsterpedia_cursor < g_item_list_next_row) {
            button_color = (g_pad_state.held_unmasked & PAD_RIGHT) ? 0x80F0F0F0 : dim_color;
            {
                char *sprite = image_table_find(g_ui->images, 0x4A);
                {
                    float factor = 0.8f;
                    alpha = g_menu_alpha_scale * factor;
                }
                if (g_hud_mode == active)
                    alpha += -0.05f;
                gfx_draw_scaled_object_two_axes(sprite, button_color, 316.0f, 278.0f, 1.0f, alpha, zero);
            }
            text_draw_right_aligned_small_jp(470, 276, 0x80F0F0F0ULL, GetLocalizedString(TEXT_NEXT), -1);
        }
        if (g_monsterpedia_cursor >= 2) {
            button_color = (g_pad_state.held_unmasked & PAD_LEFT) ? 0x80F0F0F0 : dim_color;
            {
                char *sprite = image_table_find(g_ui->images, 0x4B);
                {
                    float factor = 0.8f;
                    alpha = g_menu_alpha_scale * factor;
                }
                if (g_hud_mode == 1)
                    alpha += -0.05f;
                gfx_draw_scaled_object_two_axes(sprite, button_color, 207.0f, 278.0f, 1.0f, alpha, zero);
            }
            text_draw_small_jp(55, 276, 0x80F0F0F0ULL, GetLocalizedString(TEXT_PREV), -1);
        }
        gfx_disable_screen_flag();
        center_x = g_screen_width / 2;
        text_draw_centered_small_jp(center_x, 276, 0x80F0F0F0ULL, GetLocalizedString(g_monsterpedia_entries[g_monsterpedia_cursor].name), -1);
        gfx_enable_screen_flag();
        text_draw_small_jp(156, 185, 0x80F0F0F0ULL, GetLocalizedString(g_monsterpedia_entries[g_monsterpedia_cursor].description), -1);
        if (g_monsterpedia_entries[g_monsterpedia_cursor].detail == -1) {
            sprintf(text, GetLocalizedString(0xB5E));
            count = strlen(text);
            text_draw_small_jp(156, 202, 0x80F0F0F0ULL, text, count);
        } else {
            text_draw_small_jp(156, 202, 0x80F0F0F0ULL, GetLocalizedString(g_monsterpedia_entries[g_monsterpedia_cursor].detail), -1);
        }
        count = g_kill_event_counts[g_monsterpedia_cursor][0];
        count_format = g_str_count_fmt;
        sprintf(text, count_format, count, GetLocalizedString(TEXT_ENEMIES_KILLED));
        count = strlen(text);
        text_draw_centered_small_jp(152, 228, 0x80F0F0F0ULL, text, count);
    }
    DoGifPaging();
    return 0;
}
