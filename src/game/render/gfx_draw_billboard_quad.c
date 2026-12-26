#include "common.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

typedef struct { WorldQuad packet; Vec4 basis[3]; Vec4 position; Vec4 euler; Vec4 rotation[3]; } DrawFrame;
extern void gfx_init_quad_packet_state(WorldQuad *, s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecCross(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void FastVecScale(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(WorldQuad *, s32, s32);
extern u8 g_camera_eye_state[];
extern f32 g_billboard_quad_corners[][4];

/* Draws a camera-facing textured square at a position, with size, offset and an optional spin. */
void gfx_draw_billboard_quad(void *position, s32 texture, u32 color, s32 kind,
                   f32 scale, f32 offset, f32 angle)
{
    DrawFrame frame;
    s32 i;
    gfx_init_quad_packet_state(&frame.packet, texture, kind, 0x80);
    frame.packet.colors[3] = color;
    frame.packet.colors[2] = color;
    frame.packet.colors[1] = color;
    frame.packet.colors[0] = color;
    frame.packet.uv[0][0] = 0.0f;
    frame.packet.uv[0][1] = 0.0f;
    frame.packet.uv[1][0] = 0.0f;
    frame.packet.uv[1][1] = 1.0f;
    frame.packet.uv[2][0] = 1.0f;
    frame.packet.uv[2][1] = 0.0f;
    frame.packet.uv[3][0] = 1.0f;
    frame.packet.uv[3][1] = 1.0f;
    qcopy(&frame.position, position);
    FastVecSub(frame.basis, g_camera_eye_state, &frame.position);
    vec_scale_to_length(frame.basis, frame.basis, 1.0f);
    FastVecCross(&frame.basis[1], frame.basis, g_hero.gravity_dir);
    vec_scale_to_length(&frame.basis[1], &frame.basis[1], 1.0f);
    FastVecCross(&frame.basis[2], &frame.basis[1], frame.basis);
    if (angle != 0.0f) {
        frame.euler.q = 0;
        frame.euler.f[0] = angle;
        euler_rotation_basis(frame.rotation, &frame.euler);
        multiply_matrix3x3(frame.basis, frame.basis, frame.rotation);
    }
    FastVecScale(&frame.euler, frame.basis, offset);
    FastVecAdd(&frame.position, &frame.position, &frame.euler);
    for (i = 3; i >= 0; i--) {
        s32 row = 3 - i;
        FastVecScale(((float *)frame.packet.corners[0]) + row * 4, g_billboard_quad_corners[row], scale);
        transform_vector(((float *)frame.packet.corners[0]) + row * 4, ((float *)frame.packet.corners[0]) + row * 4, frame.basis);
    }
    draw_world_quad(&frame.packet, 0, 0);
}
