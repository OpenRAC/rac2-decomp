#include "common.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;

extern void endako_boss_remove_target(u8 *, int);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);
extern Vector g_endako_marker_quad_verts[4] __attribute__((sda));
extern float g_endako_marker_quad_uvs[8] __attribute__((sda));
extern float g_endako_marker_quad_uv_v[] MACRO_ADDR;
extern int g_endako_marker_colors[2] __attribute__((sda));
extern float g_endako_marker_scale __attribute__((sda));
extern u8 g_camera_pose_buffer[];

/* Removes inactive targets and draws a textured quad at each remaining target. */
void endako_boss_draw_target_markers(Moby *moby) {
    struct { Vector a, b, c, pos; } frame;
    /* The initializer writes four 64-bit state words at +0x70..+0x88. */
    struct { Vector v[4]; int color[4]; float uv[4][2]; long state[4]; } packet;
    EndakoBossVars *vars = moby->pvars;
    int i, j, k;
    float scale;

    for (i = 0; i < vars->unk_3BC; i++) {
        Moby *target = *(u8 **)((u8 *)vars + 0x340 + i * 4);
        if (!target || target->oclass != 0xA72 /* moby class 2674 */ || target->state == MOBY_FREE || target->state == MOBY_DELETED)
            endako_boss_remove_target(moby, i);
    }
    if (vars->unk_3BC == 0)
        return;
    gfx_init_quad_packet_state(&packet, 5, 1, 0x80);
    for (j = 0; j < 4; j++) {
        qcopy(&packet.v[j], &g_endako_marker_quad_verts[j]);
        packet.color[j] = g_endako_marker_colors[j >> 1];
        packet.uv[j][0] = g_endako_marker_quad_uvs[j * 2];
        packet.uv[j][1] = g_endako_marker_quad_uv_v[j * 2];
    }
    scale = g_endako_marker_scale * 0.01666666753590107f;
    for (k = 0; k < vars->unk_3BC; k++) {
        Moby *target = *(u8 **)((u8 *)vars + 0x340 + k * 4);
        u8 *target_vars = target->pvars;
        qcopy(&frame.pos, target->position);
        frame.pos.f[3] = 1.0f;
        FastVecSub(&frame.a, g_camera_pose_buffer, &frame.pos);
        vec_scale_to_length(&frame.b, target_vars, (float)*(s16 *)(target_vars + 0x12) * scale);
        FastVecCross(&frame.c, &frame.b, &frame.a);
        vec_scale_to_length(&frame.c, &frame.c, 1.0f);
        FastVecCross(&frame.a, &frame.b, &frame.c);
        draw_world_quad(&packet, &frame.a, 0);
    }
}
