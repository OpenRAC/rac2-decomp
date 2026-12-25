#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} Vector;

/* A box of the level: its three sides, its middle, and more that is not read here. 128 bytes. */
typedef struct {
    f32 sides[3][4];
    f32 position[4];
    u8 unk_40[0x40];
} LevelBox;

/* The emitter's own data. */
typedef struct {
    /* 0x00 */ s16 first; /* its first particle in the shared tables */
    /* 0x02 */ s16 count;
    /* 0x04 */ s32 box; /* the box it fills, -1: none */
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ f32 spark_speed; /* upwards, units per second */
    /* 0x24 */ f32 spark_size_min;
    /* 0x28 */ f32 spark_size_max;
    /* 0x2C */ s16 spark_alpha_min;
    /* 0x2E */ s16 spark_alpha_max;
    /* 0x30 */ s32 spark_life_min;
    /* 0x34 */ s32 spark_life_max;
    /* 0x38 */ s32 color; /* made from the next three */
    /* 0x3C */ u8 red;
    /* 0x3D */ u8 green;
    /* 0x3E */ u8 blue;
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ s16 simple_count; /* how many more follow that part_init_simple sets up */
    /* 0x42 */ s16 makes_sparks;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius; /* the longer of the first two sides */
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ f32 unk_50; /* half the length of the third side */
} BoxEmitter;

enum EmitterState { EMITTER_STARTS = 0, EMITTER_RUNS = 1 };

extern LevelBox *g_linked_record_table;
extern Vector g_particle_positions[];
extern u8 g_particle_mirror_flags[];
extern s16 g_particle_fade_in_timers[];
extern float g_spark_bound_radius __attribute__((sda));
extern int g_spark_particle_count __attribute__((sda));
extern int g_spark_kind_min __attribute__((sda)); /* these two: the spin speed */
extern int g_spark_kind_max __attribute__((sda));
extern int g_spark_color_rgb __attribute__((sda));
extern float g_spark_particle_param_a __attribute__((sda));
extern float g_spark_particle_param_b __attribute__((sda));
extern f32 g_tether_zero_vec[]; /* the position of the camera or the hero (assumed) */
extern int math_fast_helper_a(void *sphere, float distance); /* below 0: it is out of view (assumed) */
extern void moby_mark_spawned(Moby *moby); /* deletes it (assumed) */
/* KEPT: the floats stand between the others, which sets up the arguments in retail's order. */
extern Particle *SpawnSpinningSparkParticle(float jitter, void *position, int spin_speed, float min_growth,
                                            void *velocity, float max_growth, int color, float size, int position_w);
extern void ref_L04_003C3BA0_00(void *draw, Moby *moby); /* linker name; a gfx_add_draw_callback function */
extern void DrawEmitterParticles(void *moby);
extern void part_init_from_ranges(Moby *moby, int index);
extern void part_init_simple(Moby *moby, int index);
extern u32 math_add_to_running_total(u32 count);

/* Updates an emitter (moby class 760) that fills a box of the level: first it sets up its particles, then it draws them
   and throws up sparks while it is in view. */
void particle_l04_emitter_update(Moby *moby)
{
    Vector bound, velocity, position;
    BoxEmitter *emitter = moby->pvars;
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
            moby_mark_spawned(moby);
            return;
        }
        emitter->radius = FastVecLength(g_linked_record_table[emitter->box].sides[1]);
        length = FastVecLength(g_linked_record_table[emitter->box].sides[0]);
        if (emitter->radius < length) {
            emitter->radius = length;
        }
        /* KEPT: unk_44 through a raw offset, which stores it later, as retail does. */
        *(f32 *)((char *)emitter + 0x44) = emitter->simple_count ? emitter->radius : 3.0f;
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
        emitter->color = (emitter->blue << 16) | (emitter->green << 8) | emitter->red;
        break;
    case EMITTER_RUNS: {
        int j;

        box = &g_linked_record_table[emitter->box];
        qcopy(&bound, box->position);
        bound.f[2] += 9.0f;
        bound.f[3] = 10.0f;
        if (math_fast_helper_a(&bound, g_spark_bound_radius) < 0) {
            return;
        }
        if (emitter->makes_sparks && (vec_distance_xy(g_tether_zero_vec, moby->position) < 128.0f)) {
            for (j = 0; j < g_spark_particle_count; j++) {
                /* A random place at the top of the box. */
                velocity.f[0] = math_random_signed_float_range(0.0f, 1.0f);
                velocity.f[1] = math_random_signed_float_range(0.0f, 1.0f);
                velocity.f[2] = 1.0f;
                velocity.f[3] = 1.0f;
                transform_vector(&position, &velocity, box);
                position.f[2] += 0.5f;
                velocity.f[0] = math_random_signed_float_range(0.0f, 0.004166667f);
                velocity.f[1] = math_random_signed_float_range(0.0f, 0.004166667f);
                velocity.f[2] = emitter->spark_speed * 0.016666668f /* 1 / 60 */;
                size = math_random_float_range(emitter->spark_size_min, emitter->spark_size_max);
                color = (math_random_int_range(emitter->spark_alpha_min, emitter->spark_alpha_max) << 24)
                        | g_spark_color_rgb;
                spin_speed = math_random_int_range(g_spark_kind_min, g_spark_kind_max);
                particle = SpawnSpinningSparkParticle(g_spark_particle_param_a, &position, spin_speed, 1.0f, &velocity,
                                                      g_spark_particle_param_b, color, size, 0);
                if (particle) {
                    puff = (FadingPuff *)particle->data;
                    particle->timer = math_random_int_range(emitter->spark_life_min, emitter->spark_life_max);
                    puff->state = PUFF_FADES_IN_TO_MAX;
                    puff->max_alpha = color >> 24;
                    puff->max_timer = *(u8 *)&particle->timer;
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
