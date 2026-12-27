#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"

extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);

/* Walks the object toward a target point while turning to face it. Returns 1 once it has
   arrived or has been stuck too long (PAL: 50 Hz rates). */
int enemy_walk_toward_target_l11_pal(Moby *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frame_speed = 0.0f;
    TribeFighterVars *data = object->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, object->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * PAL_ACCEL(PER_SEC_SQ(3));
    if (stopDistance < distance) {
        int collision = data->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &angle, data->route_nodes, collision, &data->route_node, &data->route_next, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], angle, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &data->brake, 0);
        if (FastDiffRots(object->rot[2], angle) < DEG(30)) {
            math_step_value_toward_target(&frame_speed, &data->walk_speed, distance, acceleration, acceleration, speed * PAL_SPEED(PER_SEC(1)));
        } else {
            data->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desiredHeading, PAL_ACCEL(DEG(0.4f)), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(720))), &data->brake, 0);
        ApproachValue(&data->walk_speed, 0.0f, acceleration);
        if (data->walk_speed == 0.0f && FastDiffRots(object->rot[2], desiredHeading) < DEG(5)) {
            data->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, object->rot_rows, data->walk_speed);
    FastVecAdd(destination, displacement, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, DEG(30), 0))
        data->stuck_frames += 1;
    if (data->stuck_frames >= 30) {
        data->stuck_frames = 0;
        done = 1;
    }
    return done;
}

extern void gfx_update_color_fade_pal(char *object, char *p);
extern void value_set_and_smooth_pal(char *object, char *p, int kind, int a3, float f12);

/* re-arms the object's two guard nodes and restarts its measurement window */
void saur_beast_prepare_two_stage_anim_pal(Moby *moby)
{
    TribeFighterVars *vars = moby->pvars;

    gfx_update_color_fade_pal(moby, &vars->fade);
    FastDecTimer(&vars->attack_delay);
    FastDecTimer(&vars->info.hit_timer);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    joint_turn_update(moby, &vars->joint4_turn, 4, 0.0432f, PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(moby, &vars->joint4_turn, 4, 1, 3.5f);
}
