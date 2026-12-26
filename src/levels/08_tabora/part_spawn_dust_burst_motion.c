#include "common.h"
#include "structs/particle.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* Clears all four floats of a vector with one quadword store. */
static __inline__ void vzero(float *vector) {
    qzero(vector);
}

/* The same dust burst as part_spawn_dust_burst, except that a moby in state 5 hands the particles
   part of its own motion: 0.8 of the vector at vars + 0xD0 joins their velocity and 0.4 of
   that becomes their acceleration. */
/* Sprays a ring of dust puffs around a point, carrying some of the creature's own motion. */
void part_spawn_dust_burst_motion(Moby *moby, void *position, int count,
                      float speed, float rise, float maxRadius, float minRadius,
                      float size, float endSize)
{
    float offset[4], velocity[4], accel[4], motion[4];
    int fade_in, hold, fade_out;
    Particle *particle;
    DesertDuneMonsterVars *vars = moby->pvars;

    {
        int i;
        for (i = 0; i < count; i++) {
            float x, y;
            x = FastCos(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f));
            offset[0] = x * math_random_float_range(minRadius, maxRadius);
            y = FastSin(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f));
            y *= math_random_float_range(minRadius, maxRadius);
            offset[1] = y;
            offset[2] = 0;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            {
                float range = speed * ((maxRadius - FastVecLength(offset)) * 0.01666666753590107f) / maxRadius;
                vec_scale_to_length(velocity, offset, math_random_float_range(range * 0.25f, range));
            }
            velocity[2] += math_random_float_range(rise * 0.25f, rise) * 0.01666666753590107f;
            if (moby->state == 5) {
                qcopy(motion, vars->reaction.velocity);
                motion[2] = 0;
                FastVecScale(motion, vars->reaction.velocity, 0.8f);
                FastVecAdd(velocity, velocity, motion);
                FastVecScale(accel, motion, 0.4f);
            } else {
                vzero(accel);
            }
            FastVecAdd(offset, offset, position);
            offset[2] += -0.75f;
            velocity[3] = size;
            accel[3] = endSize;
            fade_in = FloatToInt(math_random_float_range(15.0f, 25.0f));
            hold = FloatToInt(math_random_float_range(20.0f, 40.0f));
            fade_out = FloatToInt(math_random_float_range(50.0f, 70.0f));
            particle = part_spawn_trail(offset, velocity, accel, 0x70204050, 0x7F7F7F, fade_in, hold, fade_out, -1);
            if (particle && (rand() & 1))
                particle->blend = 0x48;
        }
    }
}
