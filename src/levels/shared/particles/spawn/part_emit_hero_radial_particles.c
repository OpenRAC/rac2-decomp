#include "structs/particle.h"
#include "vector_math.h"

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_000[0x264];
    /* 0x264 */ f32 width; /* (assumed) */
    u8 unk_268[0xCC];
    /* 0x334 */ f32 ground_z; /* (assumed) */
} HeroState;

#define HERO_POSITION_OFFSET 0x80
#define LEVEL_NOTAK 6

/* KEPT: another linker name for vec_build_spherical_offset, which is part of the object. */
extern void func_002AF000_1(char *out, float length, float yaw, float pitch);
extern char g_hero_position[]; /* the position in g_hero_state */
extern int g_current_map_index __attribute__((sda));
extern Particle *part_spawn_scaling(void *position, void *velocity, unsigned int color, int end_color, int life,
                                    int size_start, int size_gain, int adds);

/* Throws ten growing puffs up and away from the hero in all directions, from the ground except on Notak. */
void part_emit_hero_radial_particles(void)
{
    float position[4], velocity[4];
    char *hero_position = g_hero_position;
    HeroState *hero = (HeroState *)(hero_position - HERO_POSITION_OFFSET);
    int i;
    int size_start, size_gain;
    float speed, yaw, pitch, radius;

    i = 9;
    do {
        /* In thousands. */
        size_start = FloatToInt(math_random_float_range(PARTICLE_SIZE_ONE * 0.02f, PARTICLE_SIZE_ONE * 0.035f)
                                * 0.001f);
        size_gain = FloatToInt(math_random_float_range(PARTICLE_SIZE_ONE * 0.1f, PARTICLE_SIZE_ONE * 0.15f) * 0.001f);
        speed = math_random_float_range(0.15f * (1.0f / 60.0f), 0.7f * (1.0f / 60.0f));
        qcopy(position, hero_position);
        if (g_current_map_index != LEVEL_NOTAK) {
            position[2] = hero->ground_z;
        }
        i--;
        yaw = math_random_angle();
        pitch = math_random_float_range(0.3490659f /* 20 degrees */, 1.3962636f /* 80 degrees */);
        radius = math_random_float_range(0.05f, hero->width + 0.2f);
        func_002AF000_1((char *)velocity, speed, yaw, pitch);
        position[0] += math_fast_sin_or_cos_a(yaw) * radius;
        position[1] += math_fast_sin_or_cos_b(yaw) * radius;
        part_spawn_scaling(position, velocity, 0x7000C0F0, 0x70F0, 40, size_start, size_gain, 1);
    } while (i >= 0);
}
