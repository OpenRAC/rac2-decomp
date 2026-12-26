#include "common.h"
#include "game/audio.h"
#include "game/ui.h"
#include "game/gameplay.h"

/* menu_init_pause_state_us2, the v2.00 copy of menu_init_pause_state: the same C, plus a flag at 0x1F4. The flag is
   cleared unless mode_get_global_value_a_us2() is 4 and menu_get_mode() is 8, it skips snd_PauseAllSoundsInGroup,
   music_Pause and snd_Pump while set, and it is cleared again at the end. */

extern char g_menu_system[];

extern int g_current_game_mode __attribute__((sda));
extern int g_challenge_score_words __attribute__((sda));
extern char g_pause_link_first[];
extern char g_pause_link_third[];
extern char g_pause_link_second[];
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern int mode_get_global_value_a_us2(void);
extern void ConfigureMenuChoiceList_us2(void);
extern void menu_update_unlock_entries_us2(void);

typedef struct {
    char pad[0x38];
    char *next;
    char *previous;
} Links;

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
        ((State *)g_menu_system)->f1F4 = 0;
    if (!((State *)g_menu_system)->f1F4) {
        snd_PauseAllSoundsInGroup(0x5D);
        music_Pause(0);
    }
    ((State *)g_menu_system)->byteDB = 0;
    if (!((State *)g_menu_system)->f1F4)
        snd_Pump();
    ((State *)g_menu_system)->f0 = 1;
    if (!g_current_game_mode) ConfigureMenuChoiceList_us2();
    ((State *)g_menu_system)->f144 = 0;
    ((State *)g_menu_system)->f148 = 0;
    ((State *)g_menu_system)->fE8 = (g_challenge_score_words & 0xFFFF0000) || ((State *)g_menu_system)->f108 ? 1 : 0;
    ((Links *)g_pause_link_first)->next = ((State *)g_menu_system)->fE8 ? g_pause_link_third : g_pause_link_second;
    ((Links *)g_pause_link_second)->previous = ((State *)g_menu_system)->fE8 ? g_pause_link_third : g_pause_link_first;
    ((State *)g_menu_system)->f8 = ((State *)g_menu_system)->f104 ? (int)((State *)g_menu_system)->f104 : mode;
    ((State *)g_menu_system)->f1C = 0;
    ((State *)g_menu_system)->f20 = 0;
    ((State *)g_menu_system)->f120 = 0;
    ((State *)g_menu_system)->f1C0 = 0;
    ((State *)g_menu_system)->f1C4 = 0;
    ((State *)g_menu_system)->f1C8 = 0;
    if (mode != 6) {
        map_set_current_and_refresh(g_current_map_index);
        menu_update_entry_states();
        g_pause_state_word = 0;
        menu_update_unlock_entries_us2();
    }
    ((State *)g_menu_system)->f1F4 = 0;
    ((State *)g_menu_system)->f150 = 0;
    ((State *)g_menu_system)->f14C = 1;
}
