#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/moby.h"

typedef struct { int ids[2]; } SolTextPair2;
extern SolTextPair2 g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);

extern unsigned char g_quick_select_pauses __attribute__((sda));
extern unsigned char g_vibration_option __attribute__((sda));

/* The Japanese copy of controls_screen_draw. */
void controls_screen_draw_jp(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair2 pair;
    char *first;
    char *label;
    char *second;
    char *format;
    int color;

    prompt_bar_draw_jp(&object->prompts);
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

extern void prompt_bar_draw_jp();
