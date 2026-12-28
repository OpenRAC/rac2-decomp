#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/map_overlay.h"
#include "structs/ui_pal.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/map_spot_entry.h"
#include "structs/menu_vtable.h"

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the on/off option page: the prompt bar and a centred line with the option's current state. */
void widescreen_screen_draw_jp(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_jp(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C39 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Draws a single-toggle option page: the prompt bar and a centred line with the option's current state. */
void vibration_screen_draw_jp(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw_jp(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_VIBRATION);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C3A != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

extern int *widget_get_colors(char *);
static __inline__ void SetColor_0033B910(UiIcon *widget, int color)
{
    *widget_get_colors(widget) = color;
}
