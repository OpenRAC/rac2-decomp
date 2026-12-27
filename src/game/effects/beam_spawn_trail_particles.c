#include "common.h"
#include "units.h"
#include "pvars/decoy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "structs/particle.h"
#include "structs/impact.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"

extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);

typedef struct { f32 f[4]; } __attribute__((aligned(16))) V4;
typedef struct { s32 f00; u8 p04[8]; s32 f0C; V4 v10; } N;
typedef struct { u8 p00[0x10]; V4 v10; u8 p20[0x48]; N *f68; u8 p6C[0x54]; V4 vC0; } X;
extern s32 g_level_frame_count __attribute__((sda));
extern Particle *SpawnSpinningSparkParticle(V4 *, f32, f32, f32, s32, V4 *, f32, u32, s32);

/* Adapted from RAC1 emit_beam_trail_particles (OpenRAC, GPL-3.0). */
/* Spawns the smoke and spark particles that trail behind the beam at the player's hand. */
void beam_spawn_trail_particles(X *moby) {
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
    Particle *particle;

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
            part_spawn_trailing_spark(&emit_pos, &velocity, 0x4F007FFF, 0x1FFFFFFF, 10, 1, 10000.0f);
        }
    } else {
        part_spawn_trailing_spark(&emit_pos, &velocity, 0x4F007FFF, 0x1FFFFFFF, 10, 1, 10000.0f);
    }
    if (vars->f0C) {
        spacing = fast_vec_dist(&vars->v10, &emit_pos) * 0.5f;
        FastVecSub(&trail_delta, &vars->v10, &emit_pos);
        for (i = 1; i < 2; i++) {
            vec_scale_to_length(&mid_point, &trail_delta, spacing * (f32)i);
            FastVecAdd(&mid_point, &emit_pos, &mid_point);
            part_spawn_trailing_spark(&mid_point, &velocity, 0x4F007FFF, 0x1FFFFFFF, 10, 1, 10000.0f);
        }
    }
    vars->f00 = math_random_int_below(10);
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
        velocity.f[2] -= PER_SEC(5);
    }
    if (g_hero.state.current == HERO_STATE_CHARGE_BOOTS) {
        color = 0xA0A0A0;
        size_factor = 1.037f;
        velocity.f[2] -= PER_SEC(3);
    }
    particle = SpawnSpinningSparkParticle(&emit_pos, 0.05f, 1.01f, size_factor, 6, &velocity, 30000.0f, color, 0);
    if (particle) particle->blend = 0x44;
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
            particle = SpawnSpinningSparkParticle(&mid_point, 0.05f, 1.01f, size_factor, 6, &velocity, 30000.0f, color, 0);
            if (particle) particle->blend = 0x44;
        }
    }
    qcopy(&vars->v10, &emit_pos);
    vars->f0C = 1;
}

/* Integer and float arguments have separate register banks. This interleaving
   preserves the measured argument setup order. */

/* Checks whether something hit the object. It takes damage from each hit and bursts when its health runs out. */
void moby_apply_hit_damage(Moby *object)
{
    DecoyVars *vars = object->pvars;
    Impact *hit = moby_get_hit(object, 0x30001, 0);
    float direction[4];

    fast_dec_word_timer((int *)&vars->timer_28);
    fast_dec_word_timer((int *)&vars->timer_2C);
    if (hit != 0 && (hit->source != vars->last_attacker ||
                     vars->timer_28 == 0)) {
        vars->last_attacker = hit->source;
        vars->timer_28 = 30;
        if (vars->timer_2C == 0) {
            if (*(unsigned short *)(&hit->kind) == 0x101 && vars->is_shocked == 0) {
                vars->timer_2C = 100;
                vars->is_shocked = 1;
            } else {
                vars->is_shocked = 0;
            }
        }
        PlayMobySound(0, 0, object);
        vars->hits_left -= hit->damage;
        gfx_start_color_fade(object, vars);
        if (vars->hits_left < 0.0f) {
            vec_add_random_offset(direction, 0.5f);
            SpawnExplosionEffects(object, direction, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            object->state = 6;
        }
    }
    ((unsigned char *)object)[0xA8] = 0xFF;
    gfx_update_color_fade(object, vars);
}
