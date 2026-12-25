/* KEPT: built with the qcopy options (config/cflags.txt), for retail's 16-byte copies. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword q;
    float f[4];
} Vector4;
/* The WorldQuad of structs/world_quad.h, with corners that can be copied whole. */
typedef struct {
    Vector4 corners[4];
    unsigned int colors[4];
    float uv[8];
    unsigned long clamp, tex0, tex1, alpha;
} SparkQuad;

/* The moby's own data, as far as this function reads it. */
typedef struct {
    u8 unk_00[0x60];
    /* 0x60 */ f32 spark_scale;
} SparkVars;

#define SPARK_TEXTURE 23
#define SMOOTH 0xFF9000000260UL /* TEX1: bilinear filtering (documented, GS User's Manual) */
#define ADDS 0x8000000048UL /* ALPHA: makes what is behind it brighter (the same) */
/* The two ways the inner quad is drawn, at random: with 1 it mixes with what is behind it, with 2 it adds to it. */
#define ALPHA_MODE(mode) (((unsigned long)(mode) << 2) | 0x8000000040UL)

extern int func_001163B0(void); /* rand */
extern unsigned long GetEffectTextureDescriptor(int texture);
extern void draw_world_quad(void *quad, void *matrix, int flags);
extern void gfx_init_square_packet(void *quad);
extern Vector4 g_hero_l11_position; /* the position of the camera (assumed) */
extern unsigned int g_spark_beam_color_a __attribute__((sda));
extern unsigned int g_spark_beam_color_b __attribute__((sda));

/* Draws one spark: two quads that face the camera, a bright one and a wide faint one, from start to a random point 0.25
   to 0.65 away. They get narrower to the end, and the outer one gets clear there. */
void part_spawn_random_spark_beam(Moby *moby, Vector4 *start)
{
    SparkQuad inner, outer;
    Vector4 basis[4], end, inner_edge, outer_edge;
    SparkVars *vars = moby->pvars;
    float width;
    unsigned long alpha;

    end.f[0] = math_random_float_range(-1, 1);
    end.f[1] = math_random_float_range(-1, 1);
    end.f[2] = math_random_float_range(-1, 1);
    vec_scale_to_length(&end, &end, math_random_float_range(0.25f, 0.65f));
    FastVecAdd(&end, start, &end);

    inner.tex0 = GetEffectTextureDescriptor(SPARK_TEXTURE);
    inner.tex1 = SMOOTH;
    inner.clamp = 0;
    alpha = ALPHA_MODE(func_001163B0() % 2 + 1);
    inner.colors[0] = inner.colors[1] = g_spark_beam_color_a;
    inner.colors[2] = inner.colors[3] = g_spark_beam_color_a;
    inner.alpha = alpha;
    outer.tex0 = GetEffectTextureDescriptor(SPARK_TEXTURE);
    inner_edge.q = 0;
    outer_edge.q = 0;
    outer.tex1 = SMOOTH;
    outer.alpha = ADDS;
    outer.clamp = 0;
    outer.colors[0] = outer.colors[1] = g_spark_beam_color_b;
    outer.colors[2] = outer.colors[3] = g_spark_beam_color_b & 0xFFFFFF;
    inner_edge.f[3] = 1;
    outer_edge.f[3] = 1;
    width = math_random_float_range(0.1f, 0.2f);
    inner_edge.f[2] = width;
    outer_edge.f[2] = width + width;
    inner_edge.f[2] *= vars->spark_scale;
    outer_edge.f[2] *= vars->spark_scale;
    gfx_init_square_packet(&inner);
    gfx_init_square_packet(&outer);

    /* Half of the sparks have the picture the other way round. */
    if (func_001163B0() & 1) {
        inner.uv[0] = 0;
        inner.uv[1] = 0;
        inner.uv[2] = 0;
        inner.uv[3] = 1;
        inner.uv[4] = 1;
        inner.uv[5] = 0;
        inner.uv[6] = 1;
        inner.uv[7] = 1;
        outer.uv[0] = 0;
        outer.uv[1] = 0;
        outer.uv[2] = 0;
        outer.uv[3] = 1;
        outer.uv[4] = 1;
        outer.uv[5] = 0;
        outer.uv[6] = 1;
        outer.uv[7] = 1;
    } else {
        inner.uv[0] = 0;
        inner.uv[1] = 1;
        inner.uv[2] = 0;
        inner.uv[3] = 0;
        inner.uv[4] = 1;
        inner.uv[5] = 1;
        inner.uv[6] = 1;
        inner.uv[7] = 0;
        outer.uv[0] = 0;
        outer.uv[1] = 1;
        outer.uv[2] = 0;
        outer.uv[3] = 0;
        outer.uv[4] = 1;
        outer.uv[5] = 1;
        outer.uv[6] = 1;
        outer.uv[7] = 0;
    }

    /* The basis: along the spark, towards the camera, and across the two. */
    FastVecSub(&basis[0], &end, start);
    vec_scale_to_length(&basis[0], &basis[0], 1);
    FastVecSub(&basis[1], &g_hero_l11_position, start);
    FastVecCross(&basis[2], &basis[1], &basis[0]);
    vec_scale_to_length(&basis[2], &basis[2], 1);
    FastVecCross(&basis[1], &basis[0], &basis[2]);

    /* The corners at the start. */
    basis[3].q = start->q;
    inner.corners[0].q = inner_edge.q;
    outer.corners[0].q = outer_edge.q;
    FastVecScale(&inner.corners[1], &inner, -1);
    FastVecScale(&outer.corners[1], &outer, -1);
    transform_vector(&inner, &inner, basis);
    transform_vector(&inner.corners[1], &inner.corners[1], basis);
    transform_vector(&outer, &outer, basis);
    transform_vector(&outer.corners[1], &outer.corners[1], basis);

    /* The corners at the end. */
    basis[3].q = end.q;
    inner_edge.f[2] *= 0.15f;
    outer_edge.f[2] = inner_edge.f[2] + inner_edge.f[2];
    inner.corners[2].q = inner_edge.q;
    outer.corners[2].q = outer_edge.q;
    FastVecScale(&inner.corners[3], &inner.corners[2], -1);
    FastVecScale(&outer.corners[3], &outer.corners[2], -1);
    transform_vector(&inner.corners[2], &inner.corners[2], basis);
    transform_vector(&inner.corners[3], &inner.corners[3], basis);
    transform_vector(&outer.corners[2], &outer.corners[2], basis);
    transform_vector(&outer.corners[3], &outer.corners[3], basis);
    draw_world_quad(&inner, 0, 0);
    draw_world_quad(&outer, 0, 0);
}
