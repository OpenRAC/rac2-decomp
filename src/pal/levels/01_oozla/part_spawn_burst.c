#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/burst_particle_config.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

extern const BurstParticleConfig g_burst_particle_config;

/* part_l01_spawn_burst_pal, the PAL copy of part_l01_spawn_burst: the same C, where 0.016666668f becomes 0.020000001f and x, y and z take the 50 Hz scale. */
void part_l01_spawn_burst_pal(Moby *moby)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float acc[4] __attribute__((aligned(16)));
    Particle *particle;
    Moby *owner = moby;
    int color = g_burst_particle_config.color, color2 = g_burst_particle_config.color2, use_alt, life_a, life_b, life_c;
    int i, count;
    float trig, radial_speed, vertical_speed, outer_radius;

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
        radial_speed = FastVecLength(pos);
        outer_radius = g_burst_particle_config.outer;
        radial_speed = g_burst_particle_config.radial_speed * ((outer_radius - radial_speed) * PAL_SPEED(PER_SEC(1))) / outer_radius;
        vec_scale_to_length(vel, pos, math_random_float_range(radial_speed / g_burst_particle_config.radial_div, radial_speed));
        vertical_speed = g_burst_particle_config.vertical_speed;
        vel[2] += math_random_float_range(vertical_speed / g_burst_particle_config.vertical_div, vertical_speed) * PAL_SPEED(PER_SEC(1));
        qzero(acc);
        FastVecAdd(pos, pos, owner->position);
        pos[2] += g_burst_particle_config.height;
        vel[3] = g_burst_particle_config.vel_w;
        acc[3] = g_burst_particle_config.acc_w;
        use_alt = rand() & 1;
        if (!use_alt && (rand() & 1)) {
            color = g_burst_particle_config.alt_color;
            color2 = g_burst_particle_config.alt_color2;
        }
        life_a = FloatToInt((math_random_float_range(g_burst_particle_config.x_range[0], g_burst_particle_config.x_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        life_b = FloatToInt((math_random_float_range(g_burst_particle_config.y_range[0], g_burst_particle_config.y_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        life_c = FloatToInt((math_random_float_range(g_burst_particle_config.z_range[0], g_burst_particle_config.z_range[1]) * 5.0f + 2.0f) * 0.16666667f);
        particle = part_spawn_trail(pos, vel, acc, color, color2, life_a, life_b, life_c, -1);
        if (particle && use_alt)
            particle->blend = 0x48;
    }
}
