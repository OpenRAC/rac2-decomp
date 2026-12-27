#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"
/* UpdateBeamTrailParticles_pal, the PAL copy of UpdateBeamTrailParticles: the same C, where both effect lifetimes are scaled for 50 Hz. */
#include "enums/level.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x98];
    /* 0xA4 */ s32 moby_index;
} BeamTrailParticlesVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} BeamTrailParticlesVars2;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} UpdateBeamTrailParticlesParticle;

extern int g_current_map_index;
extern Moby *g_moby_pool_start_l05;
extern int g_level_effect_enabled __attribute__((sda));
/* The resident level index is also read through its GP address view. */
extern int current_level_gp SDATA(D_001A79F0);
extern Vec4 g_zero_vector_l05 __attribute__((sda));
extern Particle *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, float, float, int);

/* Updates the trail particles around the beam object and draws them as sprites (PAL: both effect lifetimes scaled for 50 Hz). */
void UpdateBeamTrailParticles_pal(Moby *object)
{
    float step[4];
    char *state = object->pvars;
    BeamTrailParticlesVars2 *other_vars;
    char *axis;
    float random_value, sprite_size;
    Particle *effect;
    char *detail;
    int kind, life_divisor;

    if (g_current_map_index == LEVEL_FELTZIN_SYSTEM || g_current_map_index == LEVEL_WUPASH_NEBULA) {
        other_vars = ((Moby *)((char *)g_moby_pool_start_l05 + (((BeamTrailParticlesVars *)state)->moby_index << 8)))->pvars;
        if (g_current_map_index == LEVEL_WUPASH_NEBULA ||
            (!coll_is_point_inside_unit_sphere(object->position, other_vars->unk_04) &&
             !coll_is_point_inside_unit_sphere(object->position, other_vars->unk_08) &&
             !coll_is_point_inside_unit_sphere(object->position, other_vars->unk_0C) &&
             !coll_is_point_inside_unit_sphere(object->position, other_vars->unk_10))) {
            char *particle;
            float *life;
            int i;

            axis = object->rot_rows;
            particle = state + 0xB0;
            life = (float *)(state + 0x1B0);
            for (i = 15; i >= 0; i--) {
                if (*life <= 0.0f) {
                    qcopy(particle, axis);
                    *(float *)(particle) += math_random_float_range(-0.2f, 0.2f);
                    ((UpdateBeamTrailParticlesParticle *)particle)->unk_04 += math_random_float_range(-0.2f, 0.2f);
                    ((UpdateBeamTrailParticlesParticle *)particle)->unk_08 += math_random_float_range(-0.2f, 0.2f);
                    vec_scale_to_length(particle, particle, math_random_float_range(24.0f, 30.0f));
                    FastVecAdd(particle, particle, object->position);
                    *life = math_random_float_range(11.0f, 14.0f);
                }
                qcopy(step, axis);
                random_value = math_random_float_range(0.15f, 0.25f);
                vec_scale_to_length(step, step, -random_value);
                *life -= random_value;
                FastVecAdd(particle, particle, step);
                sprite_size = math_random_float_range(0.07f, 0.12f);
                random_value = math_random_float_range(0.0f, 1.0f);
                gfx_draw_billboard_quad(particle, 0x47, 0x7F7F6464, 0, sprite_size, 0.0f, random_value);
                life++;
                particle += 16;
            }
        }
    }
    if (g_level_effect_enabled && current_level_gp == 15) {
        float *life = (float *)(state + 0x1B0);
        int i;

        axis = object->rot_rows;
        kind = 0x44;
        life_divisor = 6;
        state += 0xB0;
        for (i = 3; i >= 0; i--) {
            if (*life <= 0.0f) {
                qcopy(state, axis);
                *(float *)state += math_random_float_range(-0.2f, 0.2f);
                ((BeamTrailParticlesVars *)state)->unk_04 += math_random_float_range(-0.2f, 0.2f);
                ((BeamTrailParticlesVars *)state)->unk_08 += math_random_float_range(-0.2f, 0.2f);
                vec_scale_to_length(state, state, math_random_float_range(15.0f, 30.0f));
                FastVecAdd(state, state, object->position);
                *life = math_random_float_range(10.0f, 30.0f);
            }
            qcopy(step, axis);
            random_value = math_random_float_range(0.15f, 0.25f);
            vec_scale_to_length(step, step, -random_value);
            *life -= random_value;
            FastVecAdd(state, state, step);
            effect = SpawnSpinningSparkParticle(state, 2.0f, 1.03f, 1, &g_zero_vector_l05, 0x0A786E64, 1.045f, 210000.0f, 0);
            if (effect) {
                effect->blend = kind;
                effect->timer = (math_random_int_range(40, 70) * 5 + 2) / life_divisor;
            }
            effect = SpawnSpinningSparkParticle(state, 1.8f, 1.03f, 1, &g_zero_vector_l05, 0x0AADA196, 1.045f, 210000.0f, 0);
            if (effect) {
                effect->blend = kind;
                detail = effect->data;
                effect->timer = (math_random_int_range(40, 70) * 5 + 2) / life_divisor;
                effect->draw_range = FloatToInt(4.0f) + 0x40;
                *(float *)(detail + 0x1C) = 20.0f;
                *(int *)(detail + 4) = 3;
                detail[10] = 0x7F;
                detail[11] = effect->timer;
            }
            state += 16;
            life++;
        }
    }
}
