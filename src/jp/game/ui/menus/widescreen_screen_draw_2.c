#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/map_overlay.h"
#include "structs/ui_kr.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/map_spot_entry.h"
#include "structs/menu_vtable.h"

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the on/off option menu: the prompt bar and the current setting. */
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
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7BB9 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Draws a one-option menu: the prompt bar and the current setting. */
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
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7BBA != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

extern void *prompt_bar_construct_jp(void *);
extern unsigned long long option_list_construct(void *);

/* Destroys a list page: its prompt bar and list widgets. */
void *list_page_construct_jp(UiListPage *object) {
    prompt_bar_construct_jp(&object->prompts);
    option_list_construct(&object->list);
    return object;
}

extern void *label_construct(void *);

/* Destroys a simple list page: its prompt bar and list widget. */
void *help_log_screen_construct_jp(UiHelpLogScreen *object) {
    prompt_bar_construct_jp(&object->prompts);
    label_construct(&object->label);
    return object;
}

extern int *widget_get_colors(char *);
static __inline__ void SetColor_0033B910(UiIcon *widget, int color)
{
    *widget_get_colors(widget) = color;
}
