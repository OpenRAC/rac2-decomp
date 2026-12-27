#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "globals/burst_particle_config.h"

extern const BurstParticleConfig g_burst_particle_config;

/* part_spawn_burst_l01_pal, the PAL copy of part_spawn_burst_l01: the same C, where 0.016666668f becomes 0.020000001f and x, y and z take the 50 Hz scale. */
void part_spawn_burst_l01_pal(Moby *source)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float acc[4] __attribute__((aligned(16)));
    Particle *particle;
    Moby *owner = source;
    int color = g_burst_particle_config.color, color2 = g_burst_particle_config.color2, flag, x, y, z;
    int i, count;
    float trig, radialSpeed, verticalSpeed, w;

    count = g_burst_particle_config.count;
    for (i = 0; i < count; i++) {
        trig = FastCos(math_random_float_range(-PI, PI));
        trig *= math_random_float_range(g_burst_particle_config.inner, g_burst_particle_config.outer);
        pos[0] = trig;
        trig = FastSin(math_random_float_range(-PI, PI));
        trig *= math_random_float_range(g_burst_particle_config.inner, g_burst_particle_config.outer);
        pos[1] = trig;
        pos[2] = 0;
        matrix_mul_vec3(pos, pos, ((float *)owner->rot_rows[0]));
        radialSpeed = FastVecLength(pos);
        w = g_burst_particle_config.outer;
        radialSpeed = g_burst_particle_config.radial_speed * ((w - radialSpeed) * PAL_SPEED(PER_SEC(1))) / w;
        vec_scale_to_length(vel, pos, math_random_float_range(radialSpeed / g_burst_particle_config.radial_div, radialSpeed));
        verticalSpeed = g_burst_particle_config.vertical_speed;
        vel[2] += math_random_float_range(verticalSpeed / g_burst_particle_config.vertical_div, verticalSpeed) * PAL_SPEED(PER_SEC(1));
        qzero(acc);
        FastVecAdd(pos, pos, owner->position);
        pos[2] += g_burst_particle_config.height;
        vel[3] = g_burst_particle_config.vel_w;
        acc[3] = g_burst_particle_config.acc_w;
        flag = rand() & 1;
        if (!flag && (rand() & 1)) {
            color = g_burst_particle_config.alt_color;
            color2 = g_burst_particle_config.alt_color2;
        }
        x = FloatToInt((math_random_float_range(g_burst_particle_config.x_range[0], g_burst_particle_config.x_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        y = FloatToInt((math_random_float_range(g_burst_particle_config.y_range[0], g_burst_particle_config.y_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        z = FloatToInt((math_random_float_range(g_burst_particle_config.z_range[0], g_burst_particle_config.z_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        particle = part_spawn_trail(pos, vel, acc, color, color2, x, y, z, -1);
        if (particle && flag)
            particle->blend = 0x48;
    }
}
