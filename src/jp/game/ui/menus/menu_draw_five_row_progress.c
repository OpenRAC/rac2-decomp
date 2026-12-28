#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/save.h"
/* menu_draw_five_row_progress_jp, the Japanese copy of skill_points_page_draw: the same C, with new text ids, the frame
 * line drawn by text_draw_small, and the gfx_disable_screen_flag/gfx_enable_screen_flag pair around two more draws. */
#include "structs/ui_kr.h"

extern int text_measure_width_large_2_jp(void *text, int length);
extern int text_draw_centered_small_jp(int, int y, u64 style, void *text, int length);

extern void SetupGifPaging(long);
extern UiState *g_ui;
extern int g_screen_width;
extern float g_menu_alpha_scale;

extern int sprintf(char *, char *, ...);
extern int g_skill_points_cursor __attribute__((sda));
extern int g_menu_title_y_c __attribute__((sda));
extern unsigned char g_skill_points[] MACRO_ADDR;
extern short g_skill_text_entries[][3];

int menu_draw_five_row_progress_jp(void) {
    char buf[64];
    int sprite, i, y, index, color;
    char *text;
    float depth;
    SetupGifPaging(0);
    depth = 0.0f;
    sprite = image_table_find(g_ui->images, 0xD7);
    gfx_draw_scaled_object_two_axes(sprite, 0x60442D00, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, depth);
    sprite = image_table_find(g_ui->images, 0xD8);
    gfx_draw_scaled_object_two_axes(sprite, 0x60241700, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, depth);
    sprite = image_table_find(g_ui->images, 0xD9);
    gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, depth);
    sprite = image_table_find(g_ui->images, 0xDA);
    gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, depth);
    gfx_disable_screen_flag();
    text_draw_centered_small(0xB9, 0x1B, 0x80F0F0F0ULL, GetLocalizedString(TEXT_SKILL_POINTS), -1);
    text = GetLocalizedString(TEXT_OF_SKILL_POINTS);
    sprintf(buf, text, count_skill_points(), 30);
    text_draw_small(0x92, 0x177, 0x80F0F0F0ULL, buf, -1);
    gfx_enable_screen_flag();
    text_draw_centered_small(0x1AD, 0x177, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    AppendScreenRectPacket(0x15E, 0xDA, 0x1E6, 0xDC, 0x55F0C070ULL, 0);
    if (g_skill_text_entries[g_skill_points_cursor][2] != -1) {
        gfx_disable_screen_flag();
        text_draw_centered_small(0x1A0, 0xE0, 0x80F0F0F0ULL, GetLocalizedString(g_skill_text_entries[g_skill_points_cursor][2]), -1);
        gfx_enable_screen_flag();
    }
    menu_draw_scroll_arrows_and_frame();
    for (y = 0x112, i = 0; i < 5; i++, y += 20) {
        char *label;
        index = i + g_skill_points_cursor - 2;
        if (index < 0) index += 30;
        if (index >= 30) index -= 30;
        color = 0x80F0F0F0;
        label = GetLocalizedString(g_skill_text_entries[index][0]);
        if (g_skill_points[index]) color = 0x7029A1FF;
        color &= 0xFFFFFF;
        if (i == 0 || i == 4) color |= 0x10000000;
        else if (i == 1 || i == 3) color |= VIF_DIRECT(0);
        else {
            color |= 0x70000000;
            menu_draw_text_highlight_frame(text_measure_width_large_2_jp(label, strlen(label)), color);
        }
        gfx_disable_screen_flag();
        text_draw_centered_small_jp(g_screen_width / 2, y, color, label, -1);
        gfx_enable_screen_flag();
    }
    DoGifPaging();
    return 0;
}
