#include "common.h"
#include "structs/music.h"
#include "enums/game_mode.h"
#include "game/save.h"
#include "game/gameplay.h"

#include "structs/menu.h"
#include "structs/weapon_row.h"
extern MenuSystem g_menu_system;
extern int g_selected_map_index;
extern s16 snd_pump_music_and_disc_read_pal(int);

/* Counts down the pause fade timer and, when it ends, asks for the load or save slot that matches the mode, preloading the chosen weapon class (PAL). */
void menu_handle_pause_fade_timer_pal(void)
{
    int frames_left = g_menu_system.timer;

    if (frames_left != 0)
        g_menu_system.timer = frames_left - 1;
    if (g_menu_system.timer != 0)
        return;
    if (g_music_state.read_state != 0)
        return;
    if (g_menu_system.close_request == MENU_CLOSE_TRAVEL) {
        game_mode_end(0, g_selected_map_index);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE) {
        game_mode_begin(GAME_MODE_MOVIE, GAME_MODE_COMES_BACK, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE_IN_LANGUAGE) {
        game_mode_begin(GAME_MODE_MOVIE, GAME_MODE_COMES_BACK, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE_LANGUAGE_0) {
        game_mode_begin(GAME_MODE_MOVIE, GAME_MODE_COMES_BACK, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_SCENE) {
        game_mode_begin(GAME_MODE_CUTSCENE, GAME_MODE_COMES_BACK, g_menu_system.action_value, 0, 0);
    } else {
        game_mode_end(0, 0);
    }
    if (g_menu_system.equipped[0] != 0 &&
        g_menu_system.equipped_before[0] != g_menu_system.equipped[0]) {
        int item;
        int *rec;
        snd_pump_music_and_disc_read_pal(1);
        item = g_menu_system.equipped[0];
        rec = &g_weapon_table[g_item_slot_to_record[item]].is_weapon;
        LoadClassIntoFreeCacheSlot(rec[5]);
        snd_pump_music_and_disc_read_pal(1);
    }
    snd_pump_music_and_disc_read_pal(1);
}
