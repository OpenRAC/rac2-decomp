#include "structs/moby.h"
#include "vector_math.h"

/* KEPT: two names for each table, because retail reads its first word through the small-data pointer and the others at
   a full address. g_burst_float_table comes right after the four sizes,
   but is an object of its own: "sizes + 4" does
   not give the same bytes. */
extern unsigned int g_burst_color_pair_table[] __attribute__((sda));
extern unsigned int D_L00_001B0A50_gp[] SDATA(D_L00_001B0A50); /* g_burst_color_pair_table */
extern float g_burst_size_scale_table[] __attribute__((sda));
extern float D_L00_001B0A70_gp[] SDATA(D_L00_001B0A70); /* g_burst_size_scale_table */
extern float g_burst_float_table[] __attribute__((sda));
extern float D_L00_001B0A80_gp[] SDATA(D_L00_001B0A80); /* g_burst_float_table: where it is on the moby */

/* The textures of the sprites. */
#define TEXTURE_OUTER 49
#define TEXTURE_INNER 11

extern void gfx_draw_billboard_quad(void *position, int texture, unsigned int color, int kind, float scale,
                                    float offset, float angle);

/* Draws a flickering glow at a fixed place on a moby: four sprites, each with a random angle and a random mix of two
   colours. */
void part_emit_colored_burst(Moby *moby)
{
    float position[4];
    float *vars = moby->pvars; /* the first one is the size */

    matrix_mul_vec3(position, D_L00_001B0A80_gp, moby->rot_rows[0]);
    FastVecAdd(position, position, moby->position);
    {
        unsigned int color = FastTweenColor(D_L00_001B0A50_gp[0], g_burst_color_pair_table[1],
                                            math_random_float_range(0.0f, 1.0f));
        float size = D_L00_001B0A70_gp[0] * vars[0];

        gfx_draw_billboard_quad(position, TEXTURE_OUTER, color, 1, size, 0.0f, math_random_angle());
    }
    {
        unsigned int color = FastTweenColor(g_burst_color_pair_table[2], g_burst_color_pair_table[3],
                                            math_random_float_range(0.0f, 1.0f));
        float size = g_burst_size_scale_table[1] * vars[0];

        gfx_draw_billboard_quad(position, TEXTURE_OUTER, color, 1, size, 0.0f, math_random_angle());
    }
    {
        unsigned int color = FastTweenColor(g_burst_color_pair_table[4], g_burst_color_pair_table[5],
                                            math_random_float_range(0.0f, 1.0f));
        float size = g_burst_size_scale_table[2] * vars[0];

        gfx_draw_billboard_quad(position, TEXTURE_INNER, color, 1, size, 0.0f, math_random_angle());
    }
    {
        /* It uses colour 5 a second time. */
        unsigned int color = FastTweenColor(g_burst_color_pair_table[5], g_burst_color_pair_table[6],
                                            math_random_float_range(0.0f, 1.0f));
        float size = g_burst_size_scale_table[3] * vars[0];

        gfx_draw_billboard_quad(position, TEXTURE_INNER, color, 1, size, 0.0f, math_random_angle());
    }
}
