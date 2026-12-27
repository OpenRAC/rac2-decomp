#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"

/* part_emit_disk_particles_pal, the PAL copy of part_emit_disk_particles: the same C, where 1/60 becomes 1/50, the
 * three FloatToInt arguments take the 50 Hz scale, and the acceleration address sits in a local set
 * before the rise term: its longer life keeps loop.c hoisting it past the nine extra scale insns. */

/* Built with -fno-gcse and -g: PRE would hoist object+0xC0 out of the loop, and -g gives the
 * nops before the div.s pairs. The acceleration clear is qzero_nc: cse forgets the frame
 * addresses there, so the constructor call builds them again, as retail does. */

extern int g_disk_particle_start_color __attribute__((sda)), g_disk_particle_end_color __attribute__((sda));
extern int g_disk_particle_alt_start_color __attribute__((sda)), g_disk_particle_alt_end_color __attribute__((sda));
extern float g_disk_particle_kind_min __attribute__((sda)), g_disk_particle_kind_max __attribute__((sda));
extern float g_disk_particle_duration_min __attribute__((sda)), g_disk_particle_duration_max __attribute__((sda));
extern float g_disk_particle_size_min __attribute__((sda)), g_disk_particle_size_max __attribute__((sda));
extern float g_disk_particle_speed_divisor __attribute__((sda)), g_disk_particle_rise_divisor __attribute__((sda));
extern float g_disk_particle_inherit_scale __attribute__((sda)), g_disk_particle_offset_z __attribute__((sda));

/* Emit two-ended particles from a transformed disk around the object. */
void part_emit_disk_particles_pal(Moby *object, void *position, int count,
                      float speed, float rise, float outer_radius, float inner_radius,
                      float start_scale, float end_scale)
{
    struct { Vec4 offset, velocity, acceleration, inherited; } frame;
    char *state = object->pvars;
    int start_color = g_disk_particle_start_color;
    int end_color = g_disk_particle_end_color;
    int particles_left;
    float y, distance, max_speed;
    int in_frames, mid_frames, out_frames;
    Particle *particle;
    Vec4 *acceleration;

    if (!GetCollHitMaterial()) {
        start_color = g_disk_particle_alt_start_color;
        end_color = g_disk_particle_alt_end_color;
    }
    if (count > 0) {
        particles_left = count;
        do {
        frame.offset.f[0] = FastCos(math_random_float_range(-PI, PI))
            * math_random_float_range(inner_radius, outer_radius);
        y = FastSin(math_random_float_range(-PI, PI));
        y *= math_random_float_range(inner_radius, outer_radius);
        frame.offset.f[1] = y;
        frame.offset.f[2] = 0.0f;
        matrix_mul_vec3(&frame.offset, &frame.offset, object->rot_rows);
        distance = FastVecLength(&frame.offset);
        max_speed = speed * ((outer_radius - distance) * 0.020000001f) / outer_radius;
        vec_scale_to_length(&frame.velocity, &frame.offset,
                     math_random_float_range(max_speed / g_disk_particle_speed_divisor, max_speed));
        frame.inherited.q = *(VecQuad *)state;
        frame.inherited.f[2] *= g_disk_particle_inherit_scale;
        FastVecAdd(&frame.velocity, &frame.velocity, &frame.inherited);
        acceleration = &frame.acceleration;
        frame.velocity.f[2] += math_random_float_range(rise / g_disk_particle_rise_divisor, rise) * 0.020000001f;
        qzero_nc(acceleration);
        FastVecAdd(&frame.offset, &frame.offset, position);
        frame.offset.f[2] += g_disk_particle_offset_z;
        frame.velocity.f[3] = start_scale;
        frame.acceleration.f[3] = end_scale;
        in_frames = FloatToInt((math_random_float_range(g_disk_particle_kind_min, g_disk_particle_kind_max) * 5.0f + 2.0f) * 0.16666667f);
        mid_frames = FloatToInt((math_random_float_range(g_disk_particle_duration_min, g_disk_particle_duration_max) * 5.0f + 2.0f) * 0.16666667f);
        out_frames = FloatToInt((math_random_float_range(g_disk_particle_size_min, g_disk_particle_size_max) * 5.0f + 2.0f) * 0.16666667f);
        particle = part_spawn_trail(&frame.offset, &frame.velocity, &frame.acceleration, start_color, end_color,
                               in_frames, mid_frames, out_frames, -1);
        if (particle && (rand() & 1))
            particle->blend = PARTICLE_ADDS;
        } while (--particles_left != 0);
    }
}
