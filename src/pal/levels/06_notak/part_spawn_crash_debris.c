#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
extern char *part_spawn_water_drop_pal(float *, float *, int, int);
extern float g_debris_spawn_height __attribute__((sda));

/* Makes a big burst of debris and particles flying outward when the machine crashes to the ground (PAL: 50 Hz timings). */
void part_spawn_crash_debris_pal(Moby *self)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4];
    float spawn[4];
    int n = 5;
    int i;
    Particle *particle;

    PlayMobySound(2, 0, self);
    qcopy(pos, self->position);
    g_debris_spawn_height = pos[2];
    moby_spawn_scaled_effect(pos, 11.25f);
    for (i = 0x59; i >= 0; i--) {
        math_random_planar_offset(vel, n * PAL_SPEED(PER_SEC(2)));
        vel[2] = n * PAL_SPEED(PER_SEC(1)) * math_random_float_range(2.0f, 3.5f);
        spawn[0] = self->position[0] + vel[0] * 8.0f;
        spawn[1] = self->position[1] + vel[1] * 8.0f;
        spawn[2] = g_debris_spawn_height - math_random_float_range(0.0f, 0.2f);
        particle = part_spawn_water_drop_pal(spawn, vel, math_random_int_below(2), n * math_random_int_range(0x5A, 0x78));
        if ((char *)particle != 0)
            particle->size = particle->size * math_random_float_range(4.0f, 6.0f);
    }
}
