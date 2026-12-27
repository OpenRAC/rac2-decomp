#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"

#include "structs/moby.h"
#include "pvars/robot.h"
extern void gfx_update_color_fade_pal(void *, void *);
extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern void enemy_attach_turn_child_parts_pal(void *, float, void *, int, void *);
extern Vec4 g_zero_vector __attribute__((sda));
extern void gfx_draw_beam_quad_between_points_2(void);

/* Steer the object toward its turn target and update its joint chains. */
void group_enemy_update_turn_joints_pal(Moby *object)
{
    RobotVars *data = object->pvars;

    if (object->behavior != ROBOT_IS_CALM && object->state != ROBOT_HANGS && object->behavior != ROBOT_IS_HIT && data->blades_stop == 0) {
        data->blade_angle = FastAddRotations(data->blade_angle, data->blade_speed * DEG(1));
        enemy_attach_turn_child_parts_pal(object, data->blade_angle, data->blades, 1, &g_zero_vector);
    } else {
        enemy_attach_turn_child_parts_pal(object, data->blade_angle, data->blades, 0, &g_zero_vector);
    }
    gfx_update_color_fade_pal(object, &data->fade);
    FastDecTimer(&data->alert_timer);
    FastDecTimer(&data->action_delay);
    FastDecTimer(&data->info.hit_timer);
    joint_turn_update(object, &data->left_turn, 7, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    joint_turn_update(object, &data->right_turn, 8, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    if (object->state_time < 65535)
        object->state_time++;
    if (object->state == ROBOT_FALLS || object->state == ROBOT_STARTS_FALL || object->behavior == ROBOT_WAITS_TO_DROP || object->state == ROBOT_FLIES_TO_POINT)
        gfx_register_overlay_draw_callback(gfx_draw_beam_quad_between_points_2, object);
    group_sync_counter(object, &data->glow_frame);
    value_set_and_smooth_pal(object, &data->left_turn, 7, 1, 2.5f);
}
