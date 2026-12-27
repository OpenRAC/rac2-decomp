#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/render.h"
/* DrawTwoPassCameraQuad needs -G64 -Wa,-G64: its 64-byte corner table g_beam_l00_corner_table is reached
   through $gp. Same packet layout as gfx_l00_draw_billboard_flare. The packet's GS registers are set in
   RAC1's order (texture, flags, mode, primitive), the colours last: sched1 and local-alloc
   then give retail's store order and registers. */
#include "structs/hero.h"
#include "structs/world_quad.h"
extern float g_beam_l00_corner_table[4][4] __attribute__((sda));
extern float g_beam_corner_scale_main __attribute__((sda));
extern float g_beam_corner_scale_white __attribute__((sda));
extern float g_beam_quad_offset_scale __attribute__((sda));
extern int g_beam_l00_quad_color __attribute__((sda));
extern char g_sheepinator_beam_points[];
extern CameraSystem g_camera_l00;
/* Two passes of a camera-facing quad placed from object + 0xD0 (scaled by g_beam_quad_offset_scale) and
   g_sheepinator_beam_points: first with colour g_beam_l00_quad_color and corner scale g_beam_corner_scale_main, then
   white with corner scale g_beam_corner_scale_white. */
/* Draws the glowing flare at the start of the Sheepinator beam. */
void DrawTwoPassCameraQuad(char *object)
{
    WorldQuad packet;
    float basis[4][4];
    float vertex[4], offset[4];
    int i;
    packet.tex0 = GetEffectTextureDescriptor(11);
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.clamp = GS_CLAMP_REPEAT;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 0; packet.uv[1][1] = 1;
    packet.uv[2][0] = 1; packet.uv[2][1] = 0; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.colors[0] = packet.colors[1] =
        packet.colors[2] = packet.colors[3] = g_beam_l00_quad_color;
    vec_scale_to_length(offset, object + 0xD0, g_beam_quad_offset_scale);
    FastVecAdd(basis[3], g_sheepinator_beam_points, offset);
    FastVecSub(offset, g_camera_l00.pos, basis[3]);
    vec_scale_to_length(basis[0], offset, 1.0f);
    FastVecCross(basis[1], basis[0], g_hero.gravity_dir);
    vec_scale_to_length(basis[1], basis[1], -1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);
    for (i = 3; i >= 0; i--) {
        FastVecScale(vertex, g_beam_l00_corner_table[3 - i], g_beam_corner_scale_main);
        transform_vector(packet.corners[3 - i], vertex, basis);
    }
    draw_world_quad(&packet, 0, 0);
    *(int *)((u8 *)&packet + 0x4C) = -1; *(int *)((u8 *)&packet + 0x48) = -1; *(int *)((u8 *)&packet + 0x44) = -1; *(int *)((u8 *)&packet + 0x40) = -1;
    for (i = 3; i >= 0; i--) {
        FastVecScale(vertex, g_beam_l00_corner_table[3 - i], g_beam_corner_scale_white);
        transform_vector(packet.corners[3 - i], vertex, basis);
    }
    draw_world_quad(&packet, 0, 0);
}
