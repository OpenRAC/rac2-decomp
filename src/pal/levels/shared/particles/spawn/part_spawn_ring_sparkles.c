#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern char g_camera_eye[];

/* Throws 30 sparkles in a ring around the object and winds its angle on (PAL). */
void part_spawn_ring_sparkles_pal(Moby *moby) {
    float point[4];
    char *ring;
    int color;
    int white;
    int i;
    float full_alpha;

    full_alpha = 128.0f;
    white = 0x808080;
    ring = moby->pvars;
    fast_vec_dist(moby->position, g_camera_eye);
    for (i = 29; i >= 0; i--) {
        float angle = math_random_angle();
        point[0] = 0.0f;
        point[1] = FastSin(angle);
        point[2] = -FastCos(angle);
        matrix_mul_vec3(point, point, moby->rot_rows[0]);
        FastVecAdd(point, point, moby->position);
        gfx_draw_billboard_quad(point, 0x13, (FloatToInt(full_alpha) << 24) | white, 1, 0.25f, 0.1f, math_random_angle());
        {
            float half = 0.5f;
            int alpha = FloatToInt(full_alpha * half);
            color = FLD(ring, int, 8);
            color &= PARTICLE_RGB;
            color |= alpha << 24;
            gfx_draw_billboard_quad(point, 0x13, color, 1, half, 0.1f, math_random_angle());
        }
    }
    FLD(ring, float, 4) = PAL_SPEED(DEG_PER_SEC(460));
    FLD(ring, float, 0) = FastAddRotations(FLD(ring, float, 0), PAL_SPEED(DEG_PER_SEC(460)));
    FastCos(FLD(ring, float, 0));
}
