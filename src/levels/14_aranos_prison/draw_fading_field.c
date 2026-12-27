#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/render.h"

extern void DrawFadingField(Moby *self);
extern void gfx_calc_wobble_quad_corner(void *, void *, int, void *, void *, void *, int, int);

/* The level's entity array, read as a bare symbol (lui/lw) as in the level's other units. */
extern CameraSystem g_camera_l14;
/* sda keeps the 64-byte corner table one `la` macro at -G8. */
extern float g_billboard_corners_l14[4][4] __attribute__((sda));
extern float g_flash_spread __attribute__((sda));
extern float g_spark_offset_scale __attribute__((sda));

/* A field that cycles off (1) -> rising (2) -> on (3) -> falling (4) -> off. Rising and
   falling run the same emitter, colour fade and draw (written out in both cases; the compiler
   cross-jumps the copies into one tail, as in retail); the on state can pass a request on to
   the linked entity when that is another field (class 0xAFE). */
/* Draws the field: a quad of four corners scaled by the fade, then an 8 x 8 grid of cells. */
void DrawFadingField(Moby *self) {
    WorldQuad packet __attribute__((aligned(16)));
    float forward[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float center[4] __attribute__((aligned(16)));
    float corners[4][4] __attribute__((aligned(16)));
    float column_edge[4] __attribute__((aligned(16)));
    float row_edge[4] __attribute__((aligned(16)));
    float depth_offset[4] __attribute__((aligned(16)));
    int i, row, column;

    qcopy(center, self->position);
    FastVecSub(forward, g_camera_l14.pos, center);
    vec_scale_to_length(forward, forward, 1.0f);
    FastVecCross(side, forward, g_hero.gravity_dir);
    vec_scale_to_length(side, side, 1.0f);
    FastVecCross(up, side, forward);
    FastVecScale(depth_offset, forward, g_spark_offset_scale);
    FastVecAdd(center, center, depth_offset);
    for (i = 0; i < 4; i++) {
        FastVecScale(packet.corners[i], g_billboard_corners_l14[i], g_flash_spread * moby_get_state_progress(self));
        /* The four vectors starting at this one are adjacent on the stack and are read as one
           matrix. */
        transform_vector(packet.corners[i], packet.corners[i], forward);
        qcopy(corners[i], packet.corners[i]);
    }
    gfx_init_quad_packet_state(&packet, 0x3C, 1, 0x80);
    packet.alpha = 0x800000004AULL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = 0x80808080;
    packet.uv[0][0] = 0;
    packet.uv[0][1] = 0;
    packet.uv[1][0] = 0;
    packet.uv[1][1] = 1;
    packet.uv[2][0] = 1;
    packet.uv[2][1] = 0;
    packet.uv[3][0] = 1;
    packet.uv[3][1] = 1;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_ALWAYS);
    draw_world_quad(&packet, 0, 0);
    gfx_init_quad_packet_state(&packet, -1, 2, 0x80);
    packet.alpha = 0x8000000054ULL;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    FastVecSub(column_edge, corners[2], corners[0]);
    FastVecSub(row_edge, corners[1], corners[0]);
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 8; column++) {
            gfx_calc_wobble_quad_corner(self, &packet, 0, corners, column_edge, row_edge, row, column);
            gfx_calc_wobble_quad_corner(self, &packet, 1, corners, column_edge, row_edge, row, column + 1);
            gfx_calc_wobble_quad_corner(self, &packet, 2, corners, column_edge, row_edge, row + 1, column);
            gfx_calc_wobble_quad_corner(self, &packet, 3, corners, column_edge, row_edge, row + 1, column + 1);
            draw_world_quad(&packet, 0, 0);
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
