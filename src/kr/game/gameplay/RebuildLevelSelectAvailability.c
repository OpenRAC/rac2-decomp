#include "common.h"
#include "enums/level.h"
#include "enums/text_id_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "globals/pause_cinema_controller.h"

extern PauseCinemaController g_pause_cinema_controller;
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern unsigned char g_mission_active_flag[] __attribute__((sda));
extern int g_menu_text_id_table[];
extern void menu_ring_list_step_backward(s32 *);
extern void menu_ring_list_step_forward(s32 *);

/* Refreshes which planets can be picked in the level select list and handles the buttons: open, close, or choose a planet. */
int RebuildLevelSelectAvailability_kr(int flags)
{
    int result = -1;
    int i;

    for (i = 0; i <= g_pause_cinema_controller.count; i++) {
        if (menu_is_index_allowed(i))
            g_pause_cinema_controller.state[i] = g_map_visited_flags[i] != 0;
    }
    g_pause_cinema_controller.state[0] = 0;
    if (flags & 0x1000) {
        menu_ring_list_step_backward((s32 *)&g_pause_cinema_controller);
    } else if (flags & 0x4000) {
        menu_ring_list_step_forward((s32 *)&g_pause_cinema_controller);
    } else if (flags & 0x60) {
        result = g_pause_cinema_controller.selection;
        if (g_menu_text_id_table[result * 2] == TEXT_MAKTAR_NEBULA && g_mission_active_flag[0] == 0)
            level_leave_for(LEVEL_WUPASH_NEBULA, 1);
        else
            level_leave_for(result, 1);
    }
    return result;
}
