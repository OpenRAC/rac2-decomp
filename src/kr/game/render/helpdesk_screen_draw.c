#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/moby.h"

typedef struct { int ids[2]; } SolTextPair2;
extern SolTextPair2 g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern unsigned char g_subtitles_option __attribute__((sda));
extern unsigned char g_toggle_option_a __attribute__((sda));
extern void prompt_bar_draw_kr(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the two toggle option menu: two lines, the selected one highlighted. */
void helpdesk_screen_draw_kr(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair2 pair;
    char *first;
    char *label;
    char *second;
    char *format;
    int color;

    prompt_bar_draw_kr(&object->prompts);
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

extern unsigned char g_quick_select_pauses __attribute__((sda));
extern unsigned char g_vibration_option __attribute__((sda));

/* The Korean copy of controls_screen_draw. */
void controls_screen_draw_kr(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair2 pair;
    char *first;
    char *label;
    char *second;
    char *format;
    int color;

    prompt_bar_draw_kr(&object->prompts);
    gfx_disable_screen_flag();
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_VIBRATION);
    second = GetLocalizedString(pair.ids[g_vibration_option != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0x96, color, buffer, -1);

    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label = GetLocalizedString(TEXT_QUICK_SELECT_PAUSE);
    second = GetLocalizedString(pair.ids[g_quick_select_pauses != 0]);
    sprintf(buffer, format, label, second);
    text_draw_centered_small(0x100, 0xBE, color, buffer, -1);
    gfx_enable_screen_flag();
}

extern void prompt_bar_draw_kr();
extern int map_page_frame_draw();
extern void label_draw_kr();
extern void planet_screen_draw_counters_kr();

/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
void info_panel_draw_kr(char *object)
{
    prompt_bar_draw_kr(object + 8);
    map_page_frame_draw(0);
    label_draw_kr(object + 792);
    label_draw_kr(object + 880);
    label_draw_kr(object + 968);
    icon_draw(object + 732);
    sprite_draw(object + 1056);
    label_draw_kr(object + 1576);
    label_draw_kr(object + 1488);
    planet_screen_draw_counters_kr(object);
}
