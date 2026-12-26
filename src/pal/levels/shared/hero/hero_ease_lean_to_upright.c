#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

typedef int Quadword __attribute__((mode(TI)));
extern void hero_update_lean_reference_pal(void);
extern void hero_rotate_matrix(float, float, float);
extern float math_approach_with_velocity(float *position, float target, float *velocity,
                          float acceleration, float damping, float limit, int direction);

/* Eases the hero's lean back toward upright in most states, or runs the full lean update in modes 1 and 2. */
void hero_ease_lean_to_upright_pal(void)
{
    Hero *base = &g_hero;
    Quadword v;
    int mode;
    int x;

    mode = base->gravity_mode;
    if (base->ground_tilt_timer != 0)
        mode = 1;

    if (mode == 0) {
        x = base->state.current;
        if ((u32)(x - 0x24) < 2)
            return;
        if (base->state.control_mode == HERO_MODE_SWIM || base->state.control_mode == 0x15 ||
            base->state.control_mode == 0x16 || base->state.control_mode == 0x1F)
            return;
        if (x == HERO_STATE_FATAL_FALL || x == HERO_STATE_SLIDE || x == HERO_STATE_GRAPPLE_SWING_FALL || x == HERO_STATE_GRAPPLE_SWING)
            return;
        v = *(Quadword *)base->motion.rot;
        math_approach_with_velocity((float *)&v, 0.0f, base->motion.rot_spring_vel, 0.0216f, 0.43200004f, 0.10471977f, 0);
        math_approach_with_velocity((float *)&v + 1, 0.0f, &base->motion.rot_spring_vel[1], 0.0216f, 0.43200004f, 0.10471977f, 0);
        hero_rotate_matrix(base->motion.rot_spring_vel[0], base->motion.rot_spring_vel[1], 0.0f);
        return;
    }
    if (mode < 0)
        return;
    if (mode >= 3)
        return;
    hero_update_lean_reference_pal();
}
