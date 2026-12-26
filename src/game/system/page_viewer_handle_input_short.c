/* func_002D2018 in its own unit, a sibling of func_002D01D0: the cursor goes through $gp, so the
   file is compiled at -G32 (config/cflags.txt). The text table's address is built by one lui/addiu
   pair in one register, the assembler's la macro, so it is declared MACRO_ADDR. */
#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

typedef struct { char reserved00[0x34]; int text; int f38; int timer; } MenuPanel;
typedef struct { short text; short pad; } MenuText;

extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int g_page_viewer_short_cursor __attribute__((sda));
extern MenuPanel g_page_viewer_panel[];
extern int g_page_viewer_short_index[];
extern MenuText g_page_viewer_menu_text_table[] MACRO_ADDR;

/* Handles left and right on the six-page viewer and updates the page text and its scroll timer. */
int paintings_page_update(void)
{
    int result = 0;
    int flags = (int)g_pad_state.pressed_unmasked;
    int old_cursor = g_page_viewer_short_cursor;

    if (flags & PAD_TRIANGLE) {
        g_page_viewer_short_cursor = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_page_viewer_short_cursor = 0;
        result = 1;
    } else if (flags & 0x8000) {
        if (old_cursor > 0)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (--g_page_viewer_short_cursor < 0)
            g_page_viewer_short_cursor = 0;
    } else if (flags & 0x2000) {
        if (old_cursor < 5)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (++g_page_viewer_short_cursor > 5)
            g_page_viewer_short_cursor = 5;
    }
    if (old_cursor != g_page_viewer_short_cursor)
        g_page_viewer_panel[0].timer = -300;
    g_page_viewer_short_index[0] = g_page_viewer_short_cursor;
    g_page_viewer_panel[0].text = g_page_viewer_menu_text_table[g_page_viewer_short_cursor].text;
    return result;
}
