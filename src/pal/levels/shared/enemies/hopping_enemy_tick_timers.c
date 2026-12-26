#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/math.h"


extern s32 g_moby_list_start __attribute__((sda));
extern s32 g_hero_l12_lock_flag __attribute__((sda));
extern void value_set_and_smooth_pal(s32, s32, s32, s32, f32);


/* Counts down the enemy's timers, ages it, and updates its glow effects. */
void hopping_enemy_tick_timers_pal(s32 moby_addr) {
    Moby *moby = moby_addr;
    s32 vars = (u32)moby->pvars;

    FastDecTimer(vars + 0x330);
    FastDecTimer(vars + 0x332);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    vars = vars + 0x280;
    joint_turn_update(moby, vars, 0, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(moby, vars, 0, 1, 1.8f);
}
