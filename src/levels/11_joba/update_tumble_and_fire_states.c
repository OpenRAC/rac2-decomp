#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTumbleAndFireStatesVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 strength;
    /* 0x35 */ u8 pad_35[0x1B];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0x240];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ s32 fire_timer;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0xC];
    /* 0x2E4 */ s32 unk_2E4;
} UpdateTumbleAndFireStatesVars;

extern void drone_setup_and_hits(char *);
extern void drone_count_frames_draw_glow(char *);
extern void drone_kill_with_effects(char *);
extern void drone_aim_head_at_hero(char *);
extern u8 *joba_spark_create(void *, void *, void *, float);
/* The EE assigns the integer and FP argument banks independently. */
extern void PlacePointWithPolarJitterFlat(float, void *, void *, float, float);
extern int projectile_compute_flight_time(float, float, float, float);
extern char *arena_get_center_point(void *);
extern float vec_distance_xy(void *, void *);
extern float vec_distance_squared_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern int moby_step_at_own_position(void *);
extern float moby_get_anim_value(void *);
extern void moby_transform_joint_point(void *, int, void *);
extern int PlayMobySound(int, int, void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int fast_dec_word_timer(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern float g_l11_enemy_height_step __attribute__((sda));
extern float g_l11_enemy_state_value __attribute__((sda));
extern float g_l11_enemy_aim_jitter_radius __attribute__((sda));
extern float g_l11_enemy_aim_range __attribute__((sda));
extern int g_l11_enemy_fire_timer_init __attribute__((sda));
extern int g_l11_enemy_spin_random_range __attribute__((sda));
extern char g_l11_enemy_local_offset[16] SDATA(D_L11_001B1360) __attribute__((sda));

/* Updates the airborne tumble, approach, firing and reaction states. */
void UpdateTumbleAndFireStates(Moby *object)
{
    float target[4], before[4], after[4], delta[4], velocity[16];
    UpdateTumbleAndFireStatesVars *state = object->pvars;
    float distance, angle, height, frames, anim;
    int result, fireTimer;
    char *pos;
    char *aim;

    drone_setup_and_hits(object);
    qcopy(target, state->unk_50);
    pos = object->position;
    distance = vec_distance_xy(pos, target);
    angle = fast_arc_tan(target[0] - object->position[0], target[1] - object->position[1]);
    FastDiffRots(object->rot[2], angle);
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object)) {
            height = object->position[2];
            height -= g_l11_enemy_height_step;
            object->rot[2] = angle;
            object->rot[0] = 0;
            object->rot[1] = 0;
            frames = projectile_compute_flight_time(height,
                *(float *)((arena_get_center_point(object->parent)) + 8),
                state->unk_2A0[2], state->unk_2A0[3]);
            *(float *)((char *)state + 0x2B0) = (math_random_int_below(g_l11_enemy_spin_random_range) + 1) * 6.2831855f / frames;
            *(float *)((char *)state + 0x2B4) = (math_random_int_below(g_l11_enemy_spin_random_range) + 1) * 6.2831855f / frames;
            state->unk_2B8 = (math_random_int_below(g_l11_enemy_spin_random_range) + 1) * 6.2831855f / frames;
        }
        height = object->position[2];
        height -= g_l11_enemy_height_step;
        if (height >= *(float *)((arena_get_center_point(object->parent)) + 8)) {
            FastVecAdd(pos, pos, state->unk_2A0);
            state->unk_2A0[2] -= state->unk_2A0[3];
            matrix_mul_vec3(before, g_l11_enemy_local_offset, object->rot_rows);
            object->rot[0] = FastAddRotations(state->unk_2B0, object->rot[0]);
            object->rot[1] = FastAddRotations(state->unk_2B4, object->rot[1]);
            object->rot[2] = FastAddRotations(state->unk_2B8, object->rot[2]);
            euler_rotation_basis(object->rot_rows, object->rot);
            matrix_mul_vec3(after, g_l11_enemy_local_offset, object->rot_rows);
            FastVecSub(delta, before, after);
            FastVecAdd(pos, pos, delta);
        } else {
            object->rot[0] = 0;
            object->rot[1] = 0;
            moby_set_state(object, 4, -1);
        }
        break;
    case 4:
        result = flag_set_first_pending(object);
        aim = (char *)state + 0x2C0;
        if (result) {
            if (object->next_seq != 7)
                anim_start_blended(object, 7, 0, 3);
            object->anim_speed = g_l11_enemy_state_value;
            qcopy(aim, pos);
            PlacePointWithPolarJitterFlat(g_l11_enemy_aim_jitter_radius, aim, target, 45, 2);
        }
        object->position[2] -= g_l11_enemy_height_step;
        moby_turn_toward_target_and_step(object, aim, state->unk_2D4);
        object->position[2] += g_l11_enemy_height_step;
        if (vec_distance_squared_xy(object->position, aim) < 4.84f && object->in_view) {
            object->anim_speed = 1;
            moby_set_state(object, 5, -1);
            return;
        }
        if (vec_distance_squared_xy(aim, target) > g_l11_enemy_aim_range * g_l11_enemy_aim_range) {
            moby_set_state(object, 4, -1);
            return;
        }
        break;
    case 5:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != 3)
                anim_start_blended(object, 3, 0, 3);
            state->fire_timer = 0;
        } else {
            if (object->command == 0) {
                if (object->anim_flags & 2) {
                    object->command = 1;
                    if (object->next_seq != 4)
                        anim_start_blended(object, 4, 0, 7);
                    object->anim_speed = state->unk_2E4;
                    goto attack;
                }
            }
            if (object->command == 3 && (object->anim_flags & 2))
                moby_set_state(object, 4, -1);
        }
attack:
        if (object->command == 1) {
            anim = moby_get_anim_value(object);
            drone_aim_head_at_hero(object);
            PlayMobySound(2, 0, object);
            fireTimer = state->fire_timer;
            if (!fireTimer && anim < (fireTimer = g_l11_enemy_fire_timer_init) + 1) {
                state->fire_timer = fireTimer;
                moby_transform_joint_to_world(object, 1, before);
                /* This helper writes the complete 64-byte joint matrix. */
                moby_transform_joint_point(object, 1, velocity);
                joba_spark_create(before, object, velocity, state->strength);
                snd_play_from_class_bank(0, 0, object, 0xD4B);
            }
            fast_dec_word_timer(&state->fire_timer);
            if (distance > g_l11_enemy_aim_range) {
                object->command = 3;
                object->anim_speed = 1;
                if (object->next_seq != 5)
                    anim_start_blended(object, 5, 0, 3);
            }
        }
        object->position[2] -= g_l11_enemy_height_step;
        moby_step_at_own_position(object);
        object->position[2] += g_l11_enemy_height_step;
        break;
    case 6:
        if (flag_set_first_pending(object))
            snd_play_from_class_bank(2, 0, object, 0xD4B);
        result = moby_dispatch_action_by_kind(object, (char *)state + 0x170);
        if (result & 2)
            moby_set_state(object, 4, 1);
        if (result & 1) {
            PlayMobySound(3, 0, object);
            drone_kill_with_effects(object);
        }
        break;
    }
    drone_count_frames_draw_glow(object);
}
