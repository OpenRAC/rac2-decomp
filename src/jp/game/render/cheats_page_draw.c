#include "common.h"
#include "enums/text_id_jp.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/save.h"

#include "structs/ui_pal.h"
#include "enums/skill_point.h"
extern int text_draw_centered_small_jp(int, int y, u64 style, void *text, int length);
extern void text_draw_small_jp(int, int y, u64 style, void *text, int length);
extern void SetupGifPaging(long);
extern UiState *g_ui;
extern int g_screen_width;
extern float g_menu_alpha_scale;
extern int sprintf(char *, char *, ...);
extern int g_unlockable_options_cursor __attribute__((sda));
extern int g_menu_title_y_b __attribute__((sda));
extern unsigned char g_skill_points[] MACRO_ADDR;
extern unsigned char g_cheats[] MACRO_ADDR;
extern char g_str_localized_text_fmt[];
extern char g_str_count_fmt[];
typedef struct {
    short text;
    unsigned char index;
    unsigned char limit;
} MenuOption;
extern MenuOption g_unlockable_shop_table[] MACRO_ADDR;

/* Draws the unlockable options menu: twelve options with on or off, or the skill points still needed to unlock them. */
int cheats_page_draw_jp(void)
{
    char buf[64];
    int r, i, y, color, limit, available;
    u64 style;
    float z;

    available = count_skill_points();
    z = 0.84f;
    SetupGifPaging(0);
    r = image_table_find(g_ui->images, 0x8B);
    gfx_draw_scaled_object_two_axes((char *)r, 0x60442D00, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0x8C);
    gfx_draw_scaled_object_two_axes((char *)r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, z);
    r = image_table_find(g_ui->images, 0x8D);
    gfx_draw_scaled_object_two_axes((char *)r, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, z);
    text_draw_centered_small(g_screen_width / 2, 0x41, 0x80F0F0F0ULL, GetLocalizedString(TEXT_CHEATS), -1);
    text_draw_centered_small(g_screen_width / 2, 0x141, 0x80F0F0F0ULL, GetLocalizedString(TEXT_TOGGLE), -1);
    text_draw_centered_small(g_screen_width / 2, 0x15A, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    for (i = 0, y = 0x70; i < 12; i++) {
        limit = g_unlockable_shop_table[i].limit;
        if (limit == 100) continue;
        if (limit != 90) {
            if (available < limit) goto locked;
            goto enabled;
        }
        if (g_skill_points[SKILL_POINT_THATS_IMPOSSIBLE]) goto enabled;
locked:
        {
            color = 0x80808080;
            if (i == g_unlockable_options_cursor) color = 0x7029A1FF;
            text_draw_small_jp(0x2B, y, color, GetLocalizedString(TEXT_QUESTION_MARKS), -1);
            if (limit == 90)
                sprintf(buf, g_str_localized_text_fmt, GetLocalizedString(TEXT_THATS_IMPOSSIBLE));
            else
                sprintf(buf, g_str_count_fmt, limit, GetLocalizedString(TEXT_SKILL_POINTS));
            style = color;
            gfx_disable_screen_flag();
            r = strlen(buf);
            text_draw_centered_small_jp(0x195, y, style, buf, r);
            gfx_enable_screen_flag();
        }
        goto next;
enabled:
        {
            color = 0x80F0F0F0;
            if (i == g_unlockable_options_cursor) color = 0x7029A1FF;
            text_draw_small_jp(0x2B, y, color, GetLocalizedString(g_unlockable_shop_table[i].text), -1);
            text_draw_centered_small_jp(0x195, y, color, GetLocalizedString(g_cheats[g_unlockable_shop_table[i].index] ? 0xBD7 : 0xBD8), -1);
        }
next:
        y += 19;
    }
    DoGifPaging();
    return 0;
}
