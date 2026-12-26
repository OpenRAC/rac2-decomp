#include "names.h"
/* func_002D1D20 in its own unit, a sibling of func_002D2018: the cursor goes through $gp, so the
   file is compiled at -G32 (config/cflags.txt). The text table's address is built by one lui/addiu
   pair in one register, the assembler's la macro, so it is declared MACRO_ADDR. */
#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"


extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int g_page_viewer_long_cursor __attribute__((sda));
extern int g_page_viewer_long_index[];
extern int g_page_viewer_long_item[];
extern short g_page_viewer_icon_table[] MACRO_ADDR;

/* Handles left and right on the 18-page viewer and shows the page for the current index. */
int clanks_day_page_update(void)
{
    int result = 0;
    int flags = (int)g_pad_state.pressed_unmasked;

    if (flags & PAD_TRIANGLE) {
        g_page_viewer_long_cursor = 0;
        return menu_go_back();
    }
    if (flags & 0x900) {
        g_page_viewer_long_cursor = 0;
        result = 1;
    } else if (flags & 0x8000) {
        if (g_page_viewer_long_cursor > 0)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (--g_page_viewer_long_cursor < 0)
            g_page_viewer_long_cursor = 0;
    } else if (flags & 0x2000) {
        if (g_page_viewer_long_cursor < 17)
            snd_play_from_global_bank(3, 0, 0);
        else
            snd_play_from_global_bank(5, 0, 0);
        if (++g_page_viewer_long_cursor > 17)
            g_page_viewer_long_cursor = 17;
    }
    g_page_viewer_long_index[0] = g_page_viewer_long_cursor;
    g_page_viewer_long_item[0] = g_page_viewer_icon_table[g_page_viewer_long_cursor];
    return result;
}
