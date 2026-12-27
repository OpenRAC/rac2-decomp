#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "vector_math.h"
#include "structs/world_quad.h"
/* gfx_l04_draw_billboard_sprite (740 bytes, 6 places): builds a textured quad packet (corner vertices,
 * UVs and colours). Own unit: -O2 -G0 -ffunction-sections -frac2-sched-clear-holds-store
 * (config/cflags.txt). The corners are stored in plain order, c0.y..c3.w. In retail the
 * quadword clear issued in a sched1 cycle takes that cycle's store slot, so the h stores reach
 * the packet ahead of c1.w; the switch models that (docs/build/compiler-notes.md). Owner
 * standard of 12 November 2026; forced on for every USA v1.01 unit it changes 5 functions.
 */
#include "structs/hero.h"
#include "structs/vector.h"

extern CameraSystem g_camera_l04;
/* Draws a flat glowing sprite that faces the camera at a position. It can be turned by an angle and squashed. */
void gfx_l04_draw_billboard_sprite(VecQuad *position, int texture, int color, int flags, float scale, float size, float angle, float skew)
{
    WorldQuad packet;
    float tmp[2];
    float transform[4][4] __attribute__((aligned(16)));
    /* scratch type shared with gfx_draw_screen_quad, allowed by owner ruling */
    struct { float angles[4]; float rotation[3][4]; } scratch;
    Vec4 corners[4];
    float cos_angle, sin_angle;
    float *out;
    u8 *u_ptr;
    int i;
    gfx_init_quad_packet_state(&packet, texture, flags, 128);
    packet.clamp = GS_CLAMP_EDGE;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = color;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 0; packet.uv[1][1] = 1;
    packet.uv[2][0] = 1; packet.uv[2][1] = 0; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    cos_angle = FastCos(angle);
    sin_angle = FastSin(angle);
    {
        int k;
        u8 *v_ptr = &packet.uv[0][1];
        for (u_ptr = packet.uv, k = 3; k >= 0; k--, u_ptr += 8, v_ptr += 8) {
            tmp[0] = *(float *)u_ptr - 0.5f;
            tmp[1] = *(float *)v_ptr - 0.5f;
            *(float *)u_ptr = tmp[0] * cos_angle - tmp[1] * sin_angle;
            *(float *)v_ptr = tmp[0] * sin_angle + tmp[1] * cos_angle;
            *(float *)u_ptr += 0.5f;
            *(float *)v_ptr += 0.5f;
        }
    }
    qcopy(transform[3], position);
    FastVecSub(transform[0], g_camera_l04.pos, transform[3]);
    vec_scale_to_length(transform[0], transform[0], 1.0f);
    FastVecCross(transform[1], transform[0], g_hero.gravity_dir);
    vec_scale_to_length(transform[1], transform[1], 1.0f);
    FastVecCross(transform[2], transform[1], transform[0]);
    FastVecScale(scratch.angles, transform[0], size);
    FastVecAdd(transform[3], transform[3], scratch.angles);
    corners[0].q = 0; corners[1].q = 0; corners[2].q = 0; corners[3].q = 0;
    corners[0].f[1] = -1; corners[0].f[2] = 1 - skew * 0.3f; corners[0].f[3] = 1;
    corners[1].f[1] = -1; corners[1].f[2] = -(1 - skew * 0.3f); corners[1].f[3] = 1;
    corners[2].f[1] = 1; corners[2].f[2] = 1 - skew * 0.3f; corners[2].f[3] = 1;
    corners[3].f[1] = 1; corners[3].f[2] = -(1 - skew * 0.3f); corners[3].f[3] = 1;
    for (i = 0; i < 4; i++) {
        out = packet.corners[i];
        FastVecScale(out, corners[i].f, scale);
        transform_vector(out, out, transform);
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_ALWAYS);
    draw_world_quad(&packet, 0, 0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
