#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* part_spawn_radial_dust_puffs_pal, the PAL copy of part_spawn_radial_dust_puffs: the same C, where the 60 Hz step 1/60
   becomes 0.020000001f and the three random lifetimes take the 50 Hz scale, here in float. */

/* Spawns a burst of dust puffs around a point, flying outward and slightly up (PAL: 50 Hz speeds and lifetimes). */
void part_spawn_radial_dust_puffs_pal(Moby *moby, void *position, int count,
                      float speed, float rise, float maxRadius, float minRadius,
                      float size, float endSize)
{
    float offset[4], velocity[4], accel[4];
    int life1, life2, life3;
    Particle *particle;

    {
        int i;
        for (i = 0; i < count; i++) {
            float x, y;
            x = FastCos(math_random_float_range(-PI, PI));
            offset[0] = x * math_random_float_range(minRadius, maxRadius);
            y = FastSin(math_random_float_range(-PI, PI));
            y *= math_random_float_range(minRadius, maxRadius);
            offset[1] = y;
            offset[2] = 0;
            matrix_mul_vec3(offset, offset, moby->rot_rows[0]);
            {
                float range = speed * ((maxRadius - FastVecLength(offset)) * PAL_SPEED(PER_SEC(1))) / maxRadius;
                vec_scale_to_length(velocity, offset, math_random_float_range(range * 0.25f, range));
            }
            velocity[2] += math_random_float_range(rise * 0.25f, rise) * PAL_SPEED(PER_SEC(1));
            qzero_nc(accel);
            FastVecAdd(offset, offset, position);
            velocity[3] = size;
            accel[3] = endSize;
            life1 = FloatToInt((math_random_float_range(15.0f, 25.0f) * 5.0f + 2.0f) * 0.16666667f);
            life2 = FloatToInt((math_random_float_range(20.0f, 40.0f) * 5.0f + 2.0f) * 0.16666667f);
            life3 = FloatToInt((math_random_float_range(30.0f, 60.0f) * 5.0f + 2.0f) * 0.16666667f);
            particle = part_spawn_trail(offset, velocity, accel, 0x50204050, 0x7F7F7F, life1, life2, life3, -1);
            if (particle && (rand() & 1))
                particle->blend = 0x48;
        }
    }
}
