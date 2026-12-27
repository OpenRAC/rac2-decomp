#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "structs/moby.h"
#include "game/particles.h"

#include "pvars/lancer.h"

extern u8 *g_particle_texture_table_l00[]; /* the pictures of each PARTICLE_* type */
extern Vec4 g_zero_vector_l00 __attribute__((sda));

/* Throws out bright particles in a short line from an object's position (PAL: 50 Hz timings). */
void part_spawn_line_at_moby_pal(Moby *moby) {
    float origin[3];
    float back_offset[3];
    float up_step[3];
    float point[3];
    char *definitions;
    int spin_speed;
    Particle *particle;
    LancerVars *vars;
    float big;
    int i;

    vars = moby->pvars;
    {
        float *start = vars->values_14;

        origin[0] = start[0];
        origin[1] = start[1];
        origin[2] = start[2];
    }
    origin[3] = 0.0f;
    FastVecScale(back_offset, moby->rot_rows[1], -0.1f);
    FastVecAdd(origin, origin, back_offset);
    FastVecScale(up_step, moby->rot_rows[2], 0.15f);
    FastVecAdd(origin, origin, up_step);
    FastVecScale(up_step, moby->rot_rows[2], -PER_SEC(2));
    definitions = g_particle_texture_table_l00;
    for (i = 8; i >= 0; i--) {
        point[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        spin_speed = math_random_int_below(0xFF);
        big = 42000.0f;
        part_spawn_gravity_fade(point, &g_zero_vector_l00, 3, 0x808080, spin_speed, 0x7F, 0x7F, big, big, 0.0f, 1);
        big = 273000.0f;
        particle = part_spawn_gravity_fade(origin, &g_zero_vector_l00, 3, 0x406080, spin_speed, 0x10, 0x10, big, big, 0.0f, 1);
        if (particle != 0)
            particle->texture = *(unsigned char *)(*(unsigned *)(definitions + 0xD4));
        FastVecAdd(origin, origin, up_step);
    }
}
