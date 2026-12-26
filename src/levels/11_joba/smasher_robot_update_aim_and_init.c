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
        state->unk_18 = &state->unk_100;
        speed = math_random_float_range(15.0f, 40.0f) * 0.01745329424738884f;
        if (math_random_int_below(2)) speed = -speed;
        state->speed = speed;
        if (math_random_int_below(2) == 1) object->flags |= MOBY_MIRRORED;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(12.0f);
        state->unk_80 = 0.8f;
        state->unk_8C = 0.4f;
        state->unk_BC = -1;
        state->unk_BD = -1;
        state->unk_BE = -1;
        state->unk_BF = -1;
        state->unk_C2 = -1;
        state->unk_108 = 0.4f;
        state->unk_4AC = 8.0f;
        state->unk_60 = 10;
        state->unk_98 = 5;
        state->unk_84 = 0.8f;
        state->unk_C3 = -1;
        state->unk_100 = 0.6f;
        state->unk_104 = 0.2f;
        state->unk_10C = 0.4f;
        state->unk_110 = 1.5707964897155762f;
        state->unk_130 = 0.523598849773407f;
        state->unk_12C = 0.0055555556900799274f;
        state->unk_28 = 3;
        state->angle = 0;
        enemy_spawn_child_parts(object, (char *)state + 0x4A0, 0, 1);
        state->unk_4CA = 0;
        smasher_robot_deactivate(object);
    }
    if (state->unk_4D2 == 0 && object->state != 11 && !g_enemy_ai_frozen) {
        object->flags |= MOBY_HAS_SHADOW;
        if (object->in_view && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 22;
        }
    } else object->flags &= ~MOBY_HAS_SHADOW;
    angle = FastAddRotations(state->angle, state->unk_4AC * 0.01745329424738884f);
    state->angle = angle;
    enemy_attach_turn_child_parts(object, (char *)state + 0x4A0, 1, g_identity_l11_matrix, angle);
    group_sync_counter(object, (char *)state + 0x4BC);
    if (object->state >= 3) {
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit && (other = *(char **)(hit + 0x20)) && !object->in_view) {
            if (other->oclass == 0xA03 /* moby class 2563 */ || other->oclass == 0xB89 /* moby class 2953 */)
                *(int *)(hit + 0x2C) = 0;
        }
        if (moby_apply_damage_to_object(object, (char *)state + 0x50, 0) == 5) {
            state->unk_E0 = 0;
            state->unk_E4 = 0.8377581834793091f;
        }
        smasher_robot_update_pairing(object);
        if (state->unk_4D2) {
            matrix_from_basis_rows(state->unk_230, object->rot_rows);
            gravity_get_up_direction(object->position, (char *)state + 0x260, 0);
            if (!arena_is_point_in_inner_zone((int)object->parent, object->position)) {
                state->unk_20 = 0;
                moby_set_state(object, 11, 5);
            }
        }
    }
    if (object->state >= 2 && state->unk_2E == 2)
        smasher_robot_deactivate(object);
}
