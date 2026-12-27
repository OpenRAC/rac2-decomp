#include "common.h"
#include "pal_units.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "game/moby.h"

extern float g_orbit_param_a __attribute__((sda));
extern float g_orbit_param_b __attribute__((sda));
extern float g_orbit_param_c __attribute__((sda));
extern float g_orbit_param_d __attribute__((sda));
extern float g_orbit_param_e __attribute__((sda));
extern float g_orbit_param_f __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);

               /* anim_start_blended */

/* One turn of the orbit: the first flag bit runs the object's own update, the
 * second one hands the result over to the child object. */
void orbit_update_pal(Moby *moby, int anim_id, int anim_frame, int blend_frames, int flags, float default_anim_speed) {
    Moby *obj = moby;
    SpaceShipVars *vars = moby->pvars;
    Moby *child;
    float scale;
    float max_accel;
    float p1;
    float max_turn_accel;
    float max_turn_speed;
    float g0;
    float g1;

    if (flags & 1) {
        if (vars->is_on_path == 0) {
            vars->last_seq = obj->next_seq;
            if (anim_id == 11) {
                max_accel = g_orbit_param_c * PAL_ACCEL(PER_SEC_SQ(1));
                p1 = g_orbit_param_d * PAL_SPEED(PER_SEC(1));
                max_turn_accel = g_orbit_param_e * PAL_ACCEL(DEG_PER_SEC_SQ(1));
                max_turn_speed = g_orbit_param_f * PAL_SPEED(DEG_PER_SEC(1));
                moby_set_controller_speed_limits(obj, max_accel, p1, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.5f;
                vars->move.max_speed = 0.6f;
            } else {
                max_accel = g_orbit_param_a * PAL_ACCEL(PER_SEC_SQ(1));
                p1 = g_orbit_param_b * PAL_SPEED(PER_SEC(1));
                max_turn_accel = g_orbit_param_e * PAL_ACCEL(DEG_PER_SEC_SQ(1));
                max_turn_speed = g_orbit_param_f * PAL_SPEED(DEG_PER_SEC(1));
                moby_set_controller_speed_limits(obj, max_accel, p1, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.3f;
                vars->move.max_speed = PAL_SPEED(PER_SEC(20));
            }

            g0 = vars->move.turn_braking;
            g1 = vars->move.braking;
            g0 = g0 + g0;
            g1 = g1 * 8.0f;
            vars->move.turn_braking = g0;
            vars->move.braking = g1;
            if (obj->next_seq != anim_id) {
                anim_start_blended_pal(obj, anim_id, anim_frame, blend_frames);
            }
        }
    }
    if (vars->was_hit != 0) {
        return;
    }
    if (obj->next_seq < 11 || obj->next_seq > 12) {
        obj->anim_speed = default_anim_speed;
    }
    scale = obj->anim_speed;
    vars->child->anim_speed = scale;
    if (flags & 2) {
        child = vars->child;
        if (child != 0) {
            anim_start_blended_pal(child, anim_id, anim_frame, blend_frames);
        }
    }
}
