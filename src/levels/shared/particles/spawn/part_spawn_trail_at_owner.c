/* KEPT: built with -frac2-zero-ti-por and -G8 (config/cflags.txt), for how retail clears a vector and reads the
   colours. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Quad;

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x20];
    /* 0x20 */ f32 beam_points[4][4];
    /* 0x60 */ f32 beam_u_offset;
} TrailVars;

extern int g_owner_trail_tint_class_2906 __attribute__((sda));
extern int g_owner_trail_tint_other __attribute__((sda));
extern void part_draw_glow_quad(void *position, int color);
extern void DrawTaperedBeam(void *start, void *points, int color, int count, float u_offset, float u_step);

/* Draws a small glow at a place 0.3 behind the moby's own, and a beam from there along its four points. The colour
   depends on the moby's class. */
void part_spawn_trail_at_owner(Moby *moby)
{
    Quad place;
    TrailVars *vars;
    int color;

    place.q = 0;
    place.f[0] = -0.3f;
    place.f[3] = 1.0f;
    vars = moby->pvars;
    matrix_mul_vec3(&place, &place, moby->rot_rows);
    FastVecAdd(&place, &place, moby->position);
    if (moby->oclass == 0xB5A /* moby class 2906 */) {
        color = g_owner_trail_tint_class_2906;
    } else {
        color = g_owner_trail_tint_other;
    }
    part_draw_glow_quad(&place, color);
    DrawTaperedBeam(&place, vars->beam_points, color, 4, vars->beam_u_offset, 0.25f);
}
