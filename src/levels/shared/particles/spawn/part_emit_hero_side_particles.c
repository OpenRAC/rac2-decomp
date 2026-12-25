#include "structs/particle.h"
#include "vector_math.h"

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x080 */ f32 x;
    /* 0x084 */ f32 y;
    u8 unk_88[0x10];
    /* 0x098 */ f32 yaw;
    u8 unk_9C[0x294];
    /* 0x330 */ f32 water_z; /* the surface of the water the hero is in */
    u8 unk_334[0x714];
    /* 0xA48 */ u16 splash_timer;
} HeroState;

#define EIGHTH_TURN 0.785398f /* 45 degrees */

extern HeroState g_hero_state_spawn_base; /* g_hero_state */
extern float fast_subtract_rotations(float a, float b);
/* KEPT: the floats come first; they go to registers of their own. */
extern Particle *part_spawn_random_tinted_effect(float size, float turn_speed, float *position, float *velocity,
                                                 float *surface_z);

/* Now and then makes a splash on each side of the hero in the water. It is done after more than wait frames;
   the next wait is up to max_head_start frames shorter. */
void part_emit_hero_side_particles(int max_head_start, int wait)
{
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float angle;
    float size;
    int frames;
    int i;

    frames = g_hero_state_spawn_base.splash_timer + 1;
    g_hero_state_spawn_base.splash_timer = frames;
    if (wait < (s16)frames) {
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                angle = FastAddRotations(g_hero_state_spawn_base.yaw, EIGHTH_TURN);
            } else {
                angle = fast_subtract_rotations(g_hero_state_spawn_base.yaw, EIGHTH_TURN);
            }
            velocity[0] = math_fast_sin_or_cos_a(angle) * (0.6f * (1.0f / 60.0f));
            velocity[1] = math_fast_sin_or_cos_b(angle) * (0.6f * (1.0f / 60.0f));
            position[0] = g_hero_state_spawn_base.x + velocity[0] * 18.0f;
            position[1] = g_hero_state_spawn_base.y + velocity[1] * 18.0f;
            position[2] = g_hero_state_spawn_base.water_z;
            velocity[2] = 0.0f;
            /* They stay behind. */
            velocity[0] = velocity[0] - math_fast_sin_or_cos_a(g_hero_state_spawn_base.yaw) * (1.5f * (1.0f / 60.0f));
            velocity[1] = velocity[1] - math_fast_sin_or_cos_b(g_hero_state_spawn_base.yaw) * (1.5f * (1.0f / 60.0f));
            size = math_random_float_range(0.4f, 0.5f);
            part_spawn_random_tinted_effect(size, i == 0 ? 2.0f : -2.0f, position, velocity,
                                            &g_hero_state_spawn_base.water_z);
            g_hero_state_spawn_base.splash_timer = max_head_start == 0 ? 0 : math_random_int_below(max_head_start);
        }
    }
}
