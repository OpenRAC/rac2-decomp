#include "common.h"
#include "structs/moby.h"
#include "pvars/smasher_robot.h"
extern float math_random_float_range(float, float);
extern s32 math_random_int_below(s32);
extern s32 FloatToInt(float);
extern float fast_vec_dist(char *, void *);
extern void moby_update_ground_check(char *);
extern float FastAddRotations(float, float);
extern void enemy_spawn_child_parts(char *, char *, s32, s32);
extern void enemy_attach_turn_child_parts(char *, char *, s32, void *, float);
extern void group_sync_counter(char *, char *);
extern char *moby_get_hit(char *, s32, s32);
extern s32 moby_apply_damage_to_object(char *, char *, s32);
extern void matrix_from_basis_rows(char *, char *);
extern void gravity_get_up_direction(char *, char *, s32);
extern s32 arena_is_point_in_inner_zone(s32, char *);
extern void moby_set_state(char *, s32, s32);
extern char g_camera_l11_position[];
extern char g_identity_l11_matrix[] __attribute__((sda));
extern s32 g_enemy_ai_frozen;
extern void smasher_robot_deactivate(char *);
extern void smasher_robot_update_pairing(char *);

/* Initializes the object and its child rig, then updates aim, damage and activation. */
void smasher_robot_update_aim_and_init(Moby *object)
{
    SmasherRobotVars *state = object->pvars;
    char *hit;
    Moby *other;
    float speed, angle;
    if (object->state == 0) {
        state->blocks.move = &state->move.radius;
        speed = math_random_float_range(15.0f, 40.0f) * 0.01745329424738884f;
        if (math_random_int_below(2)) speed = -speed;
        state->speed = speed;
        if (math_random_int_below(2) == 1) object->flags |= MOBY_MIRRORED;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(12.0f);
        state->reaction.radius = 0.8f;
        state->reaction.bounce = 0.4f;
        state->reaction.small_top_time = -1;
        state->reaction.small_land_time = -1;
        state->reaction.big_top_time = -1;
        state->reaction.big_land_time = -1;
        state->reaction.death_top_time = -1;
        state->move.max_step_up = 0.4f;
        state->turn_degrees = 8.0f;
        state->reaction.state = 10;
        state->reaction.behavior = 5;
        state->reaction.height = 0.8f;
        state->reaction.death_land_time = -1;
        state->move.radius = 0.6f;
        state->move.clearance = 0.2f;
        state->move.max_step_down = 0.4f;
        state->move.max_slope = 1.5707964897155762f;
        state->move.walk_angle = 0.523598849773407f;
        state->move.gravity = 0.0055555556900799274f;
        state->info.weight = 3;
        state->angle = 0;
        enemy_spawn_child_parts(object, state->child_parts, 0, 1);
        state->alert_kind = 0;
        smasher_robot_deactivate(object);
    }
    if (state->can_turn == 0 && object->state != 11 && !g_enemy_ai_frozen) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 22;
        }
    } else object->flags &= ~MOBY_HAS_SHADOW;
    angle = FastAddRotations(state->angle, state->turn_degrees * 0.01745329424738884f);
    state->angle = angle;
    enemy_attach_turn_child_parts(object, state->child_parts, 1, g_identity_l11_matrix, angle);
    group_sync_counter(object, &state->group_glow_time);
    if (object->state >= 3) {
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit && (other = *(char **)(hit + 0x20)) && !object->in_view) {
            if (other->oclass == 0xA03 /* moby class 2563 */ || other->oclass == 0xB89 /* moby class 2953 */)
                *(int *)(hit + 0x2C) = 0;
        }
        if (moby_apply_damage_to_object(object, &state->reaction.fade.timer, 0) == 5) {
            *(s32 *)state->reaction.spin = 0;
            state->reaction.spin[1] = 0.8377581834793091f;
        }
        smasher_robot_update_pairing(object);
        if (state->can_turn) {
            matrix_from_basis_rows(state->last_target, object->rot_rows);
            gravity_get_up_direction(object->position, state->up, 0);
            if (!arena_is_point_in_inner_zone((int)object->parent, object->position)) {
                *(s32 *)&state->info.health = 0;
                moby_set_state(object, 11, 5);
            }
        }
    }
    if (object->state >= 2 && state->info.morph == 2)
        smasher_robot_deactivate(object);
}
