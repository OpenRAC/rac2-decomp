#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* part_spawn_dust_burst_motion_pal, the PAL copy of part_spawn_dust_burst_motion: the same C, where the per-frame 0.0166667f
   becomes 0.02f and the three particle timers are scaled to 50 Hz. */
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"

static __inline__ void vzero(float *v) {
    qzero(v);
}

/* The same dust burst as part_spawn_dust_burst, except that a moby in state 5 hands the particles
   part of its own motion: 0.8 of the vector at vars + 0xD0 joins their velocity and 0.4 of
   that becomes their acceleration. */
void part_spawn_dust_burst_motion_pal(Moby *moby, void *position, int count,
                      float speed, float rise, float max_radius, float min_radius,
                      float size, float end_size)
{
    float offset[4], velocity[4], accel[4], motion[4];
    int a, b, c;
    Particle *particle;
    DesertDuneMonsterVars *vars = moby->pvars;

    {
        int i;
        for (i = 0; i < count; i++) {
            float x, y;
            x = FastCos(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f));
            offset[0] = x * math_random_float_range(min_radius, max_radius);
            y = FastSin(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f));
            y *= math_random_float_range(min_radius, max_radius);
            offset[1] = y;
            offset[2] = 0;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            {
                float range = speed * ((max_radius - FastVecLength(offset)) * 0.020000001f) / max_radius;
                vec_scale_to_length(velocity, offset, math_random_float_range(range * 0.25f, range));
            }
            velocity[2] += math_random_float_range(rise * 0.25f, rise) * 0.020000001f;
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
            accel[3] = end_size;
            a = FloatToInt((math_random_float_range(15.0f, 25.0f) * 5.0f + 2.0f) * 0.16666667f);
            b = FloatToInt((math_random_float_range(20.0f, 40.0f) * 5.0f + 2.0f) * 0.16666667f);
            c = FloatToInt((math_random_float_range(50.0f, 70.0f) * 5.0f + 2.0f) * 0.16666667f);
            particle = part_spawn_trail(offset, velocity, accel, 0x70204050, 0x7F7F7F, a, b, c, -1);
            if (particle && (rand() & 1))
                particle->blend = 0x48;
        }
    }
}
