#include "common.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/gameplay.h"


/* hero_try_start_ledge_move is built in its dedicated unit. */

/* hero_check_fall_transition is built in its dedicated G8 unit. */

/* Drives one effect state: branches on several resource fields, decays and integrates two float components through three float helpers, and writes back the summed value. */
void hero_update_height_offset_pal(void)
{
    f32 old, v, r, sum;

    if (g_hero.state_timer >= 9
        || g_hero.surface_bob < 0.0f
        || g_hero.state.prev_control_mode == HERO_MODE_SWIM
        || g_hero.state.prev2_control_mode == HERO_MODE_SWIM) {
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            math_spring_float_to_goal(&g_hero.surface_bob,
                    &g_hero.water_spring_vel,
                    0.0f, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), 0.030000001f);
            g_hero.surface_bob_vel = 0.0f;
        } else {
            old = g_hero.surface_bob;
            v = g_hero.surface_bob_vel;
            g_hero.surface_bob_vel =
                v - (old * PAL_ACCEL(0.005f) + v * PAL_SPEED(0.045f));
            r = math_fabs(old);
            if (r < 0.001f) {
                if (g_hero.surface_bob_vel < 0.0001f)
                    g_hero.surface_bob_vel = 0.0f;
            }
        }
    }
    sum = g_hero.surface_bob
        + g_hero.surface_bob_vel;
    g_hero.surface_bob = sum;
    if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
        if (sum > 0.0f) {
            if (g_hero.surface_bob_vel > 0.0f)
                g_hero.surface_bob_vel = 0.0f;
            ApproachValue(&g_hero.surface_bob,
                    0.0f, PAL_SPEED(PER_SEC_SQ(42)));
        }
    }
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER) {
        f32 x = g_hero.water_surface_z;
        if (g_hero.state.control_mode == 22)
            x = g_hero.swim_surface_z;
        math_spring_float_to_goal(&g_hero.surface_z,
                &g_hero.surface_z_vel,
                x, PAL_ACCEL(0.027f), PAL_ACCEL(0.3f), 0.0f);
    }
    g_hero.motion.pos[2] =
        (g_hero.surface_z + (-0.12f))
        + g_hero.surface_bob;
}


extern int hero_get_step_offset_from_direction(void);
extern int pad_presses_within_frames(int, int, int, int);

/* Looks the object up in the shared table and stops when the lookup fails; otherwise the state
 * machine's offset advances the object and a second lookup asks for a transition when it
 * succeeds.  A set state word, a timer past 0.9 and a state other than the idle one ask for the
 * same transition, and a zero second argument asks for it with another code. */
int hero_try_start_move_from_buffer_pal(int window, int no_idle_fallback)
{
    int index;
    int r;

    if (PadPressedWithin(PAD_CROSS, window, &index) == 0)
        return 0;
    r = hero_get_step_offset_from_direction();
    if ((g_pad_state.held & PAD_R1) && r > 0) {
        if (pad_presses_within_frames(0x40, 0x1F000, window + r, r) != 0) {
            hero_l00_set_move_state(HERO_STATE_HIGH_JUMP, 1);
            return 1;
        }
    }
    if (g_hero.locked_on != 0) {
        if (0.9f < g_hero.stick_magnitude) {
            if (hero_classify_input_direction() != 2) {
                hero_l00_set_move_state(HERO_STATE_HIGH_JUMP, 1);
                return 1;
            }
        }
    }
    if (no_idle_fallback != 0)
        return 0;
    hero_l00_set_move_state(HERO_STATE_JUMP, 1);
    return 1;
}
