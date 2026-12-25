#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

#define HALF_TURN 3.1415927f
#define PER_FRAME 0.016666668f /* 1 / 60: the speeds are in units a second */
#define COLL_WATER 0 /* (rac1-decomp's meaning, assumed) */

extern Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
                                  int end_color, int in_frames, int mid_frames, int out_frames, int texture);
extern int func_001163B0(void); /* rand */
extern int GetCollHitMaterial(void);
extern int g_ring_l08_color_start SDATA(D_L08_001B1ADC);
extern int g_ring_l08_color_end SDATA(D_L08_001B1AE0);
extern int g_ring_l08_color_start_2 SDATA(D_L08_001B1B74);
extern int g_ring_l08_color_end_2 SDATA(D_L08_001B1B78);
extern float g_ring_speed_min_divisor SDATA(D_L08_001B1B14);
extern float g_ring_rise_min_divisor SDATA(D_L08_001B1B18);
extern float g_ring_boost_scale SDATA(D_L08_001B1B68);
extern float g_ring_height_offset SDATA(D_L08_001B1B6C);
/* These six are not colours: they are the lengths of the particle's three phases, in frames. */
extern float g_ring_red_min SDATA(D_L08_001B1AE4);
extern float g_ring_red_max SDATA(D_L08_001B1AE8);
extern float g_ring_green_min SDATA(D_L08_001B1AEC);
extern float g_ring_green_max SDATA(D_L08_001B1AF0);
extern float g_ring_blue_min SDATA(D_L08_001B1AF4);
extern float g_ring_blue_max SDATA(D_L08_001B1AF8);

/* Spawns count particles that fly up and outwards from a flat ring around a position, slower the further out they
   start. They also get the moby's velocity. The colour depends on what the last collision query hit. */
void part_spawn_ring(Moby *moby, void *position, int count, float speed, float rise, float max_radius,
                     float min_radius, float start_size, float end_size)
{
    float place[4], start_velocity[4], end_velocity[4], moby_velocity[4]; /* w of the first two velocities: the size */
    f32 *vars = moby->pvars; /* starts with its velocity */
    int start_color = g_ring_l08_color_start;
    int end_color = g_ring_l08_color_end;

    if (GetCollHitMaterial() == COLL_WATER) {
        start_color = g_ring_l08_color_start_2;
        end_color = g_ring_l08_color_end_2;
    }
    {
        int i;

        for (i = 0; i < count; i++) {
            int in_frames, mid_frames, out_frames;
            Particle *particle;
            float cosine, y, max_speed;

            cosine = math_fast_sin_or_cos_a(math_random_float_range(-HALF_TURN, HALF_TURN));
            place[0] = cosine * math_random_float_range(min_radius, max_radius);
            y = math_fast_sin_or_cos_b(math_random_float_range(-HALF_TURN, HALF_TURN));
            y *= math_random_float_range(min_radius, max_radius);
            place[1] = y;
            place[2] = 0;
            matrix_mul_vec3(place, place, moby->rot_rows);
            max_speed = (speed * ((max_radius - FastVecLength(place)) * PER_FRAME)) / max_radius;
            vec_scale_to_length(start_velocity, place,
                                math_random_float_range(max_speed / g_ring_speed_min_divisor, max_speed));
            qcopy(moby_velocity, vars);
            moby_velocity[2] *= g_ring_boost_scale;
            FastVecAdd(start_velocity, start_velocity, moby_velocity);
            start_velocity[2] += math_random_float_range(rise / g_ring_rise_min_divisor, rise) * PER_FRAME;
            qzero_nc(end_velocity);
            FastVecAdd(place, place, position);
            place[2] += g_ring_height_offset;
            start_velocity[3] = start_size;
            end_velocity[3] = end_size;
            in_frames = FloatToInt(math_random_float_range(g_ring_red_min, g_ring_red_max));
            mid_frames = FloatToInt(math_random_float_range(g_ring_green_min, g_ring_green_max));
            out_frames = FloatToInt(math_random_float_range(g_ring_blue_min, g_ring_blue_max));
            particle = part_spawn_trail(place, start_velocity, end_velocity, start_color, end_color, in_frames,
                                        mid_frames, out_frames, -1);
            if (particle && (func_001163B0() & 1)) {
                particle->blend = PARTICLE_ADDS;
            }
        }
    }
}
