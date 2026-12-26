#include "common.h"
#include "units.h"
#include "pvars/particle_emitter.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"


/* A box of the level: its three sides, its middle, and more that is not read here. 128 bytes. */
typedef struct {
    f32 sides[3][4];
    f32 position[4];
    u8 unk_40[0x40];
} LevelBox;


enum EmitterState { EMITTER_STARTS = 0, EMITTER_RUNS = 1 };

extern LevelBox *g_linked_record_table;
extern Vec4 g_particle_positions[];
extern u8 g_particle_mirror_flags[];
extern s16 g_particle_fade_in_timers[];
extern float g_spark_bound_radius __attribute__((sda));
extern int g_spark_particle_count __attribute__((sda));
extern int g_spark_spin_speed_min __attribute__((sda)); /* these two: the spin speed */
extern int g_spark_spin_speed_max __attribute__((sda));
extern int g_spark_color_rgb __attribute__((sda));
extern float g_spark_particle_param_a __attribute__((sda));
extern float g_spark_particle_param_b __attribute__((sda));
extern f32 g_camera_l04_position[];
/* KEPT: the floats stand between the others, which sets up the arguments in retail's order. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float min_growth, float max_growth, int spin_speed, void *velocity, float size, int color, int position_w);
extern void ref_L04_003C3BA0_00(void *draw, Moby *moby); /* linker name; a gfx_add_draw_callback function */
extern void DrawEmitterParticles(void *moby);
extern void part_init_from_ranges(Moby *moby, int index);
extern void part_init_simple(Moby *moby, int index);
extern u32 math_add_to_running_total(u32 count);

/* Updates an emitter (moby class 760) that fills a box of the level: first it sets up its particles, then it draws them
   and throws up sparks while it is in view. */
void particle_l04_emitter_update(Moby *moby)
{
    Vec4 bound, velocity, position;
    ParticleEmitterVars *emitter = moby->pvars;
    LevelBox *box;
    int i, end, color, spin_speed;
    float size, length;
    Particle *particle;
    FadingPuff *puff;

    switch (moby->state) {
    case EMITTER_STARTS:
        moby->state = EMITTER_RUNS;
        moby->update_dist = 255;
        if (emitter->box == -1) {
            DeleteMoby(moby);
            return;
        }
        emitter->link_radius = FastVecLength(g_linked_record_table[emitter->box].sides[1]);
        length = FastVecLength(g_linked_record_table[emitter->box].sides[0]);
        if (emitter->link_radius < length) {
            emitter->link_radius = length;
        }
        /* KEPT: unk_44 through a raw offset, which stores it later, as retail does. */
        *(f32 *)((char *)emitter + 0x44) = emitter->simple_count ? emitter->link_radius : 3.0f;
        emitter->unk_50 = FastVecLength(g_linked_record_table[emitter->box].sides[2]) * 0.5f;
        emitter->first = math_add_to_running_total(emitter->count + emitter->simple_count);
        end = emitter->first + emitter->count;
        for (i = emitter->first; i < end; i++) {
            g_particle_mirror_flags[i] = math_random_int_below(2);
            g_particle_positions[i].f[3] = 1.0f;
            part_init_from_ranges(moby, i);
            g_particle_fade_in_timers[i] = 0;
        }
        {
            int start = end;

            end += emitter->simple_count;
            for (i = start; i < end; i++) {
                g_particle_mirror_flags[i] = math_random_int_below(2);
                g_particle_positions[i].f[3] = 1.0f;
                part_init_simple(moby, i);
            }
        }
        g_linked_record_table[emitter->box].position[3] = 1.0f;
        emitter->color = (emitter->blue << 16) | (emitter->green << 8) | emitter->unk_3C;
        break;
    case EMITTER_RUNS: {
        int j;

        box = &g_linked_record_table[emitter->box];
        qcopy(&bound, box->position);
        bound.f[2] += 9.0f;
        bound.f[3] = 10.0f;
        if (fast_bsphere_check(&bound, g_spark_bound_radius) < 0) {
            return;
        }
        if (emitter->makes_sparks && (vec_distance_xy(g_camera_l04_position, moby->position) < 128.0f)) {
            for (j = 0; j < g_spark_particle_count; j++) {
                /* A random place at the top of the box. */
                velocity.f[0] = math_random_signed_float_range(0.0f, 1.0f);
                velocity.f[1] = math_random_signed_float_range(0.0f, 1.0f);
                velocity.f[2] = 1.0f;
                velocity.f[3] = 1.0f;
                transform_vector(&position, &velocity, box);
                position.f[2] += 0.5f;
                velocity.f[0] = math_random_signed_float_range(0.0f, PER_SEC_SQ(15));
                velocity.f[1] = math_random_signed_float_range(0.0f, PER_SEC_SQ(15));
                velocity.f[2] = emitter->spark_speed * PER_SEC(1) /* 1 / 60 */;
                size = math_random_float_range(emitter->spark_size_min, emitter->spark_size_max);
                color = (math_random_int_range(emitter->spark_alpha_min, emitter->spark_alpha_max) << 24)
                        | g_spark_color_rgb;
                spin_speed = math_random_int_range(g_spark_spin_speed_min, g_spark_spin_speed_max);
                particle = SpawnSpinningSparkParticle(&position, g_spark_particle_param_a, 1.0f, g_spark_particle_param_b, spin_speed, &velocity, size, color, 0);
                if (particle) {
                    puff = (FadingPuff *)particle->data;
                    particle->timer = math_random_int_range(emitter->spark_life_min, emitter->spark_life_max);
                    puff->state = PUFF_FADES_IN_TO_MAX;
                    puff->max_alpha = color >> 24;
                    puff->max_timer = particle->timer;
                    if (math_random_int_below(2)) {
                        particle->blend = PARTICLE_BLENDS;
                    }
                }
            }
        }
        ref_L04_003C3BA0_00(DrawEmitterParticles, moby);
        break;
    }
    }
}
