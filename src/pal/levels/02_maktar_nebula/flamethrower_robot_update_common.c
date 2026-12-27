#include "common.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/impact.h"

extern int weapon_select_aim_target(void *, u32, float, float, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern CameraSystem g_camera_l02;
extern void flamethrower_robot_knock_out_pal(u8 *);

/* Sets up the actor and refreshes its three effect tracks. In state 0 it points the sub-object's
   record at +0x100, draws two byte values and a turn rate (15 to 40 degrees, negated half of the
   time) for +0x2D8, may set bit 0x8000 of the halfword at +0x34, fills the sub-object's tuning
   floats and arms it (flamethrower_robot_knock_out_pal). In every state it then, when the actor is shown (+0x31)
   and within 24.0 of g_camera_eye_l02, starts moby_update_ground_check, rebuilds the tracks at +0x290, +0x2A0
   and +0x2B0 from the matrix moby_transform_joint_point returns, and, from state 3 on, clears the carried
   record's word at +0x2C filtering by class, tests moby_apply_damage_to_object_pal against 5 and refreshes the
   +0x2E0 handle. Retail passes the actor to moby_set_controller_speed_limits (a0 is reloaded before the call), which
   the four-float declaration at the top of the file leaves out: the second name carries the
   five-argument prototype. */
void flamethrower_robot_update_common_pal(Moby *moby) {
    FlamethrowerRobotVars *vars = moby->pvars;
    float matrix[16];
    float turnRate;
    u8 *glowPoint;
    Impact *hitRecord;
    Moby *hitOwner;
    short hitClass;

    if (moby->state == 0) {
        vars->blocks.move = &vars->move.radius;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        turnRate = math_random_float_range(15.0f, 40.0f) * DEG(1);
        if (math_random_int_below(2) != 0)
            turnRate = -turnRate;
        vars->turn_direction = turnRate;
        if (math_random_int_below(2) == 1)
            moby->flags = moby->flags | MOBY_MIRRORED;
        vars->reaction.state = 8;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.behavior = FLAMETHROWER_ROBOT_WAS_HIT;
        vars->move.radius = 0.8f;
        vars->move.clearance = 0.5f;
        vars->move.max_step_up = 0.4f;
        vars->move.max_step_down = 0.4f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                        PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        vars->info.weight = 3;
        flamethrower_robot_knock_out_pal(moby);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    moby_transform_joint_to_world(moby, 1, vars->joint1_pos);
    glowPoint = &vars->glow_size;
    moby_transform_joint_to_world(moby, 2, vars->joint2_pos);
    moby_transform_joint_point(moby, 3, matrix);
    vec_clear_128(glowPoint);
    vars->glow_size = 0.25f;
    vars->unk_2B8 = 0;
    transform_vector(glowPoint, glowPoint, matrix);
    FastVecAdd(glowPoint, glowPoint, matrix + 12);
    if (moby->in_view != 0 && moby->state >= FLAMETHROWER_ROBOT_ENTERS) {
        hitRecord = moby_get_hit(moby, 0x10000, 1);
        if (hitRecord != 0) {
            hitOwner = *(u8 **)(&hitRecord->source);
            if (hitOwner != 0 && moby->in_view == 0) {
                hitClass = hitOwner->oclass;
                if (hitClass == MOBY_CLASS_SND_EMITTER || hitClass == MOBY_CLASS_BEAM_HAZARD)
                    *(int *)(&hitRecord->damage) = 0;
            }
        }
        if (moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0) == 5) {
            *(s32 *)vars->reaction.spin = 0;
            vars->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        if (moby->state >= 2 && vars->info.morph == 2)
            flamethrower_robot_knock_out_pal(moby);
        vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 100.0f, 100.0f, 0, 0);
        vars->target = vars->aim.moby;
    }
}
