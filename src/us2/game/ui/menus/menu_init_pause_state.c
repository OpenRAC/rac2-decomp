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
extern char g_pause_link_third[];
extern MenuList g_pause_link_second;
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern int mode_get_global_value_a_us2(void);
extern void ConfigureMenuChoiceList_us2(void);
extern void menu_update_unlock_entries_us2(void);

typedef struct {
    int f0, pad4, f8;
    char padC[0x10];
    int f1C, f20;
    char pad24[0xB7];
    char byteDB;
    char padDC[0xC];
    int fE8;
    char padEC[0x18];
    unsigned int f104;
    int f108;
    char pad10C[0x14];
    int f120;
    char pad124[0x20];
    int f144, f148, f14C, f150;
    char pad154[0x6C];
    int f1C0, f1C4, f1C8;
    char pad1CC[0x28];
    int f1F4;
} State;

/* Sets up the pause menu state when the menu opens, including its screen links and starting values (USA v2.00). */
void menu_init_pause_state_us2(int mode)
{
    if (mode_get_global_value_a_us2() != 4 || menu_get_mode() != 8)
        ((State *)&g_menu_system)->f1F4 = 0;
    if (!((State *)&g_menu_system)->f1F4) {
        snd_PauseAllSoundsInGroup(0x5D);
        music_Pause(0);
    }
    g_menu_system.map_is_read = 0;
    if (!((State *)&g_menu_system)->f1F4)
        snd_Pump();
    g_menu_system.state = 1;
    if (!g_current_game_mode) ConfigureMenuChoiceList_us2();
    g_menu_system.head_is_locked = 0;
    g_menu_system.clank_is_away = 0;
    g_menu_system.has_goodies = (g_challenge_score_words & 0xFFFF0000) || g_menu_system.goodies_always ? 1 : 0;
    g_pause_link_first.up = g_menu_system.has_goodies ? g_pause_link_third : (char *)&g_pause_link_second;
    g_pause_link_second.down = g_menu_system.has_goodies ? g_pause_link_third : (char *)&g_pause_link_first;
    g_menu_system.opened_as = g_menu_system.return_kind ? (int)g_menu_system.return_kind : mode;
    g_menu_system.close_request = 0;
    g_menu_system.background = 0;
    g_menu_system.update_count = 0;
    ((State *)&g_menu_system)->f1C0 = 0;
    ((State *)&g_menu_system)->f1C4 = 0;
    ((State *)&g_menu_system)->f1C8 = 0;
    if (mode != 6) {
        map_set_current_and_refresh(g_current_map_index);
        menu_update_entry_states();
        g_pause_state_word = 0;
        menu_update_unlock_entries_us2();
    }
    ((State *)&g_menu_system)->f1F4 = 0;
    g_menu_system.loaded_class = 0;
    g_menu_system.card_icon_hidden = 1;
}
