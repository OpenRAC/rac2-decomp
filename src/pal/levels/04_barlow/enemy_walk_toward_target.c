#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/barlow_tribesman.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"

extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);

/* Walks the object toward a target while turning to face it. Returns 1 when it has arrived and finished turning, or when it has been stuck for too long (PAL: 50 Hz timings). */
int enemy_walk_toward_target_pal(Moby *moby, void *target, f32 desired_heading, f32 speed, f32 stop_distance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frame_speed = 0.0f;
    BarlowTribesmanVars *vars = moby->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, moby->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * PAL_ACCEL(PER_SEC_SQ(3));
    if (stop_distance < distance) {
        int collision = vars->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(moby->position, target, &angle, vars->route_nodes, collision, &vars->route_node, &vars->route_next, margin, 0.4f);
        math_approach_target_with_direction_mode(&moby->rot[2], angle, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &vars->brake, 0);
        if (FastDiffRots(moby->rot[2], angle) < DEG(30)) {
            math_step_value_toward_target(&frame_speed, &vars->walk_speed, distance, acceleration, acceleration, speed * PAL_SPEED(PER_SEC(1)));
        } else {
            vars->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&moby->rot[2], desired_heading, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(720))), &vars->brake, 0);
        ApproachValue(&vars->walk_speed, 0.0f, acceleration);
        if (vars->walk_speed == 0.0f && FastDiffRots(moby->rot[2], desired_heading) < DEG(5)) {
            vars->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, moby->rot_rows, vars->walk_speed);
    FastVecAdd(destination, displacement, moby->position);
    if (!moby_move_over_ground(moby, moby->position, destination, 0.75f, 0.75f, 0.4f, DEG(30), 0))
        vars->stuck_frames += 1;
    if (vars->stuck_frames >= 30) {
        vars->stuck_frames = 0;
        done = 1;
    }
    return done;
}

extern void gfx_update_color_fade_pal(void *moby, void *a1);
extern void value_set_and_smooth_pal(void *moby, void *a1, s32 a2, s32 a3, f32 f12);

/* Counts down the object's timers, ages the object by one tick and updates its animation blending (PAL: rates for 50 Hz). */
void enemy_tick_timers_blend_pal(Moby *moby) {
    char *vars = moby->pvars;
    u16 timer_value;

    gfx_update_color_fade_pal(moby, vars + 0x50);
    FastDecTimer(vars + 0x270);
    FastDecTimer(vars + 0x272);
    FastDecTimer(vars + 0x26);
    timer_value = moby->state_time;
    if (timer_value <= 0xFFFE) {
        moby->state_time = timer_value + 1;
    }
    vars += 0x2C0;
    joint_turn_update(moby, vars, 4, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(moby, vars, 4, 1, 2.5f);
}
