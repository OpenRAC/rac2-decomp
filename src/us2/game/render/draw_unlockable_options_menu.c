#include "include_asm.h"

#include "common.h"
#include "enums/item_id.h"
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void *table_find_by_id(char *, int);
extern void gfx_draw_scaled_object_two_axes(char *, int, float, float, float, float, float);
extern char *GetLocalizedString(int);
extern int text_draw_centered_small(int, int, u64, char *, int);
extern int text_draw_centered_medium(int, int, u64, char *, int);
extern int func_001157AC(char *);
extern char *g_resident_data_base;
extern int g_screen_width;
extern float g_menu_alpha_scale;
extern void gfx_disable_screen_flag(void);
extern void gfx_enable_screen_flag(void);
extern int save_count_nonzero_flags(void);
extern int sprintf(char *, char *, ...);
extern void text_draw_medium(int, int, u64, char *, int);
extern int g_unlockable_options_cursor __attribute__((sda));
extern int g_menu_title_y_b __attribute__((sda));
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern unsigned char g_unlocked_item_flags[] MACRO_ADDR;
extern char g_str_localized_text_fmt[];
extern char g_str_count_fmt[];
typedef struct {
    short text;
    unsigned char index;
    unsigned char limit;
} MenuOption;
extern MenuOption g_unlockable_shop_table[] MACRO_ADDR;

/* Draws the unlockable options list: each option with its on or off state, or the count needed to unlock it. */
int DrawUnlockableOptionsMenu_us2(void)
{
    char text[64];
    int sprite, i, y, color, limit, available;
    u64 style;
    float depth;

    available = save_count_nonzero_flags();
    depth = 0.84f;
    SetupGifPaging(0);
    sprite = table_find_by_id(g_resident_data_base + 0x8710, 0x8B);
    gfx_draw_scaled_object_two_axes((char *)sprite, 0x60442D00, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, depth);
    sprite = table_find_by_id(g_resident_data_base + 0x8710, 0x8C);
    gfx_draw_scaled_object_two_axes((char *)sprite, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, depth);
    sprite = table_find_by_id(g_resident_data_base + 0x8710, 0x8D);
    gfx_draw_scaled_object_two_axes((char *)sprite, 0x55F0C070, (float)(g_screen_width / 2), (float)g_menu_title_y_b, 1.0f, g_menu_alpha_scale, depth);
    text_draw_centered_small(g_screen_width / 2, 0x41, 0x80F0F0F0ULL, GetLocalizedString(0x2CA8), -1);
    text_draw_centered_small(g_screen_width / 2, 0x141, 0x80F0F0F0ULL, GetLocalizedString(0x2BE4), -1);
    text_draw_centered_small(g_screen_width / 2, 0x15A, 0x80F0F0F0ULL, GetLocalizedString(0x2BE5), -1);
    for (i = 0, y = 0x70; i < 12; i++) {
        limit = g_unlockable_shop_table[i].limit;
        if (limit == 100) continue;
        if (limit != 90) {
            if (available < limit) goto locked;
            goto enabled;
        }
        if (g_item_enabled_flags[ITEM_NONE]) goto enabled;
locked:
        {
            color = 0x80808080;
            if (i == g_unlockable_options_cursor) color = 0x7029A1FF;
            text_draw_medium(0x2B, y, color, GetLocalizedString(0x2C56), -1);
            if (limit == 90)
                sprintf(text, g_str_localized_text_fmt, GetLocalizedString(0x2CBE));
            else
                sprintf(text, g_str_count_fmt, limit, GetLocalizedString(0x2CA6));
            style = color;
            gfx_disable_screen_flag();
            sprite = func_001157AC(text);
            text_draw_centered_medium(0x195, y, style, text, sprite);
            gfx_enable_screen_flag();
        }
        goto next;
enabled:
        {
            color = 0x80F0F0F0;
            if (i == g_unlockable_options_cursor) color = 0x7029A1FF;
            text_draw_medium(0x2B, y, color, GetLocalizedString(g_unlockable_shop_table[i].text), -1);
            text_draw_centered_medium(0x195, y, color, GetLocalizedString(g_unlocked_item_flags[g_unlockable_shop_table[i].index] ? 0x2C5C : 0x2C5D), -1);
        }
next:
        y += 19;
    }
    DoGifPaging();
    return 0;
}
