#include "common.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/particles/water_drop.h"
#include "vector_math.h"

extern void part_emit_hero_water_drop(int max_head_start, int wait);
extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);

/* Now and then throws up a drop of water near the hero, which moves with the hero. It is done after more than wait
   frames; the next wait is up to max_head_start frames shorter. */
void part_emit_hero_water_drop(int max_head_start, int wait)
{
    Hero *hero = &g_hero;
    float position[4];
    float velocity[4];
    float angle;
    float speed;
    int frames;

    (hero->spray_count)++;
    if (wait < hero->spray_count) {
        position[0] = hero->motion.pos[0] + math_random_float_range(-0.15f, 0.15f) + hero->motion.displacement[0] * 8.0f;
        position[1] = hero->motion.pos[1] + math_random_float_range(-0.15f, 0.15f) + hero->motion.displacement[1] * 8.0f;
        position[2] = hero->water_surface_z + 0.1f;
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, 3.0f * (1.0f / 60.0f));
        velocity[0] = FastCos(angle) * speed + hero->motion.displacement[0] * 0.75f;
        velocity[1] = FastSin(angle) * speed + hero->motion.displacement[1] * 0.75f;
        velocity[2] = math_random_float_range(3.0f * (1.0f / 60.0f), 6.5f * (1.0f / 60.0f));
        frames = math_random_int_range(90, 120);
        if (hero->water_depth < 0.25f) {
            part_spawn_water_drop(position, velocity, DROP_RINGS_ON_HERO_WATER, frames);
        } else {
            part_spawn_water_drop(position, velocity, DROP_RINGS_ON_WATER, frames);
        }
        g_hero.spray_count = math_random_int_below(max_head_start);
    }
}
