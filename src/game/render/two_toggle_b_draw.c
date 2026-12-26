#include "common.h"
#include "structs/ui.h"

/* Draws the two-line option row: each line is the shared "%s: %s" format over a label and the
 * variant text picked by one of two resident flags; the line matching the current selection
 * takes the bright color. */
typedef struct { int ids[2]; } SolTextPair2;
extern SolTextPair2 g_toggle_menu_text_pair;
extern char g_str_toggle_menu_format[];
extern unsigned char g_weapon_wheel_enabled __attribute__((sda));
extern unsigned char g_option_toggle_b __attribute__((sda));
extern void prompt_bar_draw(void *);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);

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
    pair = g_toggle_menu_text_pair;
    format = g_str_toggle_menu_format;
    first = GetLocalizedString(0x2D9A);
    second = GetLocalizedString(pair.ids[g_option_toggle_b != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0x96, color, buffer, -1);

    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    label = GetLocalizedString(0x31E3);
    second = GetLocalizedString(pair.ids[g_weapon_wheel_enabled != 0]);
    sprintf(buffer, format, label, second);
    text_draw_centered_small(0x100, 0xBE, color, buffer, -1);
}
