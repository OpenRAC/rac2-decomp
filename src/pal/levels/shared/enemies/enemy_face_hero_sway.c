#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyFacePalVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ u8 pad_150[0x148];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x78];
    /* 0x314 */ f32 angle;
    /* 0x318 */ u8 pad_318[0x52];
    /* 0x36A */ u16 unk_36A;
    /* 0x36C */ u8 pad_36C[0x18];
    /* 0x384 */ f32 distance;
} EnemyFacePalVars;

/* func_PAL_L09_003EE908, the PAL copy of func_L09_003EA360: the same C, where the frame time
 * 0.016666668f becomes 0.020000001f, the three int cooldown settings are scaled by 5/6 and the
 * two aim channel values by 1.44f, and the projectile spawner is the PAL function. */
extern void moby_transform_joint_point(void *,int,void *);
extern float fast_vec_dist(void *,void *),vec_distance_xy(void *,void *),vec_length_xy(void *);
extern float fast_arc_tan(float,float),fast_subtract_rotations(float,float),math_random_float_range(float,float);
extern float IntToFloat(int),math_wrap_angle_to_pi(float),FastSin(float);
extern void FastVecScale(void *,void *,float),vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern void vec_add_random_offset(void *,float),anim_start_blended(void *,int,int,int);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern void *projectile_l09_spawn_pal(void *,void *,void *,int,int,float,float,float,float);
extern int g_frame_l09_counter MACRO_ADDR;
extern int D_L09_001B2388_gp SDATA(D_L09_001B2388);
extern float g_enemy_sway_speed __attribute__((sda));
extern float g_enemy_sway_random_max __attribute__((sda));
extern float g_enemy_sway_random_min __attribute__((sda));
extern float g_enemy_sway_random_offset __attribute__((sda));
extern float g_enemy_sway_min_distance __attribute__((sda));
extern int g_enemy_sway_byte __attribute__((sda));
extern int g_enemy_sway_threshold __attribute__((sda));
extern int g_enemy_sway_value_a __attribute__((sda));
extern float g_enemy_sway_distance __attribute__((sda));
extern int g_enemy_sway_value_b __attribute__((sda));
extern float g_enemy_sway_blend_divisor __attribute__((sda));
extern float g_enemy_sway_ease_rate __attribute__((sda));
extern float g_enemy_sway_ease_limit __attribute__((sda));

typedef union { u8 pad[0x318]; struct { u8 pad0[0x298]; float yaw; u8 pad1[0x314 - 0x29C]; float pitch; } aim; } AimState;

/* Tracks a shot direction in active states and drives the two aim channels.
 * The joint transform is a complete 64-byte matrix, not one vector.
 */
void enemy_face_hero_sway_pal(Moby *object)
{
    struct { float point[4], direction[4], joint[16]; } frame;
    EnemyFacePalVars *state = object->pvars;
    float blend = 1.0f, distance, angle;
    if ((unsigned)(object->state - 3) < 3) {
        moby_transform_joint_to_world(object, 0, frame.point);
        distance = fast_vec_dist(frame.point, state->unk_140) - 1.0f;
        distance /= g_enemy_sway_speed * 0.020000001f;
        distance *= math_random_float_range(g_enemy_sway_random_min, g_enemy_sway_random_max);
        FastVecScale(frame.direction, g_hero.motion.displacement, distance);
        vec_add_random_offset(frame.direction, g_enemy_sway_random_offset);
        frame.direction[2] = 0.0f;
        FastVecAdd(frame.direction, frame.direction, state->unk_140);
        FastVecSub(frame.point, frame.direction, frame.point);
        state->unk_298 = fast_subtract_rotations(
            fast_arc_tan(frame.point[0], frame.point[1]), object->rot[2]);
        moby_transform_joint_to_world(object, 1, frame.point);
        FastVecSub(frame.point, frame.direction, frame.point);
        angle = fast_subtract_rotations(-fast_arc_tan(vec_length_xy(frame.point), frame.point[2]),
                              object->rot[1]);
        if (angle > 0.349065899848938f) angle = 0.349065899848938f;
        else if (angle < -0.349065899848938f) angle = -0.349065899848938f;
        state->angle = angle;
    }
    if (object->state == 4) {
        if ((*(u64 *)((u8 *)state + 0x368) & 0xFFFF00FFULL) == 0) {
            if (object->seq != 1 && object->next_seq != 1)
                anim_start_blended(object, 1, 0, 0);
            distance = state->distance;
            if (distance < 1.0f) distance = g_enemy_sway_min_distance;
            moby_transform_joint_to_world(object, 2, frame.point);
            moby_transform_joint_point(object, 2, frame.joint);
            vec_scale_to_length(frame.direction, frame.joint, g_enemy_sway_speed * 0.020000001f);
            projectile_l09_spawn_pal(frame.point, object, frame.direction, 1, 1,
                              (float)((u8 *)state)[0x34], distance, 1.0f, 1.0f);
            ((u8 *)state)[0x369]++;
            ((u8 *)state)[0x368] = (g_enemy_sway_byte * 5 + 2) / 6;
            if (g_enemy_sway_threshold < ((u8 *)state)[0x369]) {
                ((u8 *)state)[0x369] = 0;
                state->unk_36A = (g_enemy_sway_value_a * 5 + 2) / 6;
                if (vec_distance_xy(object->position, state->unk_140) < g_enemy_sway_distance)
                    state->unk_36A = (g_enemy_sway_value_b * 5 + 2) / 6;
                if (object->next_seq != 0) anim_start_blended(object, 0, 0, 0);
            }
        }
        blend = IntToFloat(object->state_time) / g_enemy_sway_blend_divisor;
        if (blend > 1.0f) blend = 1.0f;
        else if (blend < 0.0f) blend = 0.0f;
    } else if (object->state < 3) {
        if (object->next_seq != 0) anim_start_blended(object, 0, 0, 0);
        blend = 0.1f;
        ((AimState *)state)->aim.pitch = FastSin(math_wrap_angle_to_pi(
            IntToFloat(D_L09_001B2388_gp) * 0.016666668f)) * 0.2617994248867035f;
        ((AimState *)state)->aim.yaw = FastSin(math_wrap_angle_to_pi(
            IntToFloat(g_frame_l09_counter) * 0.014285714365541935f)) * 0.349065899848938f;
    }
    blend *= 1.44f;
    moby_update_eased_node(object, (u8 *)state + 0x230, 0, g_enemy_sway_ease_rate * blend, g_enemy_sway_ease_limit * 1.44f);
    moby_update_eased_node(object, (u8 *)state + 0x2B0, 1, g_enemy_sway_ease_rate * blend, g_enemy_sway_ease_limit * 1.44f);
}
