#include "common.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "structs/menu.h"

/* menu_init_pause_state_pal, the PAL copy of menu_init_pause_state: the same C, with the flag at 0x1F4 added. */

extern MenuSystem g_menu_system;

extern int g_current_game_mode __attribute__((sda));
extern int g_challenge_score_words __attribute__((sda));
extern MenuList g_pause_link_first;
extern MenuList g_pause_link_third;
extern MenuList g_pause_link_second;
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern int get_pal_return_value_a(void);
extern void ConfigureMenuChoiceList_pal(void);
extern void menu_update_unlock_entries_pal(void);

/* Sets up the pause menu state when the menu opens: pauses sound and music, links the pages and clears the selection fields (PAL). */
void menu_init_pause_state_pal(int mode)
{
    if (get_pal_return_value_a() != 4 || menu_get_mode() != 8)
        g_menu_system.unk_1F4[0] = 0;
    if (!g_menu_system.unk_1F4[0]) {
        snd_PauseAllSoundsInGroup(0x5D);
        music_Pause(0);
    }
    g_menu_system.map_is_read = 0;
    if (!g_menu_system.unk_1F4[0])
        snd_Pump();
    g_menu_system.state = MENU_SETS_UP;
    if (!g_current_game_mode) ConfigureMenuChoiceList_pal();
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
        menu_update_unlock_entries_pal();
    }
    g_menu_system.unk_1F4[0] = 0;
    g_menu_system.loaded_class = 0;
    g_menu_system.card_icon_hidden = 1;
}
