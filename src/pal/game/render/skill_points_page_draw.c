#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/save.h"

#include "structs/ui_pal.h"
extern void SetupGifPaging(long);
extern UiState *g_ui;
extern int g_screen_width;
extern float g_menu_alpha_scale;
extern int sprintf(char *, char *, ...);
extern int g_skill_points_cursor __attribute__((sda));
extern int g_menu_title_y_c __attribute__((sda));
extern unsigned char g_skill_points[] MACRO_ADDR;
extern short g_skill_text_entries[][3];

/* Draws the skill points progress menu: five rows around the cursor, the skill point count out of 30 and the description of the selected entry. (PAL) */
int skill_points_page_draw_pal(void) {
    char buf[64];
    int r, i, y, entry_index, color;
    char *format_text;
    float z;
    SetupGifPaging(0);
    z = 0.0f;
    r = image_table_find(g_ui->images, 0xD7);
    gfx_draw_scaled_object_two_axes(r, 0x60442D00, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xD8);
    gfx_draw_scaled_object_two_axes(r, 0x60241700, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xD9);
    gfx_draw_scaled_object_two_axes(r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0xDA);
    gfx_draw_scaled_object_two_axes(r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_c, 1.0f, g_menu_alpha_scale, z);
    gfx_disable_screen_flag();
    text_draw_centered_small(0xB9, 0x1B, 0x80F0F0F0ULL, GetLocalizedString(TEXT_SKILL_POINTS), -1);
    format_text = GetLocalizedString(TEXT_OF_SKILL_POINTS);
    sprintf(buf, format_text, count_skill_points(), 30);
    text_draw_small(0x46, 0x175, 0x80F0F0F0ULL, buf, -1);
    gfx_enable_screen_flag();
    text_draw_centered_small(0x1AD, 0x177, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    AppendScreenRectPacket(0x15E, 0xDA, 0x1E6, 0xDC, 0x55F0C070ULL, 0);
    if (g_skill_text_entries[g_skill_points_cursor][2] != -1)
        text_draw_centered_medium(0x1A0, 0xE0, 0x80F0F0F0ULL, GetLocalizedString(g_skill_text_entries[g_skill_points_cursor][2]), -1);
    menu_draw_scroll_arrows_and_frame();
    for (y = 0x112, i = 0; i < 5; i++, y += 20) {
        char *row_text;
        entry_index = i + g_skill_points_cursor - 2;
        if (entry_index < 0) entry_index += 30;
        if (entry_index >= 30) entry_index -= 30;
        color = 0x80F0F0F0;
        row_text = GetLocalizedString(g_skill_text_entries[entry_index][0]);
        if (g_skill_points[entry_index]) color = 0x7029A1FF;
        color &= 0xFFFFFF;
        if (i == 0 || i == 4) color |= 0x10000000;
        else if (i == 1 || i == 3) color |= VIF_DIRECT(0);
        else {
            color |= 0x70000000;
            menu_draw_text_highlight_frame(text_measure_width_medium(row_text, strlen(row_text)), color);
        }
        text_draw_centered_medium(g_screen_width / 2, y, color, row_text, -1);
    }
    DoGifPaging();
    return 0;
}
