#include "common.h"
#include "structs/hero.h"
#include "structs/pad.h"

extern int g_input_block_flag __attribute__((section(".sdata")));
extern s32 FastDecTimer(s32);
extern void level_set_flag_d_true(void);

/* Counts down the hero's button-hold timers and starts the special action when the button is pressed again in time. */
void hero_update_button_hold_timers(void)
{
    Hero *hero;
    PadState *pad;
    u64 timer;

    FastDecTimer(&g_hero.quick_swap_tap_timer);
    FastDecTimer(&g_hero.quick_swap_tap_window);
    hero = ((char *)&g_hero + 0x24F8) - 0x24F8;
    if (0x37 == hero->state.current)
        return;
    if (hero->item_use_locked != 0)
        return;
    if (g_input_block_flag != 0)
        return;
    pad = (char *)&g_pad_state;
    if (pad->pressed & 0x10)
        hero->quick_swap_tap_timer = 20;
    timer = *(u32 *)((char *)hero + 0x24F8);
    if (timer == 0)
        return;
    if (pad->raw_released & 0x10) {
        if (hero->quick_swap_tap_window == 0) {
            hero->quick_swap_tap_window = 20;
            return;
        }
        hero->item_change_pending = 1;
        level_set_flag_d_true();
    }
}
