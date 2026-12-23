#include "common.h"

/* func_PAL_002D17F0, the PAL copy of func_002D08C8: the same C, without the
   second flag test; the last store goes to element 2 instead of 3. */

extern int g_resident_data_base;
extern int g_extras_second_entry_earned __attribute__((sda));
extern int g_menu_unlock_flags[];
extern int g_extras_entries_unlocked[4] __attribute__((sda));
extern unsigned char g_extras_unlocked_flag;

int menu_unlock_extras_page_entries_pal(void)
{
    if (g_resident_data_base != 0) {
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
