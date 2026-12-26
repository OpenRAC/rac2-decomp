#include "common.h"
#include "structs/ui_pal.h"

/* movies_page_enter_pal, the PAL copy of movies_page_enter: the same C, without the
   second flag test; the last store goes to element 2 instead of 3. */

extern UiState *g_ui;
extern int g_extras_second_entry_earned __attribute__((sda));
extern int g_menu_unlock_flags[];
extern int g_extras_entries_unlocked[4] __attribute__((sda));
extern unsigned char g_extras_unlocked_flag;

int movies_page_enter_pal(void)
{
    if (g_ui != 0) {
        g_menu_unlock_flags[0] = 1;
        if (g_extras_second_entry_earned != 0)
            g_extras_entries_unlocked[1] = 1;
        if (g_extras_unlocked_flag != 0) {
            g_extras_entries_unlocked[0] = 1;
            g_extras_entries_unlocked[2] = 1;
        }
    }
    return 0;
}
