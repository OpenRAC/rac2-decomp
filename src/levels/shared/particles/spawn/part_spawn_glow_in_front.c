/* KEPT: built with -frac2-zero-ti-por (config/cflags.txt), for how retail clears a vector. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Quad;

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ f32 beam_points[4][4];
    u8 unk_50[0x14];
    /* 0x64 */ f32 beam_u_offset;
} GlowVars;

#define ORANGE 0x103080

extern void part_draw_glow_quad(void *position, int color);
extern void DrawTaperedBeam(void *start, void *points, int color, int count, float u_offset, float u_step);

/* Draws a small glow at a place 0.3 behind the moby's own, and a beam from there along its four points. */
void part_spawn_glow_in_front(Moby *moby)
{
    Quad place;
    GlowVars *vars = moby->pvars;

    place.q = 0;
    place.f[0] = -0.3f;
    place.f[3] = 1.0f;
    matrix_mul_vec3(&place, &place, moby->rot_rows);
    FastVecAdd(&place, &place, moby->position);
    part_draw_glow_quad(&place, ORANGE);
    DrawTaperedBeam(&place, vars->beam_points, ORANGE, 4, vars->beam_u_offset, 0.25f);
}
