#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/particles.h"

extern u8 g_explosion_effect_desc[] __attribute__((sda));
extern u8 *g_particle_template_table[];
extern u8 *fireball_spawn(void *, void *, void *, int, float, float);
extern u8 g_beam_target_vec[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern u8 g_data_block_base[];

/* Sets the turning and speed limits for slow movement. (PAL: 50 Hz values) */
void extermibot_set_slow_limits_pal(u8 *moby) {
    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(20)), 0.064f, PAL_ACCEL(DEG_PER_SEC(96)), PAL_SPEED(PER_SEC(DEG(2880))));
}

/* Sets the turning and speed limits for fast movement. (PAL: 50 Hz values) */
void extermibot_set_fast_limits_pal(u8 *moby) {
    moby_set_controller_speed_limits(moby, 0.2f, PAL_SPEED(PER_SEC(11)), PAL_ACCEL(DEG_PER_SEC(96)), PAL_SPEED(PER_SEC(DEG(2880))));
}
