#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/moby.h"

typedef struct { int ids[2]; } SolTextPair2;
extern SolTextPair2 g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern unsigned char g_subtitles_option __attribute__((sda));
extern unsigned char g_toggle_option_a __attribute__((sda));
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the two-toggle option page: the prompt bar and one centred line per option, the selected one brighter. */
void helpdesk_screen_draw_jp(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair2 pair;
    char *first;
    char *label;
    char *second;
    char *format;
    int color;

    prompt_bar_draw_jp(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_TEXT);
    second = GetLocalizedString(pair.ids[g_toggle_option_a != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0x96, color, buffer, -1);

    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label = GetLocalizedString(TEXT_VOICE);
    second = GetLocalizedString(pair.ids[g_subtitles_option != 0]);
    sprintf(buffer, format, label, second);
    text_draw_centered_small(0x100, 0xBE, color, buffer, -1);
}

extern void prompt_bar_draw_jp();
