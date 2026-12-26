#include "common.h"
#include "pal_units.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"

extern float g_orbit_param_a __attribute__((sda));
extern float g_orbit_param_b __attribute__((sda));
extern float g_orbit_param_c __attribute__((sda));
extern float g_orbit_param_d __attribute__((sda));
extern float g_orbit_param_e __attribute__((sda));
extern float g_orbit_param_f __attribute__((sda));
extern void ref_L22_003A45F0_00(void *, float, float, float, float);
extern void ref_L22_003A45F0_01(void *, int, int, int);

               /* anim_start_blended */

/* One turn of the orbit: the first flag bit runs the object's own update, the
 * second one hands the result over to the child object. */
void orbit_update_pal(Moby *moby, int new_state, int state_arg1, int state_arg2, int flags, float default_scale) {
    Moby *obj = moby;
    SpaceShipVars *vars = moby->pvars;
    char *child;
    float scale;
    float p0;
    float p1;
    float p2;
    float p3;
    float value_a;
    float value_b;

    if (flags & 1) {
        if (vars->is_on_path == 0) {
            vars->last_seq = obj->next_seq;
            if (new_state == 11) {
                p0 = g_orbit_param_c * PAL_ACCEL(PER_SEC_SQ(1));
                p1 = g_orbit_param_d * PAL_SPEED(PER_SEC(1));
                p2 = g_orbit_param_e * PAL_ACCEL(DEG_PER_SEC_SQ(1));
                p3 = g_orbit_param_f * PAL_SPEED(DEG_PER_SEC(1));
                ref_L22_003A45F0_00(obj, p0, p1, p2, p3);
                obj->anim_speed = 1.5f;
                vars->move.max_speed = 0.6f;
            } else {
                p0 = g_orbit_param_a * PAL_ACCEL(PER_SEC_SQ(1));
                p1 = g_orbit_param_b * PAL_SPEED(PER_SEC(1));
                p2 = g_orbit_param_e * PAL_ACCEL(DEG_PER_SEC_SQ(1));
                p3 = g_orbit_param_f * PAL_SPEED(DEG_PER_SEC(1));
                ref_L22_003A45F0_00(obj, p0, p1, p2, p3);
                obj->anim_speed = 1.3f;
                vars->move.max_speed = PAL_SPEED(PER_SEC(20));
            }

            value_a = vars->move.turn_braking;
            value_b = vars->move.braking;
            value_a = value_a + value_a;
            value_b = value_b * 8.0f;
            vars->move.turn_braking = value_a;
            vars->move.braking = value_b;
            if (obj->next_seq != new_state) {
                ref_L22_003A45F0_01(obj, new_state, state_arg1, state_arg2);
            }
        }
    }
    if (vars->was_hit != 0) {
        return;
    }
    if (obj->next_seq < 11 || obj->next_seq > 12) {
        obj->anim_speed = default_scale;
    }
    scale = obj->anim_speed;
    *(float *)(((char *)(void *)vars->child) + 0x48) = scale;
    if (flags & 2) {
        child = (void *)vars->child;
        if (child != 0) {
            ref_L22_003A45F0_01(child, new_state, state_arg1, state_arg2);
        }
    }
}
