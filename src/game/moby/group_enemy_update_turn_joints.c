#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

/* Moby fields used by the update. */


extern void enemy_attach_turn_child_parts(float, void *, void *, int, void *);
/* The incomplete sda array retains the retail absolute address macro. */
extern Vec4 g_zero_vector __attribute__((sda));
extern void gfx_draw_beam_quad_between_points_2(void);

/* Steer the object toward its turn target and update its joint chains. */
void group_enemy_update_turn_joints(Moby *object)
{
    RobotVars *data = object->pvars;

    if (object->behavior != ROBOT_IS_CALM && object->state != ROBOT_HANGS && object->behavior != ROBOT_IS_HIT && data->blades_stop == 0) {
        data->blade_angle = FastAddRotations(data->blade_angle, data->blade_speed * DEG(1));
        enemy_attach_turn_child_parts(data->blade_angle, object, data->blades, 1, &g_zero_vector);
    } else {
        enemy_attach_turn_child_parts(data->blade_angle, object, data->blades, 0, &g_zero_vector);
    }
    gfx_update_color_fade(object, &data->fade);
    FastDecTimer(&data->alert_timer);
    FastDecTimer(&data->action_delay);
    FastDecTimer(&data->info.hit_timer);
    joint_turn_update(object, &data->left_turn, 7, 0.03f, 0.3f);
    joint_turn_update(object, &data->right_turn, 8, 0.03f, 0.3f);
    if (object->state_time < 65535)
        object->state_time++;
    if (object->state == ROBOT_FALLS || object->state == ROBOT_STARTS_FALL || object->behavior == ROBOT_WAITS_TO_DROP || object->state == ROBOT_FLIES_TO_POINT)
        gfx_register_overlay_draw_callback(gfx_draw_beam_quad_between_points_2, object);
    group_sync_counter(object, &data->glow_frame);
    joint_turn_set_cheat_scale(object, &data->left_turn, 7, 1, 2.5f);
}
