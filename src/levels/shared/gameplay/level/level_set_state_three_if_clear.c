#include "common.h"
#include "enums/save_screen.h"

extern unsigned int g_save_menu_flags;
extern int g_save_menu_screen_alias_1;
extern unsigned int g_save_menu_flags_word;
extern int g_save_menu_screen_alias_2;
extern unsigned int g_save_menu_flags_alias_2;
extern int g_save_menu_screen_alias_3;
extern unsigned int g_save_menu_flags_alias_3;
extern int g_save_menu_screen_alias_4;

/* Shows the page about a missing memory card, unless an error is on the screen. */
void save_menu_show_no_card_l00(void)
{
    if ((g_save_menu_flags & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen_alias_1 = SAVE_SCREEN_NO_CARD;
}

/* Shows the page about a missing memory card, unless an error is on the screen. */
void save_menu_show_no_card_2_l00(void)
{
    if ((g_save_menu_flags_word & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen_alias_2 = SAVE_SCREEN_NO_CARD;
}

/* Shows the page about a missing memory card, unless an error is on the screen. */
void save_menu_show_no_card_3_l00(void)
{
    if ((g_save_menu_flags_alias_2 & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen_alias_3 = SAVE_SCREEN_NO_CARD;
}

/* Shows the page about a missing memory card, unless an error is on the screen. */
void save_menu_show_no_card_4_l00(void)
{
    if ((g_save_menu_flags_alias_3 & SAVE_FLAG_ERROR_SHOWN) == 0)
        g_save_menu_screen_alias_4 = SAVE_SCREEN_NO_CARD;
}
