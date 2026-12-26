#include "include_asm.h"


#include "common.h"
#include "structs/menu.h"
#include "structs/weapon_row.h"
extern MenuSystem g_menu_system;
extern short g_sequence_active_flag;
extern int g_selected_map_index;
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern int request_end_slot(int, int);
extern int request_begin_slot(int, int, int, int, void *);
extern s16 snd_pump_music_and_disc_read_pal(int);
extern void LoadClassIntoFreeCacheSlot(int);

/* Counts down the pause fade timer and, when it ends, asks for the load or save slot that matches the mode, preloading the chosen weapon class (PAL). */
void menu_handle_pause_fade_timer_pal(void)
{
    int fade_timer = g_menu_system.timer;

    if (fade_timer != 0)
        g_menu_system.timer = fade_timer - 1;
    if (g_menu_system.timer != 0)
        return;
    if (g_sequence_active_flag != 0)
        return;
    if (g_menu_system.close_request == MENU_CLOSE_TRAVEL) {
        request_end_slot(0, g_selected_map_index);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE) {
        request_begin_slot(1, 1, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE_IN_LANGUAGE) {
        request_begin_slot(1, 1, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_MOVIE_LANGUAGE_0) {
        request_begin_slot(1, 1, 0, g_menu_system.action_value, 0);
    } else if (g_menu_system.close_request == MENU_CLOSE_SCENE) {
        request_begin_slot(2, 1, g_menu_system.action_value, 0, 0);
    } else {
        request_end_slot(0, 0);
    }
    if (g_menu_system.equipped[0] != 0 &&
        g_menu_system.equipped_before[0] != g_menu_system.equipped[0]) {
        int id;
        int *rec;
        snd_pump_music_and_disc_read_pal(1);
        id = g_menu_system.equipped[0];
        rec = &g_weapon_table[g_item_slot_to_record[id]].is_weapon;
        LoadClassIntoFreeCacheSlot(rec[5]);
        snd_pump_music_and_disc_read_pal(1);
    }
    snd_pump_music_and_disc_read_pal(1);
}


