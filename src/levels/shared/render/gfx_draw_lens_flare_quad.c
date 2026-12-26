#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* gfx_draw_billboard_quad_with_uv (src/game/render/gfx_draw_billboard_quad_with_uv.c) with an explicit facing direction: the same quad
   packet, basis and UV handling, so this unit uses the same -frac2-qcopy profile. */
extern float g_quad_l18_corner_table[4][4];

/* Draws a quad facing DIRECTION at POSITION, then redraws it textured, with the caller's four
   UV pairs or, without them, the projected corners pushed apart by SPREAD; UVs clamp to [0, 1]. */
/* Draws a flat shiny quad facing a direction, first plain and then textured, for a lens flare. */
void gfx_draw_lens_flare_quad(Vec4 *position, Vec4 *direction, s32 opacity, float **customUV,
                       float size, float spread, float distance)
{
    WorldQuad packet;
    Vec4 basis[4], offset;
    s32 i;

    basis[3].q = (VecQuad)position->q;
    basis[0].q = (VecQuad)direction->q;
    FastVecCross(&basis[1], basis, (g_hero.gravity_dir));
    vec_scale_to_length(&basis[1], &basis[1], 1.0f);
    FastVecCross(&basis[2], &basis[1], basis);
    FastVecScale(&offset, basis, distance);
    FastVecAdd(&basis[3], &basis[3], &offset);
    for (i = 3; i >= 0; i--) {
        int index = 3 - i;
        FastVecScale(packet.corners[index], g_quad_l18_corner_table[index], size);
        transform_vector(packet.corners[index], packet.corners[index], basis);
    }
    gfx_init_quad_packet_state(&packet, 60, 5, 128);
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] =
        ((u32)opacity << 24) | 0x808080;
    packet.uv[0][0] = 0.0f;
    packet.uv[0][1] = 0.0f;
    packet.uv[1][0] = 0.0f;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[2][1] = 0.0f;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    draw_world_quad(&packet, 0, 0);
    gfx_init_quad_packet_state(&packet, -1, 6, 128);
    FastVecScale(&offset, basis, distance + 0.01f);
    if (customUV) {
        for (i = 3; i >= 0; i--) {
            int index = 3 - i;
            packet.uv[index][0] = customUV[index][0];
            packet.uv[index][1] = customUV[index][1];
            if (packet.uv[index][0] > 1.0f)
                packet.uv[index][0] = 1.0f;
            else if (packet.uv[index][0] < 0.0f)
                packet.uv[index][0] = 0.0f;
            if (packet.uv[index][1] > 1.0f)
                packet.uv[index][1] = 1.0f;
            else if (packet.uv[index][1] < 0.0f)
                packet.uv[index][1] = 0.0f;
        }
    } else {
        for (i = 0; i < 4; i++) {
            gfx_world_to_screen_unit((s32)packet.corners[i], &packet.uv[i][0], &packet.uv[i][1]);
            if (i >> 1)
                packet.uv[i][0] -= spread;
            else
                packet.uv[i][0] += spread;
            {
                /* Assigning through the value leaves one store after the join, its address
                   copied before the branch, as retail has it (see gfx_draw_billboard_quad_with_uv). */
                float value = packet.uv[i][1];
                packet.uv[i][1] = value = (i & 1) ? value + spread : value - spread;
            }
            if (packet.uv[i][0] > 1.0f)
                packet.uv[i][0] = 1.0f;
            else if (packet.uv[i][0] < 0.0f)
                packet.uv[i][0] = 0.0f;
            if (packet.uv[i][1] > 1.0f)
                packet.uv[i][1] = 1.0f;
            else if (packet.uv[i][1] < 0.0f)
                packet.uv[i][1] = 0.0f;
        }
    }
    draw_world_quad(&packet, 0, 0);
}
