#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ArmShotVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x4C];
    /* 0x240 */ s32 unk_240;
} ArmShotVars;

typedef int TI128 __attribute__((mode(TI)));
extern u8 *g_snivelak_target __attribute__((sda));
extern float g_snivelak_arm_spread_a __attribute__((sda));
extern float g_snivelak_arm_spread_b __attribute__((sda));
extern float g_snivelak_arm_shot_radius __attribute__((sda));
extern float g_snivelak_child_template[4] __attribute__((sda));
extern void moby_transform_joint_point(void *, s32, void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern u8 *snivelak_spawn_shot_from_matrix_pal(void *, void *, s32);
extern s32 CollLine(void *, void *, s32, void *, s32);

/* Fires a shot from the boss's current arm toward the player with a small random spread, then switches to the other arm. */
void snivelak_fire_arm_shot_pal(Moby *moby)
{
    float matrix[16];
    float origin[4];
    float forward[4];
    float random[4];
    float hero[4];
    float child[4];
    float target[4];
    ArmShotVars *state;
    u8 **children;
    s32 index;
    float angle;
    float zero;
    float degree;
    float spread;
    if (g_snivelak_target) {
        state = moby->pvars;
        children = (u8 **)((u8 *)state + 0x238);
        moby_transform_joint_point(*(u8 **)((u32)children + (state->unk_240 << 2)), 0, matrix);
        children = (u8 **)((u32)children + (state->unk_240 << 2));
        anim_start_blended_pal(*children, 1, 0, 3);
        *(TI128 *)origin = *(TI128 *)(matrix + 12);
        vec_scale_to_length(forward, matrix, 20.0f);
        FastVecAdd(forward, forward, origin);
        *(TI128 *)hero = *(TI128 *)(g_snivelak_target + 0x10);
        hero[2] += 2.0f;
        zero = 0.0f;
        degree = 0.017453294f;
        angle = fast_arc_tan(moby->position[0] - *(float *)(g_snivelak_target + 0x10), moby->position[1] - *(float *)(g_snivelak_target + 0x14));
        spread = math_random_signed_float_range(zero, g_snivelak_arm_spread_a);
        angle = FastAddRotations(angle, spread * degree);
        spread = math_random_float_range(zero, g_snivelak_arm_spread_b);
        vec_build_spherical_offset(random, g_snivelak_arm_shot_radius, angle, spread * degree);
        FastVecAdd(random, random, hero);
        snivelak_spawn_shot_from_matrix_pal(moby, origin, 150);
        index = (state->unk_240 + 1) & 1;
        state->unk_240 = index;
        *(TI128 *)child = *(TI128 *)g_snivelak_child_template;
        if (index) child[1] = -child[1];
        matrix_mul_vec3(child, child, ((u8 *)state->unk_1F0) + 0xC0);
        FastVecAdd(child, child, ((u8 *)state->unk_1F0) + 0x10);
        *(TI128 *)target = *(TI128 *)(g_snivelak_target + 0x10);
        target[2] += 4.0f;
        if (CollLine(child, target, 2, state->unk_1F0, 0))
            state->unk_240 = (state->unk_240 + 1) & 1;
    }
}
