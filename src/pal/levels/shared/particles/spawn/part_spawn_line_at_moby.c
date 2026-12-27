#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "structs/moby.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

#include "pvars/lancer.h"
extern char g_particle_texture_table_l00[];
extern Vec4 g_zero_vector_l00 __attribute__((sda));

/* Throws out bright particles in a short line from an object's position (PAL: 50 Hz timings). */
void part_spawn_line_at_moby_pal(Moby *moby) {
    float a[3];
    float b[3];
    float c[3];
    float d[3];
    char *definitions;
    int n;
    Particle *particle;
    LancerVars *vars;
    float big;
    int i;

    vars = moby->pvars;
    { float *p = (float *)vars->values_14;
    a[0] = p[0];
    a[1] = p[1];
    a[2] = p[2]; }
    a[3] = 0.0f;
    FastVecScale(b, moby->rot_rows[1], -0.1f);
    FastVecAdd(a, a, b);
    FastVecScale(c, moby->rot_rows[2], 0.15f);
    FastVecAdd(a, a, c);
    FastVecScale(c, moby->rot_rows[2], -PER_SEC(2));
    definitions = g_particle_texture_table_l00;
    for (i = 8; i >= 0; i--) {
        d[0] = a[0] + math_random_signed_float_range(0.0f, 0.1f);
        d[1] = a[1] + math_random_signed_float_range(0.0f, 0.1f);
        d[2] = a[2] + math_random_signed_float_range(0.0f, 0.1f);
        n = math_random_int_below(0xFF);
        big = 42000.0f;
        part_spawn_gravity_fade(d, &g_zero_vector_l00, 3, 0x808080, n, 0x7F, 0x7F, big, big, 0.0f, 1);
        big = 273000.0f;
        particle = part_spawn_gravity_fade(a, &g_zero_vector_l00, 3, 0x406080, n, 0x10, 0x10, big, big, 0.0f, 1);
        if (particle != 0)
            particle->texture = *(unsigned char *)(*(unsigned *)(definitions + 0xD4));
        FastVecAdd(a, a, c);
    }
}
