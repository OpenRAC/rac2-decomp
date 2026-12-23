#include "include_asm.h"
#include "names.h"

extern unsigned int g_save_menu_flags;
extern int g_save_menu_screen_alias_1;
extern unsigned int g_save_menu_flags_word;
extern int g_save_menu_screen_alias_2;
extern unsigned int g_save_menu_flags_alias_2;
extern int g_save_menu_screen_alias_3;
extern unsigned int g_save_menu_flags_alias_3;
extern int g_save_menu_screen_alias_4;

/* Write state value 3 when bit 0x40 is clear in the absolute flag word; preserve the existing value otherwise. */
void level_l00_set_state_three_if_clear(void)
{
    if ((g_save_menu_flags & 0x40u) == 0)
        g_save_menu_screen_alias_1 = 3;
}

/* Write state value 3 when bit 0x40 is clear in the absolute flag word; preserve the existing value otherwise. */
void level_l00_set_state_three_if_clear_2(void)
{
    if ((g_save_menu_flags_word & 0x40u) == 0)
        g_save_menu_screen_alias_2 = 3;
}

/* Write state value 3 when bit 0x40 is clear in the absolute flag word; preserve the existing value otherwise. */
void level_l00_set_state_three_if_clear_3(void)
{
    if ((g_save_menu_flags_alias_2 & 0x40u) == 0)
        g_save_menu_screen_alias_3 = 3;
}

/* Write state value 3 when bit 0x40 is clear in the absolute flag word; preserve the existing value otherwise. */
void level_l00_set_state_three_if_clear_4(void)
{
    if ((g_save_menu_flags_alias_3 & 0x40u) == 0)
        g_save_menu_screen_alias_4 = 3;
}
