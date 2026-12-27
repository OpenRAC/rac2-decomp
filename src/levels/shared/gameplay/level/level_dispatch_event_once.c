#include "common.h"
#include "enums/progress_flag.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "enums/level.h"

extern u8 g_game_flag_table[];
extern int g_current_map_index __attribute__((section(".sdata")));
extern int g_arena_active_l00 __attribute__((section(".sdata")));
extern int g_grid_clear_rect_a[] __attribute__((section(".sdata")));
extern int g_grid_clear_rect_b[] __attribute__((section(".sdata")));
extern int g_grid_clear_rect_min_x[16] __attribute__((sda));
extern int g_grid_clear_rect_min_y[] __attribute__((section(".sdata")));
extern int g_grid_clear_rect_max_x[] __attribute__((section(".sdata")));
extern int g_grid_clear_rect_max_y[] __attribute__((section(".sdata")));
typedef struct { int x[4]; } IndexMap;
extern IndexMap g_index_map;

/* Dispatch a level-specific event once for its corresponding state bit. */
int level_dispatch_event_once(void)
{
    IndexMap map = g_index_map;
    if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_arena_active_l00 && ((g_game_flag_table[PROGRESS_EVENT_BITS] ^ 1) & 1)) {
        level_clear_grid_bits_in_rect(g_grid_clear_rect_a[0], g_grid_clear_rect_a[1],
                            g_grid_clear_rect_a[2], g_grid_clear_rect_a[3]);
        g_game_flag_table[PROGRESS_EVENT_BITS] |= 1;
    } else if (g_current_map_index == LEVEL_JOBA && g_arena_active_l00 && !(g_game_flag_table[PROGRESS_EVENT_BITS] & 2)) {
        level_clear_grid_bits_in_rect(g_grid_clear_rect_b[0], g_grid_clear_rect_b[1],
                            g_grid_clear_rect_b[2], g_grid_clear_rect_b[3]);
        g_game_flag_table[PROGRESS_EVENT_BITS] |= 2;
    } else if (g_current_map_index == LEVEL_SIBERIUS && moby_get_current_variant_index() >= 0) {
        int i = moby_get_current_variant_index();
        int bit = map.x[i];
        if ((unsigned)bit >= 8 || (((g_game_flag_table[PROGRESS_EVENT_BITS] >> bit) ^ 1) & 1)) {
            if ((unsigned)bit < 8) g_game_flag_table[PROGRESS_EVENT_BITS] |= 1 << bit;
            level_clear_grid_bits_in_rect(g_grid_clear_rect_min_x[i * 4], g_grid_clear_rect_min_y[i * 4],
                                g_grid_clear_rect_max_x[i * 4], g_grid_clear_rect_max_y[i * 4]);
        }
    }
    return 0;
}
