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
extern char g_pause_link_third[];
extern MenuList g_pause_link_second;
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern int get_pal_return_value_a(void);
extern void ConfigureMenuChoiceList_pal(void);
extern void menu_update_unlock_entries_pal(void);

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

/* Sets up the pause menu state when the menu opens: pauses sound and music, links the pages and clears the selection fields (PAL). */
void menu_init_pause_state_pal(int mode)
{
    if (get_pal_return_value_a() != 4 || menu_get_mode() != 8)
        ((State *)&g_menu_system)->f1F4 = 0;
    if (!((State *)&g_menu_system)->f1F4) {
        snd_PauseAllSoundsInGroup(0x5D);
        music_Pause(0);
    }
    g_menu_system.map_is_read = 0;
    if (!((State *)&g_menu_system)->f1F4)
        snd_Pump();
    g_menu_system.state = 1;
    if (!g_current_game_mode) ConfigureMenuChoiceList_pal();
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
        menu_update_unlock_entries_pal();
    }
    ((State *)&g_menu_system)->f1F4 = 0;
    g_menu_system.loaded_class = 0;
    g_menu_system.card_icon_hidden = 1;
}
