#include "common.h"

extern int g_resident_data_base;
extern int g_extras_second_entry_earned __attribute__((sda));
extern int g_menu_unlock_flags[];
extern int g_extras_entries_unlocked[4] __attribute__((sda));
extern int g_extras_third_entry_earned __attribute__((sda));
extern volatile unsigned char g_extras_unlocked_flag;

/* Unlocks the entries of the five-entry Extras page that the player has earned. */
int menu_unlock_extras_page_entries(void)
{
    if (g_resident_data_base != 0) {
        g_menu_unlock_flags[0] = 1;
        if (g_extras_second_entry_earned != 0)
            g_extras_entries_unlocked[1] = 1;
        if (g_extras_third_entry_earned != 0)
            g_extras_entries_unlocked[2] = 1;
        if (g_extras_unlocked_flag != 0) {
            g_extras_entries_unlocked[0] = 1;
            g_extras_entries_unlocked[3] = 1;
        }
    }
    return 0;
}
