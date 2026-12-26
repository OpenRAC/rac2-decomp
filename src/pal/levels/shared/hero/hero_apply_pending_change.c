#include "common.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/math.h"
#include "structs/usage_stat.h"
extern UsageStat g_progress_statistics[];
extern int g_current_item_slot __attribute__((section(".sdata")));
extern int g_menu_choice_table __attribute__((section(".sdata")));
extern unsigned int g_frame_counter __attribute__((section(".sdata")));
extern int g_current_map_index __attribute__((section(".sdata")));

void hero_apply_pending_change_pal(void)
{
    int v;
    int alt;

    if (g_hero.item_change_pending == 0)
        return;
    alt = g_menu_choice_table;
    v = g_current_item_slot;
    if (g_hero.items[0].item_id == ITEM_WRENCH)
        v = alt;
    g_hero.item_change_pending = 0;
    if (v == 0)
        return;
    if (g_hero.items[0].item_id == g_current_item_slot)
        return;
    if (g_progress_statistics[31].count <= 0xFFFE)
        g_progress_statistics[31].count++;
    if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[31].last_time)
        g_progress_statistics[31].last_time = PAL_FRAMES(g_frame_counter);
    g_progress_statistics[31].level_mask = g_progress_statistics[31].level_mask | (1 << g_current_map_index) | 0x80000000;
    g_hero.pending_item[0] = math_l00_return_argument_2(v);
    g_hero.quick_swap_tap_timer = 0;
    g_hero.quick_swap_tap_window = 0;
}
