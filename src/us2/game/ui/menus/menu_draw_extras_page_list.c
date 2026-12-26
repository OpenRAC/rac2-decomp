#include "include_asm.h"

#include "common.h"
#include "structs/ui_us2.h"
extern UiState *g_ui;
extern int g_screen_width;
extern int g_extras_list_title_y __attribute__((sda));
extern int g_extras_page_cursor __attribute__((sda));
extern int g_extras_page_unlocked[] SDATA(D_001ABA08);
extern short g_extras_page_text_ids[] MACRO_ADDR;
extern float g_menu_alpha_scale;
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void *image_table_find(char *, int);
extern void gfx_draw_scaled_object_two_axes(char *, int, float, float, float, float, float);
extern char *GetLocalizedString(int);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);
extern int text_draw_centered_medium(int, int, unsigned long, char *, int);
extern int func_001157AC(char *);
extern int text_measure_width_medium(char *, int);
extern void menu_draw_scroll_arrows_and_frame(void);
extern void menu_draw_text_highlight_frame(int, unsigned int);

/* Draws the extras page list with five rows around the cursor, locked pages as question text. */
int movies_page_draw_us2(void)
{
    int i, y = 274;
    float depth;

    SetupGifPaging(0);
    depth = 0.0f;
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xD7), 0x60442D00, (float)(g_screen_width / 2), (float)g_extras_list_title_y, 1.0f, g_menu_alpha_scale, depth);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xD8), 0x60241700, (float)(g_screen_width / 2), (float)g_extras_list_title_y, 1.0f, g_menu_alpha_scale, depth);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xD9), 0x55F0C070, (float)(g_screen_width / 2), (float)g_extras_list_title_y, 1.0f, g_menu_alpha_scale, depth);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xDD), 0x55F0C070, (float)(g_screen_width / 2), (float)g_extras_list_title_y, 1.0f, g_menu_alpha_scale, depth);
    text_draw_centered_small(179, 27, 0x80F0F0F0UL, GetLocalizedString(0x3095), -1);
    text_draw_centered_small(353, 375, 0x80F0F0F0UL, GetLocalizedString(0x2BE5), -1);
    text_draw_centered_small(181, 375, 0x80F0F0F0UL, GetLocalizedString(0x2C0B), -1);
    menu_draw_scroll_arrows_and_frame();
    for (i = 0; i < 5; i++, y += 20) {
        int index = i + g_extras_page_cursor - 2, key;
        unsigned int color;
        char *text;

        if (index < 0)
            index += 5;
        if (index >= 5)
            index -= 5;
        key = g_extras_page_unlocked[index] ? g_extras_page_text_ids[index * 2] : 0x2C56;
        text = GetLocalizedString(key);
        if (i == 0 || i == 4)
            color = 0x10F0F0F0;
        else if (i == 1 || i == 3)
            color = 0x50F0F0F0;
        else {
            color = 0x70F0F0F0;
            menu_draw_text_highlight_frame(text_measure_width_medium(text, func_001157AC(text)), 0x70F0F0F0);
        }
        text_draw_centered_medium(g_screen_width / 2, y, color, text, -1);
    }
    DoGifPaging();
    return 0;
}
