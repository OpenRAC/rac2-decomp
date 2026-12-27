#include "common.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"


/* Walks the resident player block: when the player is moving, has a short range and a
 * small health, the state word selects a new sub-state. The sub-state then drives a turn
 * towards a target point, which writes a velocity and a speed into the block.
 * The base is taken from the symbol again after the nested tests, and the sub-state store
 * goes through a second name for the block: the retail bytes keep the block's address in
 * $s1 and rebuild it (addiu $s0,$s1,-0x61E0) on every path that reaches the merge point,
 * and they build it a second time for the store, so both spellings are kept here. */
void hero_update_landing_slide_pal(void)
{
    f32 overshoot;
    f32 dist, range, ang;

    if (g_hero.wall_hit != 0) {
        if (0.0f < g_hero.ground_distance) {
            if (g_hero.motion.full_speed < 0.060000002f) {
                dist = FastVecLength(g_hero.motion.velocity);
                if (dist < 0.060000002f) {
                    if (g_hero.stick_magnitude < 0.2f) {
                        int state = g_hero.state.control_mode;

                        if (state == HERO_MODE_IDLE || state == HERO_MODE_FALL || state == HERO_MODE_JUMP || state == HERO_MODE_PUSHBACK
                            || state == HERO_MODE_RUN) {

                            g_hero.wall_push_timer = 4;
                        }
                    }
                }
            }
        }
    }
    if (g_hero.wall_push_timer != 0) {
        dist = vec_distance_xy(g_hero.motion.pos, g_hero.wall_contact_point);
        range = g_hero.capsule_radius * 0.9f;
        if (dist < range) {
            f32 dx = g_hero.motion.pos[0] - g_hero.wall_contact_point[0];
            f32 dy = g_hero.motion.pos[1] - g_hero.wall_contact_point[1];

            ang = fast_arc_tan(dx, dy);
            if (dist < g_hero.capsule_radius * 0.05f)
                ang = g_hero.motion.rot[2];
            overshoot = dist - range;
            math_spring_float_to_goal(&overshoot, (f32 *)(&g_hero.wall_push_speed), 0.0f, 0.0432f, PAL_ACCEL(0.3f), 0.056f);
            g_hero.motion.platform_delta[0] = FastCos(ang) * g_hero.wall_push_speed;
            g_hero.motion.platform_delta[1] = FastSin(ang) * g_hero.wall_push_speed;
            g_hero.motion.platform_delta[2] = 0.0f;
        }
    } else {
        g_hero.wall_push_speed = 0;
    }
}
