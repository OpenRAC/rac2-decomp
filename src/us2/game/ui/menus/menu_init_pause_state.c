#include "common.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/menu.h"

/* menu_init_pause_state_us2, the v2.00 copy of menu_init_pause_state: the same C, plus a flag at 0x1F4. The flag is
   cleared unless mode_get_global_value_a_us2() is 4 and menu_get_mode() is 8, it skips snd_PauseAllSoundsInGroup,
   music_Pause and snd_Pump while set, and it is cleared again at the end. */

extern MenuSystem g_menu_system;

extern int g_current_game_mode __attribute__((sda));
extern int g_challenge_score_words __attribute__((sda));
extern MenuList g_pause_link_first;
extern MenuList g_pause_link_third;
extern MenuList g_pause_link_second;
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern int mode_get_global_value_a_us2(void);
extern void ConfigureMenuChoiceList_us2(void);
extern void menu_update_unlock_entries_us2(void);

/* Sets up the pause menu state when the menu opens, including its screen links and starting values (USA v2.00). */
void menu_init_pause_state_us2(int mode)
{
    if (mode_get_global_value_a_us2() != 4 || menu_get_mode() != 8)
        g_menu_system.unk_1F4[0] = 0;
    if (!g_menu_system.unk_1F4[0]) {
        snd_PauseAllSoundsInGroup(0x5D);
        music_Pause(0);
    }
    g_menu_system.map_is_read = 0;
    if (!g_menu_system.unk_1F4[0])
        snd_Pump();
    g_menu_system.state = MENU_SETS_UP;
    if (!g_current_game_mode) ConfigureMenuChoiceList_us2();
    g_menu_system.head_is_locked = 0;
    g_menu_system.clank_is_away = 0;
    g_menu_system.has_goodies =
        ((g_challenge_score_words & 0xFFFF0000) || g_menu_system.goodies_always) ? 1 : 0;
    g_pause_link_first.up = g_menu_system.has_goodies ? &g_pause_link_third.screen : &g_pause_link_second.screen;
    g_pause_link_second.down = g_menu_system.has_goodies ? &g_pause_link_third.screen : &g_pause_link_first.screen;
    g_menu_system.opened_as = g_menu_system.return_kind ? g_menu_system.return_kind : mode;
    g_menu_system.close_request = MENU_STAYS_OPEN;
    g_menu_system.background = 0;
    g_menu_system.update_count = 0;
    g_menu_system.fade = 0;
    g_menu_system.fade_step = 0;
    g_menu_system.fade_target = 0;
    if (mode != 6) {
        map_set_current_and_refresh(g_current_map_index);
        menu_update_entry_states();
        g_pause_state_word = 0;
        menu_update_unlock_entries_us2();
    }
    g_menu_system.unk_1F4[0] = 0;
    g_menu_system.loaded_class = 0;
    g_menu_system.card_icon_hidden = 1;
}
