/* KEPT: the qcopy options keep retail's 16-byte copy, and with -fno-gcse each loop gets the hero's address again
   (config/cflags.txt). */
#include "structs/particle.h"
#include "names.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} VecQuad;


extern Moby *moby_spawn_scaled_effect(void *position, float scale);
extern Particle *part_spawn_ripple(void *position, float *surface_z, int color, float size, float size_step);
extern Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);

/* Makes a splash where the hero is in the water: a moby when it asks for one, a number of rings on the surface and a
   number of drops. */
void part_emit_hero_dust_and_debris(int ring_count, int drop_count, int with_moby)
{
    VecQuad vector; /* the place of the moby and the rings, the velocity of the drops */
    VecQuad position;
    float angle, speed, size;
    int mode, frames;

    if (with_moby) {
        /* KEPT: no pointer to the hero here: the object holds the address of the position. */
        f32 *hero_position = (&g_hero.motion);

        vector.q = *(Quad *)hero_position;
        vector.f[2] = g_hero.water_surface_z;
        moby_spawn_scaled_effect(&vector, 2.25f);
    }
    if (ring_count > 0) {
        Hero *hero = &g_hero;

        do {
            --ring_count;
            vector.f[0] = hero->motion.pos[0] + math_random_float_range(-0.3f, 0.3f);
            vector.f[1] = hero->motion.pos[1] + math_random_float_range(-0.3f, 0.3f);
            vector.f[2] = hero->water_surface_z;
            size = math_random_float_range(0.3f, 0.6f);
            part_spawn_ripple(&vector, &hero->water_surface_z, -1, size, 5250.0f);
        } while (ring_count);
    }
    if (drop_count > 0) {
        int drops_left = drop_count;
        Hero *hero = &g_hero;

        do {
            --drops_left;
            angle = math_random_angle();
            speed = math_random_float_range(0.0f, 3.0f * (1.0f / 60.0f));
            vector.f[0] = FastCos(angle) * speed;
            vector.f[1] = FastSin(angle) * speed;
            vector.f[2] = math_random_float_range(3.0f * (1.0f / 60.0f), 8.0f * (1.0f / 60.0f));
            position.f[0] = hero->motion.pos[0] + vector.f[0] * 8.0f;
            /* BUG: x of the velocity again, not y, so the drops start on a diagonal line. */
            position.f[1] = hero->motion.pos[1] + vector.f[0] * 8.0f;
            position.f[2] = hero->water_surface_z - math_random_float_range(0.0f, 0.2f);
            mode = math_random_int_below(2);
            frames = math_random_int_range(90, 120);
            part_spawn_water_drop(&position, &vector, mode, frames);
        } while (drops_left);
    }
}
