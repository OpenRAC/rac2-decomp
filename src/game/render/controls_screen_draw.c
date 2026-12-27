#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/ui.h"

/* Draws the two-line option row: each line is the shared "%s: %s" format over a label and the
 * variant text picked by one of two resident flags; the line matching the current selection
 * takes the bright color. */
typedef struct { int ids[2]; } SolTextPair2;
extern SolTextPair2 g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern unsigned char g_quick_select_pauses __attribute__((sda));
extern unsigned char g_vibration_option __attribute__((sda));
extern int sprintf(char *, const char *, ...);

/* Draws the prompt bar and two on/off option lines, the upper for one toggle and the lower for
   the weapon wheel, with the selected line brighter. */
void controls_screen_draw(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair2 pair;
    char *first;
    char *label;
    char *second;
    char *format;
    int color;

    prompt_bar_draw(&object->prompts);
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
}
