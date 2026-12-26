#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"

extern MenuSystem g_menu_system;
extern int g_menu_input_flags;
typedef struct {
    char pad0[0x44];
    int f44;
    char pad48[8];
    int f50;
    int f54;
    int f58;
} State_0025E2B8_002CD720;
extern State_0025E2B8_002CD720 g_menu_highlight_state;
extern char *g_menu_highlight_base;
extern int g_menu_highlight_timer;
extern short g_sequence_active_flag;
extern UiState *g_ui[] __attribute__((sda));
extern int menu_get_setting_value(void);
extern int resident_item_screen_update(int);
extern UiState *g_ui[] __attribute__((sda));

/* The same flag dispatch as func_002CD660 between two reads of func_00336EF0, then, when
   D_001A8CFC[0] is set, clears bit 2 of the word at D_0025E284 + 0x10 if the two reads agree,
   D_001A63AC is clear and the state at D_0025E2B8 matches one of its two modes, and sets it
   otherwise. The unit is built with -frac2-gcse-unsplit-edges (config/cflags.txt): the high
   half of D_0025E2B8 is computed once before the compare, as in retail. */
int items_page_update_pal(void) {
    int result = 0;
    int result1;
    int result2;
    int flags;
    int value;

    result1 = menu_get_setting_value();
    flags = g_menu_input_flags;
    if (flags & 0x10) {
        result = menu_go_back();
    } else if (flags & 0x900) {
        result = 1;
    } else {
        resident_item_screen_update(flags);
    }
after_first:
    if (g_ui[0] == 0)
        return result;
    result2 = menu_get_setting_value();
    if (result1 == result2 && g_sequence_active_flag == 0 &&
        ((g_menu_highlight_state.f50 == result1 && g_menu_highlight_state.f44 == 2) ||
         (g_menu_highlight_state.f54 == result1 && g_menu_highlight_state.f44 == 4)))
        *(int *)(g_menu_highlight_base + 0x10) &= ~4;
    else
        *(int *)(g_menu_highlight_base + 0x10) |= 4;
    if (result2 != result1)
        g_menu_highlight_timer = -0x22C;
    g_menu_highlight_state.f58 = menu_get_setting_value();
    return result;
}

extern int item_screen_get_selected_text(void *);

/* Hands the object the selected text id of the resident grid menu (PAL). */
int items_page_text_update_pal(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = item_screen_get_selected_text(&g_ui[0]->item_screen);
    return 0;
}
