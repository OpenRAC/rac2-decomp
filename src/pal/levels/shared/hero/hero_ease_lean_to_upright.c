#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "game/math.h"

extern void hero_update_lean_reference_pal(void);

/* Eases the hero's lean back toward upright in most states, or runs the full lean update in modes 1 and 2. */
void hero_ease_lean_to_upright_pal(void)
{
    VecQuad v;
    int mode;
    int x;

    mode = g_hero.gravity_mode;
    if (g_hero.ground_tilt_timer != 0)
        mode = 1;

    if (mode == 0) {
        x = g_hero.state.current;
        if ((u32)(x - 0x24) < 2)
            return;
        if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == 0x15 ||
            g_hero.state.control_mode == 0x16 || g_hero.state.control_mode == 0x1F)
            return;
        if (x == HERO_STATE_FATAL_FALL || x == HERO_STATE_SLIDE || x == HERO_STATE_GRAPPLE_SWING_FALL || x == HERO_STATE_GRAPPLE_SWING)
            return;
        v = *(VecQuad *)g_hero.motion.rot;
        math_approach_with_velocity((float *)&v, 0.0f, g_hero.motion.rot_spring_vel, PAL_ACCEL(0.015f), PAL_ACCEL(0.3f), PAL_SPEED(DEG(5)), 0);
        math_approach_with_velocity((float *)&v + 1, 0.0f, &g_hero.motion.rot_spring_vel[1], PAL_ACCEL(0.015f), PAL_ACCEL(0.3f), PAL_SPEED(DEG(5)), 0);
        hero_rotate_matrix(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
        return;
    }
    if (mode < 0)
        return;
    if (mode >= 3)
        return;
    hero_update_lean_reference_pal();
}
