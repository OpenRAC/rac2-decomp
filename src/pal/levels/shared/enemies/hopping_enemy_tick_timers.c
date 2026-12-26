#include "common.h"
#include "structs/moby.h"



extern s32 g_moby_list_start __attribute__((sda));
extern s32 g_hero_l12_lock_flag __attribute__((sda));
extern int FastDecTimer(s32);
extern void moby_update_eased_node(s32, s32, s32, f32, f32);
extern void value_set_and_smooth_pal(s32, s32, s32, s32, f32);

/* func_L12_00424078 is defined in L12_00424078-g8.c. */

/* func_L12_00426C08 is defined in L12_00426C08-g8.c. */

/* func_L12_004277F0 is defined in L12_004277F0-g8.c. */


/* Counts down the enemy's timers, ages it, and updates its glow effects. */
void hopping_enemy_tick_timers_pal(s32 moby_addr) {
    Moby *moby = moby_addr;
    s32 vars = (u32)moby->pvars;

    FastDecTimer(vars + 0x330);
    FastDecTimer(vars + 0x332);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    vars = vars + 0x280;
    moby_update_eased_node(moby, vars, 0, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(moby, vars, 0, 1, 1.8f);
}

