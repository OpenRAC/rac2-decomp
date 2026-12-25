#include "structs/moby.h"
#include "vector_math.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword q;
    float f[4];
} Vector;

/* The part of the moby's class that this file reads. */
typedef struct {
    u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
} MobyClass;

#define PER_FRAME (1.0f / 60.0f) /* the speeds are in units a second */
#define RING_COUNT 4

extern void *part_spawn_hero_relative(void *position, void *velocity, int color, unsigned char life, unsigned char spin,
                                      int follows_hero, float size);
extern unsigned char *part_spawn_fading(void *position, int color, int spin, int texture_type, int blends, int life,
                                        int follows_hero, float size);
extern Vector g_level_origin_vec; /* the camera's position (assumed) */
extern int g_oozla_intro_stage; /* a counter: its low byte turns the rings */
extern int ref_L01_003CEB00_0; /* a counter that makes the colours pulse */
extern float g_sparkle_l01_speed_min __attribute__((sda));
extern float g_sparkle_l01_speed_max __attribute__((sda));
extern float g_glow_ring_jitter_min __attribute__((sda));
extern float g_sparkle_jitter_speed_max __attribute__((sda));
extern unsigned char g_sparkle_l01_alpha __attribute__((sda)); /* the life of a sparkle, in frames */
/* These two are the colours of the sparkles. */
extern int g_sparkle_particle_sprite __attribute__((sda));
extern int g_sparkle_trail_particle_sprite __attribute__((sda));
extern float g_sparkle_particle_size __attribute__((sda));
extern float g_sparkle_trail_particle_size __attribute__((sda));
extern int g_sparkle_ring_color_start __attribute__((sda));
extern int g_sparkle_ring_color_end __attribute__((sda));
extern float g_sparkle_scale_base __attribute__((sda));
extern float g_sparkle_scale_growth __attribute__((sda));
extern int g_sparkle_fade_param __attribute__((sda)); /* passed as blends */
extern int g_sparkle_fade_sprite __attribute__((sda)); /* passed as the texture type */

/* Now and then throws one large and three small sparkles from the moby, and draws four rings in a row on the side of
   the moby that is away from the camera. The rings pulse and turn, each larger than the one before. */
void part_spawn_sparkles_and_glow_rings(Moby *moby)
{
    float position[4], velocity[4], jitter[4], ring_position[4], ring_step[4];
    int i, ring_color, spin;
    int life;
    float inverse_255;
    float half;

    qcopy(position, moby->position);
    if (math_random_int_below(4) == 0) {
        vec_random_direction(velocity, g_sparkle_l01_speed_min * PER_FRAME, g_sparkle_l01_speed_max * PER_FRAME);
        life = g_sparkle_l01_alpha;
        spin = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_sparkle_particle_sprite, life, spin & 255, 0,
                                 g_sparkle_particle_size);
        for (i = 2; i >= 0; i--) {
            int small_life;

            vec_random_direction(jitter, g_glow_ring_jitter_min * PER_FRAME, g_sparkle_jitter_speed_max * PER_FRAME);
            FastVecAdd(velocity, velocity, jitter);
            small_life = g_sparkle_l01_alpha;
            spin = math_random_int_below(255);
            part_spawn_hero_relative(position, velocity, g_sparkle_trail_particle_sprite, small_life, spin & 255, 0,
                                     g_sparkle_trail_particle_size);
        }
    }
    inverse_255 = 1.0f / 255.0f;
    FastVecSub(ring_position, &g_level_origin_vec, position);
    half = 0.5f;
    vec_scale_to_length(ring_position, ring_position, -0.3f);
    vec_scale_to_length(ring_step, ring_position, 0.1f);
    FastVecAdd(ring_position, ring_position, position);
    for (i = 0; i < RING_COUNT; i++) {
        int turn;
        unsigned char ring_spin;
        /* Each ring is 20 frames ahead of the one before. */
        float value = IntToFloat(255 - ((ref_L01_003CEB00_0 + i * 20) & 255));

        ring_color = FastTweenColor(g_sparkle_ring_color_start, g_sparkle_ring_color_end,
                                    math_fabs(half - value * inverse_255));
        /* Two rings turn twice as fast, and every other one turns the other way. */
        turn = *(unsigned char *)&g_oozla_intro_stage;
        if (i & 2) {
            turn = turn * 2;
        }
        if (i & 1) {
            turn = 255 - turn;
        }
        ring_spin = turn;
        value = IntToFloat(i);
        part_spawn_fading(ring_position, ring_color, ring_spin, g_sparkle_fade_sprite, g_sparkle_fade_param, 2, 0,
                          (g_sparkle_scale_base + value * g_sparkle_scale_growth)
                              * (moby->scale / ((MobyClass *)moby->pclass)->scale));
        FastVecAdd(ring_position, ring_position, ring_step);
    }
}
