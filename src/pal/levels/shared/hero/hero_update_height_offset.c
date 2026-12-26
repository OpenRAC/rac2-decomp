#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern float math_spring_float_to_goal(f32 *a, f32 *b, f32 c, f32 d, f32 e, f32 f);
extern f32 math_fabs(f32 v);
extern f32 ApproachValue(f32 *p, f32 v, f32 w);

/* func_L00_002C8CB0 is built in its dedicated unit. */

/* func_L00_002C8E10 is built in its dedicated G8 unit. */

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
                    0.0f, 0.0432f, 0.43200004f, 0.030000001f);
            g_hero.surface_bob_vel = 0.0f;
        } else {
            old = g_hero.surface_bob;
            v = g_hero.surface_bob_vel;
            g_hero.surface_bob_vel =
                v - (old * 0.0072000003f + v * 0.054000005f);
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
                    0.0f, 0.014f);
        }
    }
    if (g_hero.state.current != HERO_STATE_FREEZE_IN_WATER) {
        f32 x = g_hero.water_surface_z;
        if (g_hero.state.control_mode == 22)
            x = g_hero.swim_surface_z;
        math_spring_float_to_goal(&g_hero.surface_z,
                &g_hero.surface_z_vel,
                x, 0.03888f, 0.43200004f, 0.0f);
    }
    g_hero.motion.pos[2] =
        (g_hero.surface_z + (-0.12f))
        + g_hero.surface_bob;
}



extern s32 hero_l00_set_move_state(int a0, int a1);
extern int PadPressedWithin(int, int, int *);
extern int hero_get_step_offset_from_direction(void);
extern int pad_presses_within_frames(int, int, int, int);
extern int g_pad_pressed_flags[];

/* Looks the object up in the shared table and stops when the lookup fails; otherwise the state
 * machine's offset advances the object and a second lookup asks for a transition when it
 * succeeds.  A set state word, a timer past 0.9 and a state other than the idle one ask for the
 * same transition, and a zero second argument asks for it with another code. */
int hero_try_start_move_from_buffer_pal(int window, int no_idle_fallback)
{
    int index;
    int r;
    Hero *p;

    if (PadPressedWithin(0x40, window, &index) == 0)
        return 0;
    r = hero_get_step_offset_from_direction();
    if ((g_pad_pressed_flags[0] & 8) && r > 0) {
        if (pad_presses_within_frames(0x40, 0x1F000, window + r, r) != 0) {
            hero_l00_set_move_state(HERO_STATE_HIGH_JUMP, 1);
            return 1;
        }
    }
    p = &g_hero;
    if (p->locked_on != 0) {
        if (0.9f < p->stick_magnitude) {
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

