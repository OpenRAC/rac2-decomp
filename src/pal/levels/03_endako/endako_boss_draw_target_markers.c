#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "structs/vector.h"
extern void endako_boss_remove_target(u8 *, int);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);
extern Vec4 g_endako_marker_quad_verts[4] __attribute__((sda));
extern float g_endako_marker_quad_uvs[8] __attribute__((sda));
extern float g_endako_marker_quad_uv_v[] MACRO_ADDR;
extern int g_endako_marker_colors[2] __attribute__((sda));
extern float g_endako_marker_scale __attribute__((sda));
extern u8 g_camera_pose_buffer[];

/* Removes inactive targets and draws a textured quad at each remaining target. */
void endako_boss_draw_target_markers_pal(Moby *self) {
    struct { Vec4 a, b, c, pos; } frame;
    /* The initializer writes four 64-bit state words at +0x70..+0x88. */
    struct { Vec4 v[4]; int color[4]; float uv[4][2]; long state[4]; } packet;
    EndakoBossVars *st = self->pvars;
    int i, j, k;
    float scale;

    for (i = 0; i < st->shot_count; i++) {
        Moby *obj = *(u8 **)((u8 *)st + 0x340 + i * 4);
        if (!obj || obj->oclass != 0xA72 || obj->state == 0xFE || obj->state == 0xFD)
            endako_boss_remove_target(self, i);
    }
    if (st->shot_count == 0)
        return;
    gfx_init_quad_packet_state(&packet, 5, 1, 0x80);
    for (j = 0; j < 4; j++) {
        qcopy(&packet.v[j], &g_endako_marker_quad_verts[j]);
        packet.color[j] = g_endako_marker_colors[j >> 1];
        packet.uv[j][0] = g_endako_marker_quad_uvs[j * 2];
        packet.uv[j][1] = g_endako_marker_quad_uv_v[j * 2];
    }
    scale = g_endako_marker_scale * 0.020000001f;
    for (k = 0; k < st->shot_count; k++) {
        Moby *obj = *(u8 **)((u8 *)st + 0x340 + k * 4);
        u8 *data = obj->pvars;
        qcopy(&frame.pos, obj->position);
        frame.pos.f[3] = 1.0f;
        FastVecSub(&frame.a, g_camera_pose_buffer, &frame.pos);
        vec_scale_to_length(&frame.b, data, (float)*(s16 *)(data + 0x12) * scale);
        FastVecCross(&frame.c, &frame.b, &frame.a);
        vec_scale_to_length(&frame.c, &frame.c, 1.0f);
        FastVecCross(&frame.a, &frame.b, &frame.c);
        draw_world_quad(&packet, &frame.a, 0);
    }
}
