#include "common.h"
#include "units.h"
#include "game/particles.h"
#include "vector_math.h"

#include "enums/level.h"
#include "structs/hero.h"
typedef struct {
    u8 pad000[0x264];
    float f264;
    u8 pad268[0x334 - 0x268];
    float f334;
} ResidentState_A220;
extern int g_current_map_index __attribute__((sda));

/* Emit ten particles radially around the hero, using the saved height outside level 6. */
void part_emit_hero_radial_particles_pal(void)
{
    float position[4], velocity[4];
    char *hero_position = &g_hero.motion;
    ResidentState_A220 *hero = (ResidentState_A220 *)(hero_position - 0x80);
    int i;
    int size_start, size_gain;
    float speed, yaw, pitch, radius;

    i = 9;
    do {
        size_start = FloatToInt(math_random_float_range(4200.0f, 7350.0f) * 0.001f);
        size_gain = FloatToInt(math_random_float_range(21000.0f, 31500.002f) * 0.001f);
        speed = math_random_float_range(0.0030000003f, 0.014f);
        qcopy(position, hero_position);
        if (g_current_map_index != LEVEL_NOTAK)
            position[2] = hero->f334;
        i--;
        yaw = math_random_angle();
        pitch = math_random_float_range(DEG(20), 1.3962636f);
        radius = math_random_float_range(0.05f, hero->f264 + 0.2f);
        vec_build_spherical_offset(velocity, speed, yaw, pitch);
        position[0] += FastCos(yaw) * radius;
        position[1] += FastSin(yaw) * radius;
        part_spawn_scaling(position, velocity, 0x7000c0f0, 0x70f0, 33, size_start, size_gain, 1);
    } while (i >= 0);
}
