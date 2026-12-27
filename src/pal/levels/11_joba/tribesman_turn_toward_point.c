#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/joba_tribesman.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"

extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);

/* Walks the object toward a target point while turning to face it. Returns 1 once it has
   arrived or has been stuck too long (PAL: 50 Hz rates). */
int tribesman_turn_toward_point_pal(Moby *object, void *target, f32 desired_heading, f32 speed, f32 stop_distance, f32 margin) {
    f32 toTarget[4], scaled[4], destination[4];
    f32 targetAngle, frame_speed = 0.0f;
    JobaTribesmanVars *vars = object->pvars;
    int result = 0;
    f32 distance, acceleration;
    FastVecSub(toTarget, target, object->position);
    toTarget[2] = 0.0f;
    distance = FastVecLength(toTarget);
    acceleration = speed * 0.0012f;
    if (stop_distance < distance) {
        int collision = vars->node_index;
        targetAngle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &targetAngle, vars->route_nodes, collision, &vars->route_node, &vars->route_next, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], targetAngle, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &vars->brake, 0);
        if (FastDiffRots(object->rot[2], targetAngle) < DEG(30)) {
            math_step_value_toward_target(&frame_speed, &vars->walk_speed, distance, acceleration, acceleration, speed * PAL_SPEED(PER_SEC(1)));
        } else {
            vars->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desired_heading, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(720))), &vars->brake, 0);
        ApproachValue(&vars->walk_speed, 0.0f, acceleration);
        if (vars->walk_speed == 0.0f && FastDiffRots(object->rot[2], desired_heading) < DEG(5)) {
            vars->brake = 0.0f;
            result = 1;
        }
    }
    vec_scale_to_length(scaled, object->rot_rows, vars->walk_speed);
    FastVecAdd(destination, scaled, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, DEG(30), 0))
        vars->stuck_frames += 1;
    if (vars->stuck_frames >= 30) {
        vars->stuck_frames = 0;
        result = 1;
    }
    return result;
}

extern void gfx_update_color_fade_pal(char *object, char *p);
extern void value_set_and_smooth_pal(char *object, char *p, int kind, int a3, float f12);

/* re-arms the object's two guard nodes and restarts its measurement window */
void tribesman_rearm_guard_nodes_pal(Moby *object)
{
    JobaTribesmanVars *vars = object->pvars;

    gfx_update_color_fade_pal(object, &vars->fade);
    FastDecTimer(&vars->attack_delay);
    FastDecTimer(&vars->info.hit_timer);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    joint_turn_update(object, &vars->joint4_turn, 4, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(object, &vars->joint4_turn, 4, 1, 3.5f);
}
