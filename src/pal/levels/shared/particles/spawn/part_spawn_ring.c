#include "common.h"
#include "structs/particle.h"
#include "pvars/mining_vehicle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* part_spawn_ring_pal, the PAL copy of part_spawn_ring, written as part_emit_disk_particles_pal: 1/60 becomes 1/50, the
 * three FloatToInt arguments take the 50 Hz scale, and the acceleration address sits in a local set
 * before the rise term: its longer life keeps loop.c hoisting it past the nine extra scale insns. */

/* Built with -fno-gcse and -g: PRE would hoist object+0xC0 out of the loop, and -g gives the
 * nops before the div.s pairs. The acceleration clear is qzero_nc: cse forgets the frame
 * addresses there, so the constructor call builds them again, as retail does. */

extern int g_ring_l08_color_start __attribute__((sda)), g_ring_l08_color_end __attribute__((sda));
extern int g_ring_l08_color_start_2 __attribute__((sda)), g_ring_l08_color_end_2 __attribute__((sda));
extern float g_ring_red_min __attribute__((sda)), g_ring_red_max __attribute__((sda));
extern float g_ring_green_min __attribute__((sda)), g_ring_green_max __attribute__((sda));
extern float g_ring_blue_min __attribute__((sda)), g_ring_blue_max __attribute__((sda));
extern float g_ring_speed_min_divisor __attribute__((sda)), g_ring_rise_min_divisor __attribute__((sda));
extern float g_ring_boost_scale __attribute__((sda)), g_ring_height_offset __attribute__((sda));

/* Emit two-ended particles from a transformed disk around the object. */
/* Spawns a burst of small particles that fly outward from a point in a ring, rising and shrinking as they go (PAL: 50 Hz speeds). */
void part_spawn_ring_pal(Moby *object, void *position, int count,
                      float speed, float rise, float outer_radius, float inner_radius,
                      float start_scale, float end_scale)
{
    struct { Vec4 offset, velocity, acceleration, inherited; } frame;
    MiningVehicleVars *state = object->pvars;
    int start_color = g_ring_l08_color_start;
    int end_color = g_ring_l08_color_end;
    int n;
    float component, length, magnitude;
    int kind, duration, size;
    Particle *particle;
    Vec4 *acceleration;

    if (!GetCollHitMaterial()) {
        start_color = g_ring_l08_color_start_2;
        end_color = g_ring_l08_color_end_2;
    }
    if (count > 0) {
        n = count;
        do {
        frame.offset.f[0] = FastCos(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f))
            * math_random_float_range(inner_radius, outer_radius);
        component = FastSin(math_random_float_range(-3.1415927410125732f, 3.1415927410125732f));
        component *= math_random_float_range(inner_radius, outer_radius);
        frame.offset.f[1] = component;
        frame.offset.f[2] = 0.0f;
        matrix_mul_vec3(&frame.offset, &frame.offset, object->rot_rows);
        length = FastVecLength(&frame.offset);
        magnitude = speed * ((outer_radius - length) * 0.020000001f) / outer_radius;
        vec_scale_to_length(&frame.velocity, &frame.offset,
                     math_random_float_range(magnitude / g_ring_speed_min_divisor, magnitude));
        frame.inherited.q = *(VecQuad *)state->vel;
        frame.inherited.f[2] *= g_ring_boost_scale;
        FastVecAdd(&frame.velocity, &frame.velocity, &frame.inherited);
        acceleration = &frame.acceleration;
        frame.velocity.f[2] += math_random_float_range(rise / g_ring_rise_min_divisor, rise) * 0.020000001f;
        qzero_nc(acceleration);
        FastVecAdd(&frame.offset, &frame.offset, position);
        frame.offset.f[2] += g_ring_height_offset;
        frame.velocity.f[3] = start_scale;
        frame.acceleration.f[3] = end_scale;
        kind = FloatToInt((math_random_float_range(g_ring_red_min, g_ring_red_max) * 5.0f + 2.0f) * 0.16666667f);
        duration = FloatToInt((math_random_float_range(g_ring_green_min, g_ring_green_max) * 5.0f + 2.0f) * 0.16666667f);
        size = FloatToInt((math_random_float_range(g_ring_blue_min, g_ring_blue_max) * 5.0f + 2.0f) * 0.16666667f);
        particle = part_spawn_trail(&frame.offset, &frame.velocity, &frame.acceleration, start_color, end_color,
                               kind, duration, size, -1);
        if (particle && (rand() & 1))
            particle->blend = 0x48;
        } while (--n != 0);
    }
}
