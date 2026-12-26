#include "common.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/gameplay.h"

/* Owner-reviewed Qwen backlog: observed operations, not recovered original object boundaries. */

/* menu_get_saved_state: owner ABI/declaration review retained. */
/* extern declaration for global variable referenced in menu_get_saved_state */
extern unsigned int g_menu_saved_state;

/* menu_get_second_value: owner ABI/declaration review retained. */
extern unsigned int g_menu_second_value;

/* menu_set_setting: owner ABI/declaration review retained. */
extern int g_menu_setting;

/* Returns the saved menu state value. */
unsigned int menu_get_saved_state(void)
{
    return g_menu_saved_state;
}

/* Returns the second saved menu value. */
unsigned int menu_get_second_value(void)
{
    return g_menu_second_value;
}


/* Ends the menu: undoes the pause sounds when needed and clears the saved menu state. */
void menu_end(void)
{
    if (game_mode_is_requested(GAME_MODE_MENU) == 0) {
        snd_ContinueAllSoundsInGroup(0x5D);
        music_Unpause();
        snd_Pump();
    }
    pad_clear_port_state();
    g_menu_saved_state = 0;
}

/* Stores a number into a global menu setting. */
void menu_set_setting(int value)
{
  g_menu_setting = value;
}
