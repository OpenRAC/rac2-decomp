#include "common.h"
#include "structs/ui_us2.h"

typedef struct SolIds {
    int ids[2];
} SolIds;
extern SolIds g_on_off_text_ids;
extern char g_str_menu_option_format[];
extern int g_screen_width __attribute__((sda));
extern int g_widescreen_flag __attribute__((sda));
extern float g_hud_scale __attribute__((sda));
extern void prompt_bar_draw_us2(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);
extern void FontSetWindow(void *, int, int, int, int, int, int, int, int);
extern void text_draw_window_small(void *, unsigned long, char *, int);

/* Draws the on/off option menu: the prompt bar, the widescreen option line and the help text. (USA v2.00) */
void progressive_scan_screen_draw_us2(UiToggleScreen *object)
{
    char buffer[64];
    SolIds pair;
    char scratch[32];
    char *format;
    char *first;
    char *second;
    float x;
    int w, h;

    prompt_bar_draw_us2(&object->prompts);
    pair = g_on_off_text_ids;
    format = g_str_menu_option_format;
    first = GetLocalizedString(0x307B);
    second = GetLocalizedString(pair.ids[g_widescreen_flag != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(g_screen_width >> 1, 0x8C, 0x80F0F0F0UL, buffer, -1);
    x = g_hud_scale;
    w = (int)(x * 170.0f + 0.5f);
    if (w != 0)
        h = (int)(x * 379.0f + 0.5f);
    else
        h = (int)(x * 379.0f + 0.5f);
    FontSetWindow(scratch, w, h, 44, 468, 254, 222, 20, 3);
    text_draw_window_small(scratch, 0x80F0F0F0UL, GetLocalizedString(0x3136), -1);
}
