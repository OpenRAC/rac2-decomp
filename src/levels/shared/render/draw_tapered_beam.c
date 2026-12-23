#include "names.h"
/* func_L00_002EC970 (DrawTaperedBeam): draws two beams of quads, an inner and an outer one, along a
 * path of points, narrowing by 0.75 per segment. A unit of its own for -frac2-zero-ti-por.
 *
 * Two source details decide the four spill slots 0x19C..0x1A8, which gcse's PRE numbers in hash
 * bucket order (bucket = hash % (insn count / 2 | 1)):
 * - the parameter is the loop index and `count` keeps its value, so count has a later pseudo;
 * - inside the loop the beams are reached through `b` and `c`, so the copies that shift the
 *   points take them without an extra register copy.
 */
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword bits; float f[4]; } Vector4;
typedef struct {
    Vector4 point[4];
    unsigned int color[4];
    float uv[8];
    unsigned long tag, tex, alpha, test;
} Beam;

extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern float IntToFloat(int);
extern void draw_world_quad(void *, void *, int);
extern char g_camera_l00_position[];

/* Draws a camera-facing beam from `start` through a path of points as two layers of quads: an
   inner one and a fainter outer one 1.5 times as wide. The width shrinks to 0.75 of itself at
   each segment, the texture advances by `u_step` along U per segment, and its V direction is
   flipped at random. */
