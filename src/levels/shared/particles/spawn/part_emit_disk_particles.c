/* KEPT: built with -g, for the nops that its line labels put before the divides, and -fno-gcse, which keeps the
   address of the matrix in the loop (config/cflags.txt). */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef int ParticleQuad __attribute__((mode(TI)));
typedef union {
    ParticleQuad q;
    float f[4];
} ParticleVector;

extern int g_disk_particle_start_color __attribute__((sda)), g_disk_particle_end_color __attribute__((sda));
extern int g_disk_particle_alt_start_color __attribute__((sda)), g_disk_particle_alt_end_color __attribute__((sda));
/* How long it fades in, stays and fades out, in frames. */
extern float g_disk_particle_kind_min __attribute__((sda)), g_disk_particle_kind_max __attribute__((sda));
extern float g_disk_particle_duration_min __attribute__((sda)), g_disk_particle_duration_max __attribute__((sda));
extern float g_disk_particle_size_min __attribute__((sda)), g_disk_particle_size_max __attribute__((sda));
extern float g_disk_particle_speed_divisor __attribute__((sda)), g_disk_particle_rise_divisor __attribute__((sda));
extern float g_disk_particle_inherit_scale __attribute__((sda)), g_disk_particle_offset_z __attribute__((sda));
extern int GetCollHitMaterial(void), func_001163B0(void); /* rand */
extern Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
                                  int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* Throws count puffs out from a flat ring around a position, turned like a moby. They slow down to a stop, are
   faster near the middle and take over some of the moby's own velocity. Speeds are in units per second. */
void part_emit_disk_particles(Moby *moby, void *position, int count, float speed, float rise, float outer_radius,
                              float inner_radius, float start_size, float end_size)
{
    struct {
        ParticleVector offset, velocity, end_velocity, moby_velocity;
    } frame;
    void *pvars = moby->pvars; /* they start with the velocity */
    int start_color = g_disk_particle_start_color;
    int end_color = g_disk_particle_end_color;
    int particles_left;
    float y, distance, max_speed;
    int in_frames, mid_frames, out_frames;
    Particle *particle;

    if (!GetCollHitMaterial()) {
        start_color = g_disk_particle_alt_start_color;
        end_color = g_disk_particle_alt_end_color;
    }
    if (count > 0) {
        particles_left = count;
        do {
            frame.offset.f[0] = math_fast_sin_or_cos_a(math_random_float_range(-3.1415927f, 3.1415927f))
                                * math_random_float_range(inner_radius, outer_radius);
            /* A second angle and radius, so the offset may be inside inner_radius or outside outer_radius. */
            y = math_fast_sin_or_cos_b(math_random_float_range(-3.1415927f, 3.1415927f));
            y *= math_random_float_range(inner_radius, outer_radius);
            frame.offset.f[1] = y;
            frame.offset.f[2] = 0.0f;
            matrix_mul_vec3(&frame.offset, &frame.offset, moby->rot_rows);
            distance = FastVecLength(&frame.offset);
            max_speed = speed * ((outer_radius - distance) * (1.0f / 60.0f)) / outer_radius;
            vec_scale_to_length(&frame.velocity, &frame.offset,
                                math_random_float_range(max_speed / g_disk_particle_speed_divisor, max_speed));
            frame.moby_velocity.q = *(ParticleQuad *)pvars;
            frame.moby_velocity.f[2] *= g_disk_particle_inherit_scale;
            FastVecAdd(&frame.velocity, &frame.velocity, &frame.moby_velocity);
            frame.velocity.f[2] += math_random_float_range(rise / g_disk_particle_rise_divisor, rise) * (1.0f / 60.0f);
            /* KEPT: qzero_nc, so that the addresses in the frame are made again for the call. */
            qzero_nc(&frame.end_velocity);
            FastVecAdd(&frame.offset, &frame.offset, position);
            frame.offset.f[2] += g_disk_particle_offset_z;
            /* part_spawn_trail takes the sizes from here. */
            frame.velocity.f[3] = start_size;
            frame.end_velocity.f[3] = end_size;
            in_frames = FloatToInt(math_random_float_range(g_disk_particle_kind_min, g_disk_particle_kind_max));
            mid_frames = FloatToInt(math_random_float_range(g_disk_particle_duration_min,
                                                            g_disk_particle_duration_max));
            out_frames = FloatToInt(math_random_float_range(g_disk_particle_size_min, g_disk_particle_size_max));
            particle = part_spawn_trail(&frame.offset, &frame.velocity, &frame.end_velocity, start_color, end_color,
                                        in_frames, mid_frames, out_frames, -1);
            if (particle && (func_001163B0() & 1)) {
                particle->blend = PARTICLE_ADDS;
            }
        } while (--particles_left != 0);
    }
}
