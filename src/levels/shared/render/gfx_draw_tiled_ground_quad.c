#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    Vec4 vertex[4];
    unsigned int color[4];
    float uv[4][2];
    long f70, f78, f80, flags;
    Vec4 extra;
} DrawPacket;
typedef struct { Vec4 row[3], position; } DrawFrame;

extern float g_ground_quad_offset_scale __attribute__((sda));
extern float g_ground_quad_vertex_scale __attribute__((sda));
extern int g_ground_quad_texture __attribute__((sda));
extern Vec4 g_ground_quad_vertices[4];
extern char g_camera_l05_position[];
extern void VU1_addGSregister(int, unsigned long);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, int, int);

/* Draws a flat tiled textured quad facing the camera at the object's position. */
void gfx_draw_tiled_ground_quad(Moby *object)
{
    Vec4 position, offset;
    DrawPacket packet;
    DrawFrame frame;
    int i;

    VU1_addGSregister(0x47, 0x53001UL);
    {
        float x = object->position[0], y = object->position[1], z = object->position[2];
        position.f[2] = z;
        position.f[0] = x;
        position.f[1] = y;
    }
    position.f[3] = 1.0f;
    FastVecScale(&offset, object->rot_rows, g_ground_quad_offset_scale);
    FastVecAdd(&position, &position, &offset);
    gfx_init_quad_packet_state(&packet, g_ground_quad_texture, 2, 0x80);
    packet.extra.q = 0;
    packet.color[3] = 0x80808080;
    packet.color[2] = 0x80808080;
    packet.color[1] = 0x80808080;
    packet.color[0] = 0x80808080;
    packet.uv[1][1] = 5.0f;
    packet.uv[2][0] = 5.0f;
    packet.uv[3][0] = 5.0f;
    packet.uv[3][1] = 5.0f;
    packet.uv[0][0] = 0;
    packet.uv[0][1] = 0;
    packet.uv[1][0] = 0;
    packet.uv[2][1] = 0;
    packet.extra.f[2] = 1.0f;
    packet.extra.f[3] = 1.0f;
    qcopy(&frame.position, &position);
    FastVecSub(frame.row, g_camera_l05_position, &frame.position);
    vec_scale_to_length(frame.row, frame.row, 1.0f);
    FastVecCross(&frame.row[1], frame.row, &packet.extra);
    vec_scale_to_length(&frame.row[1], &frame.row[1], 1.0f);
    FastVecCross(&frame.row[2], &frame.row[1], frame.row);
    for (i = 0; i < 4; i++) {
        FastVecScale(&packet.vertex[i], &g_ground_quad_vertices[i], g_ground_quad_vertex_scale);
        transform_vector(&packet.vertex[i], &packet.vertex[i], &frame);
    }
    draw_world_quad(&packet, 0, 0);
}
