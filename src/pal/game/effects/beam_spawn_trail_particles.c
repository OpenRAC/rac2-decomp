#include "common.h"
#include "pal_units.h"
#include "game/particles.h"
#include "vector_math.h"

#include "structs/hero.h"
#include "pal_frames.h"

typedef struct { f32 f[4]; } __attribute__((aligned(16))) V4;

typedef struct { s32 f00; u8 p04[8]; s32 f0C; V4 v10; } N;

typedef struct { u8 p00[0x10]; V4 v10; u8 p20[0x48]; N *f68; u8 p6C[0x54]; V4 vC0; } X;

extern s32 g_level_frame_count __attribute__((sda));
extern u8 *part_spawn_spinning_spark_pal(V4 *, f32, f32, f32, f32, s32, V4 *, u32, s32);

/* Adapted from RAC1 emit_beam_trail_particles (OpenRAC, GPL-3.0). */
void beam_spawn_trail_particles_pal(X *moby) {
    V4 velocity;
    V4 emit_pos;
    V4 trail_delta;
    V4 mid_point;
    N *vars;
    f32 spacing;
    f32 size_factor;
    u32 color;
    s32 i;
    s32 count;
    s32 hero_weapon;
    u8 *particle;

    vars = moby->f68;
    velocity.f[0] = FastCos(math_random_angle()) * 0.05f;
    velocity.f[1] = FastSin(math_random_angle()) * 0.05f;
    velocity.f[2] = 0.0f;
    velocity.f[2] = -math_random_float_range(0.01f, 0.03f);
    matrix_mul_vec3(&velocity, &velocity, &moby->vC0);
    FastVecAdd(&velocity, &velocity, g_hero.motion.platform_carry);
    qcopy(&emit_pos, &moby->v10);
    if (g_hero.state.current == HERO_STATE_CHARGE_BOOTS) {
        if (g_level_frame_count % 3 == 0) {
            part_spawn_trailing_spark(&emit_pos, &velocity, 0x4F007FFF, 0x1FFFFFFF, PAL_FRAMES(10), 1, 10000.0f);
        }
    } else {
        part_spawn_trailing_spark(&emit_pos, &velocity, 0x4F007FFF, 0x1FFFFFFF, PAL_FRAMES(10), 1, 10000.0f);
    }
    if (vars->f0C) {
        spacing = fast_vec_dist(&vars->v10, &emit_pos) * 0.5f;
        FastVecSub(&trail_delta, &vars->v10, &emit_pos);
        for (i = 1; i < 2; i++) {
            vec_scale_to_length(&mid_point, &trail_delta, spacing * (f32)i);
            FastVecAdd(&mid_point, &emit_pos, &mid_point);
            part_spawn_trailing_spark(&mid_point, &velocity, 0x4F007FFF, 0x1FFFFFFF, PAL_FRAMES(10), 1, 10000.0f);
        }
    }
    vars->f00 = math_random_int_below(PAL_FRAMES(10));
    size_factor = 1.075f;
    color = 0x808080;
    velocity.f[0] = 0.0f;
    velocity.f[1] = 0.0f;
    velocity.f[2] = -0.3f;
    velocity.f[3] = 1.0f;
    matrix_mul_vec3(&velocity, &velocity, &moby->vC0);
    FastVecAdd(&emit_pos, &moby->v10, &velocity);
    velocity.f[3] = 1.0f;
    velocity.f[2] = -0.075f;
    velocity.f[0] = 0.0f;
    velocity.f[1] = 0.0f;
    matrix_mul_vec3(&velocity, &velocity, &moby->vC0);
    velocity.f[2] = 0.025f;
    FastVecAdd(&velocity, &velocity, g_hero.motion.platform_carry);
    if (g_hero.state.current == HERO_STATE_PACK_GLIDE) {
        color = 0xA0A0A0;
        size_factor = 1.0165f;
        velocity.f[2] -= PAL_SPEED(PER_SEC(5));
    }
    if (g_hero.state.current == HERO_STATE_CHARGE_BOOTS) {
        color = 0xA0A0A0;
        size_factor = 1.037f;
        velocity.f[2] -= PAL_SPEED(0.05f);
    }
    particle = part_spawn_spinning_spark_pal(&emit_pos, 0.05f, 1.01f, size_factor, 30000.0f, 6, &velocity, color, 0);
    if (particle) particle[3] = 0x44;
    if (vars->f0C) {
        spacing = fast_vec_dist(&vars->v10, &emit_pos) * 0.16667f;
        FastVecSub(&trail_delta, &vars->v10, &emit_pos);
        hero_weapon = g_hero.state.current;
        count = 4;
        if (hero_weapon == HERO_STATE_PACK_GLIDE) count = 2;
        if (hero_weapon == HERO_STATE_CHARGE_BOOTS) count = 1;
        for (i = 1; i < count; i++) {
            vec_scale_to_length(&mid_point, &trail_delta, spacing * (f32)i);
            FastVecAdd(&mid_point, &emit_pos, &mid_point);
            particle = part_spawn_spinning_spark_pal(&mid_point, 0.05f, 1.01f, size_factor, 30000.0f, 6, &velocity, color, 0);
            if (particle) particle[3] = 0x44;
        }
    }
    qcopy(&vars->v10, &emit_pos);
    vars->f0C = 1;
}
