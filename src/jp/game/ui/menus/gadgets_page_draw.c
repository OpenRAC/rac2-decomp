#include "common.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/weapons.h"

extern int ui_update_quick_select_screen_jp(int value);
extern int ui_update_item_screen_jp(int value);

/* Handles button input for a menu page: confirm picks the item (or fails if nothing is chosen), back closes the page. */
int quick_select_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        weapon_menu_sync_slots();
        result = menu_go_back();
    } else if (flags & 0x900) {
        weapon_menu_sync_slots();
        result = 1;
    } else {
        ui_update_quick_select_screen_jp(flags);
    }
    return result;
}

extern MenuGrid g_menu_highlight_state;
extern char *g_menu_highlight_base;
extern int g_menu_highlight_timer;
extern UiState *g_ui[] __attribute__((sda));

/* The same flag dispatch as quick_select_page_update_jp between two reads of menu_get_setting_value, then, when
   g_ui[0] is set, clears bit 2 of the word at g_menu_highlight_base + 0x10 if the two reads agree,
   g_sequence_active_flag is clear and the state at g_menu_highlight_state matches one of its two modes, and sets it
   otherwise. The unit is built with -frac2-gcse-unsplit-edges (config/cflags.txt): the high
   half of g_menu_highlight_state is computed once before the compare, as in retail. */
/* Handles button input for a menu page like the one above and also keeps the cursor highlight flag and cursor memory up to date. */
int items_page_update_jp(void) {
    int result = 0;
    int cursorBefore;
    int cursorAfter;
    int flags;

    cursorBefore = menu_get_setting_value();
    flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        result = menu_go_back();
    } else if (flags & 0x900) {
        result = 1;
    } else {
        ui_update_item_screen_jp(flags);
    }
after_first:
    if (g_ui[0] == 0)
        return result;
    cursorAfter = menu_get_setting_value();
    if (cursorBefore == cursorAfter && g_music_state.read_state == 0 &&
        ((g_menu_highlight_state.down == cursorBefore && g_menu_highlight_state.cols == 2) ||
         (g_menu_highlight_state.left == cursorBefore && g_menu_highlight_state.cols == 4)))
        *(int *)(g_menu_highlight_base + 0x10) &= ~4;
    else
        *(int *)(g_menu_highlight_base + 0x10) |= 4;
    if (cursorAfter != cursorBefore)
        g_menu_highlight_timer = -0x22C;
    g_menu_highlight_state.right = menu_get_setting_value();
    return result;
}
