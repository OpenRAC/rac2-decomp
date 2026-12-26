#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls func_0027C540(0)
 *   - Calls func_0029C138()
 *   - Calls func_0027C660()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

extern void DoGifPaging(void);

unsigned long long gadgets_page_draw(void);

extern void resident_gadget_screen_draw(void);

void SetupGifPaging(long);

void DoGifPaging(void);

/*
 * Function: func_002D2EE0
 *
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls func_0027C540(0) (with zero argument)
 * - Calls func_0029C7A0()
 * - Calls func_0027C660()
 * - Restores return address
 * - Returns 0
 *
 * Notes:
 * - The function follows standard MIPS ABI prologue/epilogue.
 * - Delay slots are filled with NOP or argument setup as seen in disassembly.
 * - No local variables used.
 * - All external function addresses come from the assigned externals list.
 */

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws one menu page: sets up the draw state, draws the page contents, and finishes. */
unsigned long long gadgets_page_draw(void)
{
  SetupGifPaging(0);
  resident_gadget_screen_draw();
  DoGifPaging();
  return 0;
}

/* Does nothing and returns 0. */
int gadgets_page_enter(void) {
    return 0;
}

/* Does nothing and returns 0. */
int gadgets_page_leave(void) {
    return 0;
}

extern MenuSystem g_menu_system;
extern int g_menu_input_flags;

extern void weapon_menu_sync_slots(void);
extern int resident_quick_select_screen_update(int);

/* Handles button input for a menu page: confirm picks the item (or fails if nothing is chosen), back closes the page. */
int quick_select_page_update(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
        weapon_menu_sync_slots();
        result = menu_go_back();
    } else if (flags & 0x900) {
        weapon_menu_sync_slots();
        result = 1;
    } else {
        resident_quick_select_screen_update(flags);
    }
    return result;
}

extern void resident_quick_select_screen_draw_alt(void);

/* Draws one menu page in a second style: sets up the draw state, draws the page contents, and finishes. */
int quick_select_page_draw(void) {
    SetupGifPaging(0);
    resident_quick_select_screen_draw_alt();
    DoGifPaging();
    return 0;
}

typedef struct {
    char pad0[0x44];
    int mode;
    char pad48[8];
    int f50;
    int f54;
    int last_cursor;
} MenuHighlightState;

extern MenuHighlightState g_menu_highlight_state;
extern char *g_menu_highlight_base;
extern int g_menu_highlight_timer;
extern short g_sequence_active_flag;
extern UiState *g_ui[] __attribute__((sda));
extern int menu_get_setting_value(void);
extern int resident_item_screen_update(int);

/* The same flag dispatch as func_002CD660 between two reads of func_00336EF0, then, when
   D_001A8CFC[0] is set, clears bit 2 of the word at D_0025E284 + 0x10 if the two reads agree,
   D_001A63AC is clear and the state at D_0025E2B8 matches one of its two modes, and sets it
   otherwise. The unit is built with -frac2-gcse-unsplit-edges (config/cflags.txt): the high
   half of D_0025E2B8 is computed once before the compare, as in retail. */
/* Handles button input for a menu page like the one above and also keeps the cursor highlight flag and cursor memory up to date. */
int items_page_update(void) {
    int result = 0;
    int cursorBefore;
    int cursorAfter;
    int flags;
    int value;

    cursorBefore = menu_get_setting_value();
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
    cursorAfter = menu_get_setting_value();
    if (cursorBefore == cursorAfter && g_sequence_active_flag == 0 &&
        ((g_menu_highlight_state.f50 == cursorBefore && g_menu_highlight_state.mode == 2) ||
         (g_menu_highlight_state.f54 == cursorBefore && g_menu_highlight_state.mode == 4)))
        *(int *)(g_menu_highlight_base + 0x10) &= ~4;
    else
        *(int *)(g_menu_highlight_base + 0x10) |= 4;
    if (cursorAfter != cursorBefore)
        g_menu_highlight_timer = -0x22C;
    g_menu_highlight_state.last_cursor = menu_get_setting_value();
    return result;
}

extern UiState *g_ui[] __attribute__((sda));
extern int item_screen_get_selected_text(void *);

/* Points the object at the menu panel data, if a panel exists. */
int items_page_text_update(char *object) {
    if (g_ui[0] != 0)
        *(void **)(object + 0x34) = item_screen_get_selected_text(&g_ui[0]->item_screen);
    return 0;
}
