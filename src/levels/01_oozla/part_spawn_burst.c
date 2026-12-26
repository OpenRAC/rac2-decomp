#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/burst_particle_config.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

extern const BurstParticleConfig g_burst_particle_config;

/* Shoots out a burst of coloured particles from the moby. */
void part_l01_spawn_burst(Moby *source)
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
        trig = FastCos(math_random_float_range(-3.1415927f, 3.1415927f));
        trig *= math_random_float_range(g_burst_particle_config.inner, g_burst_particle_config.outer);
        pos[0] = trig;
        trig = FastSin(math_random_float_range(-3.1415927f, 3.1415927f));
        trig *= math_random_float_range(g_burst_particle_config.inner, g_burst_particle_config.outer);
        pos[1] = trig;
        pos[2] = 0;
        matrix_mul_vec3(pos, pos, ((float *)owner->rot_rows[0]));
        radialSpeed = FastVecLength(pos);
        w = g_burst_particle_config.outer;
        radialSpeed = g_burst_particle_config.radial_speed * ((w - radialSpeed) * 0.016666668f) / w;
        vec_scale_to_length(vel, pos, math_random_float_range(radialSpeed / g_burst_particle_config.radial_div, radialSpeed));
        verticalSpeed = g_burst_particle_config.vertical_speed;
        vel[2] += math_random_float_range(verticalSpeed / g_burst_particle_config.vertical_div, verticalSpeed) * 0.016666668f;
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
        x = FloatToInt(math_random_float_range(g_burst_particle_config.unk_010[0], g_burst_particle_config.unk_010[1]));
        y = FloatToInt(math_random_float_range(g_burst_particle_config.unk_018[0], g_burst_particle_config.unk_018[1]));
        z = FloatToInt(math_random_float_range(g_burst_particle_config.unk_020[0], g_burst_particle_config.unk_020[1]));
        particle = part_spawn_trail(pos, vel, acc, color, color2, x, y, z, -1);
        if (particle && flag)
            particle->blend = 0x48;
    }
}
