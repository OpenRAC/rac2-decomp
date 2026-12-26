#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern float math_spring_float_to_goal(f32 *a, f32 *b, f32 c, f32 d, f32 e, f32 f);
extern f32 func_00282C48_1(f32 v);
extern float FastVecLength(char *arg0);
extern float vec_distance_xy(char *arg0, char *arg1);
extern float fast_arc_tan(float arg0, float arg1);
extern float FastCos(float arg0);
extern float FastSin(float arg0);

/* Walks the resident player block: when the player is moving, has a short range and a
 * small health, the state word selects a new sub-state. The sub-state then drives a turn
 * towards a target point, which writes a velocity and a speed into the block.
 * The base is taken from the symbol again after the nested tests, and the sub-state store
 * goes through a second name for the block: the retail bytes keep the block's address in
 * $s1 and rebuild it (addiu $s0,$s1,-0x61E0) on every path that reaches the merge point,
 * and they build it a second time for the store, so both spellings are kept here. */
void hero_update_landing_slide_pal(void)
{
    Hero *p = &g_hero;
    f32 v;
    f32 dist, range, ang;

    if (p->wall_hit != 0) {
        if (0.0f < p->ground_distance) {
            if (p->motion.full_speed < 0.060000002f) {
                dist = FastVecLength(p->motion.velocity);
                if (dist < 0.060000002f) {
                    if (p->stick_magnitude < 0.2f) {
                        int state = p->state.control_mode;

                        if (state == 0 || state == 2 || state == 4 || state == 10
                            || state == 1) {
                            Hero *q = &g_hero;

                            q->wall_push_timer = 4;
                        }
                    }
                }
            }
        }
    }
    p = &g_hero;
    if (p->wall_push_timer != 0) {
        dist = vec_distance_xy(p->motion.pos, p->wall_contact_point);
        range = p->capsule_radius * 0.9f;
        if (dist < range) {
            f32 dx = p->motion.pos[0] - p->wall_contact_point[0];
            f32 dy = p->motion.pos[1] - p->wall_contact_point[1];

            ang = fast_arc_tan(dx, dy);
            if (dist < p->capsule_radius * 0.05f)
                ang = p->motion.rot[2];
            v = dist - range;
            math_spring_float_to_goal(&v, (f32 *)((char *)(u8 *)p + 0x274), 0.0f, 0.0432f, 0.43200004f, 0.056f);
            p->motion.platform_delta[0] = FastCos(ang) * *(f32 *)((char *)(u8 *)p + 0x274);
            p->motion.platform_delta[1] = FastSin(ang) * *(f32 *)((char *)(u8 *)p + 0x274);
            p->motion.platform_delta[2] = 0.0f;
        }
    } else {
        *(int *)((char *)(u8 *)p + 0x274) = 0;
    }
}