void DrawTaperedBeam(Vector4 *start, Vector4 *points, unsigned int color, int index, float u_offset, float u_step)
{
    int count = index;
    Vector4 origin;
    Vector4 *origin_ptr = &origin;
    Beam inner_beam, outer_beam;
    Vector4 basis[4], inner_edge, outer_edge;
    float width;

    origin_ptr->bits = start->bits;
    gfx_init_quad_packet_state(&inner_beam, 23, 1, 0x80);
    gfx_init_quad_packet_state(&outer_beam, 23, 1, 0x80);
    inner_edge.bits = 0;
    outer_edge.bits = 0;
    inner_beam.color[0] = inner_beam.color[1] = color | 0x7F000000;
    outer_beam.color[0] = outer_beam.color[1] = color | 0x3F000000;
    inner_edge.f[3] = 1;
    outer_edge.f[3] = 1;
    width = math_random_float_range(0.2f, 0.45f);
    inner_edge.f[2] = width;
    outer_edge.f[2] = width * 1.5f;
    if (!(func_001163B0() & 1)) {
        inner_beam.uv[0] = u_offset; inner_beam.uv[1] = 0; inner_beam.uv[2] = u_offset; inner_beam.uv[3] = 1;
        inner_beam.uv[4] = u_step + u_offset; inner_beam.uv[5] = 0; inner_beam.uv[6] = u_step + u_offset; inner_beam.uv[7] = 1;
        outer_beam.uv[0] = u_offset; outer_beam.uv[1] = 0; outer_beam.uv[2] = u_offset; outer_beam.uv[3] = 1;
        outer_beam.uv[4] = u_step + u_offset; outer_beam.uv[5] = 0; outer_beam.uv[6] = u_step + u_offset; outer_beam.uv[7] = 1;
    } else {
        inner_beam.uv[0] = u_offset; inner_beam.uv[1] = 1; inner_beam.uv[2] = u_offset; inner_beam.uv[3] = 0;
        inner_beam.uv[4] = u_step + u_offset; inner_beam.uv[5] = 1; inner_beam.uv[6] = u_step + u_offset; inner_beam.uv[7] = 0;
        outer_beam.uv[0] = u_offset; outer_beam.uv[1] = 1; outer_beam.uv[2] = u_offset; outer_beam.uv[3] = 0;
        outer_beam.uv[4] = u_step + u_offset; outer_beam.uv[5] = 1; outer_beam.uv[6] = u_step + u_offset; outer_beam.uv[7] = 0;
    }
    FastVecSub(&basis[0], points, origin_ptr); vec_scale_to_length(&basis[0], &basis[0], 1);
    FastVecSub(&basis[1], g_camera_l00_position, origin_ptr); FastVecCross(&basis[2], &basis[1], &basis[0]);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], &basis[0], &basis[2]);
    qcopy(&basis[3], origin_ptr);
    qcopy(&inner_beam.point[0], &inner_edge); qcopy(&outer_beam.point[0], &outer_edge);
    FastVecScale(&inner_beam.point[1], &inner_beam, -1); FastVecScale(&outer_beam.point[1], &outer_beam, -1);
    transform_vector(&inner_beam, &inner_beam, basis); transform_vector(&inner_beam.point[1], &inner_beam.point[1], basis);
    transform_vector(&outer_beam, &outer_beam, basis); transform_vector(&outer_beam.point[1], &outer_beam.point[1], basis);
    for (index = 0; index < count - 1; index++) {
        float u_start, u_end;
        Vector4 *to = &points[index + 1], *from = &points[index];
        Beam *inner_quad = &inner_beam, *outer_quad = &outer_beam;
        FastVecSub(&basis[0], to, from); vec_scale_to_length(&basis[0], &basis[0], 1);
        FastVecSub(&basis[1], g_camera_l00_position, from); FastVecCross(&basis[2], &basis[1], &basis[0]);
        vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], &basis[0], &basis[2]);
        qcopy(&basis[3], from);
        inner_edge.f[2] *= 0.75f; outer_edge.f[2] = inner_edge.f[2] * 1.5f;
        qcopy(&inner_quad->point[2], &inner_edge); qcopy(&outer_quad->point[2], &outer_edge);
        FastVecScale(&inner_quad->point[3], &inner_quad->point[2], -1);
        FastVecScale(&outer_quad->point[3], &outer_quad->point[2], -1);
        transform_vector(&inner_quad->point[2], &inner_quad->point[2], basis); transform_vector(&inner_quad->point[3], &inner_quad->point[3], basis);
        transform_vector(&outer_quad->point[2], &outer_quad->point[2], basis); transform_vector(&outer_quad->point[3], &outer_quad->point[3], basis);
        inner_beam.color[2] = inner_beam.color[3] = color | 0x7F000000;
        outer_beam.color[2] = outer_beam.color[3] = color | 0x3F000000;
        u_start = u_step * IntToFloat(index + 1);
        u_end = u_start + u_step;
        if (u_start >= 1.0f) { u_start -= 1.0f; u_end -= 1.0f; }
        inner_beam.uv[0] = u_start + u_offset; inner_beam.uv[2] = u_start + u_offset; inner_beam.uv[4] = u_end + u_offset; inner_beam.uv[6] = u_end + u_offset;
        outer_beam.uv[0] = u_start + u_offset; outer_beam.uv[4] = u_end + u_offset;
        outer_beam.uv[2] = u_start + u_offset; outer_beam.uv[6] = u_end + u_offset;
        draw_world_quad(inner_quad, 0, 0); draw_world_quad(outer_quad, 0, 0);
        qcopy(&inner_quad->point[0], &inner_quad->point[2]); qcopy(&inner_quad->point[1], &inner_quad->point[3]);
        qcopy(&outer_quad->point[0], &outer_quad->point[2]); qcopy(&outer_quad->point[1], &outer_quad->point[3]);
    }
    {
        float u_start, u_end;
        qcopy(&basis[3], &points[count - 1]);
        inner_edge.f[2] *= 0.75f; outer_edge.f[2] = inner_edge.f[2] * 1.5f;
        qcopy(&inner_beam.point[2], &inner_edge); qcopy(&outer_beam.point[2], &outer_edge);
        FastVecScale(&inner_beam.point[3], &inner_beam.point[2], -1); FastVecScale(&outer_beam.point[3], &outer_beam.point[2], -1);
        transform_vector(&inner_beam.point[2], &inner_beam.point[2], basis); transform_vector(&inner_beam.point[3], &inner_beam.point[3], basis);
        transform_vector(&outer_beam.point[2], &outer_beam.point[2], basis); transform_vector(&outer_beam.point[3], &outer_beam.point[3], basis);
        outer_beam.color[2] = outer_beam.color[3] = inner_beam.color[2] = inner_beam.color[3] = color;
        u_start = u_step * IntToFloat(index + 1);
        u_end = u_start + u_step;
        if (u_start >= 1.0f) { u_start -= 1.0f; u_end -= 1.0f; }
        inner_beam.uv[0] = u_start + u_offset; inner_beam.uv[2] = u_start + u_offset; inner_beam.uv[4] = u_end + u_offset; inner_beam.uv[6] = u_end + u_offset;
        outer_beam.uv[0] = u_start + u_offset; outer_beam.uv[4] = u_end + u_offset;
        outer_beam.uv[6] = u_end + u_offset; outer_beam.uv[2] = u_start + u_offset;
        draw_world_quad(&inner_beam, 0, 0); draw_world_quad(&outer_beam, 0, 0);
    }
}

