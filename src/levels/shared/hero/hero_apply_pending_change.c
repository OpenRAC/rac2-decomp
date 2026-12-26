#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
#include "enums/item_id.h"

typedef struct {
    char pad0[0x174];
    unsigned short count;
    char pad176[2];
    unsigned int best;
    unsigned int mask;
} Stats;

extern Stats g_progress_statistics;
extern int g_current_item_slot __attribute__((section(".sdata")));
extern int g_menu_choice_table __attribute__((section(".sdata")));
extern unsigned int g_frame_counter __attribute__((section(".sdata")));
extern int g_current_map_index __attribute__((section(".sdata")));
extern int math_l00_return_argument_2(int);

/* Applies a pending hero change request: counts it in the statistics and switches the hero to the new value. */
void hero_apply_pending_change(void)
{
    int newValue;
    int altValue;

    if (g_hero.item_change_pending == 0)
        return;
    altValue = g_menu_choice_table;
    newValue = g_current_item_slot;
    if (g_hero.items[0].item_id == ITEM_WRENCH)
        newValue = altValue;
    g_hero.item_change_pending = 0;
    if (newValue == 0)
        return;
    if (g_hero.items[0].item_id == g_current_item_slot)
        return;
    if (g_progress_statistics.count <= 0xFFFE)
        g_progress_statistics.count++;
    if (g_frame_counter > g_progress_statistics.best)
        g_progress_statistics.best = g_frame_counter;
    g_progress_statistics.mask = g_progress_statistics.mask | (1 << g_current_map_index) | 0x80000000;
    g_hero.pending_item[0] = math_l00_return_argument_2(newValue);
    g_hero.quick_swap_tap_timer = 0;
    g_hero.quick_swap_tap_window = 0;
}
