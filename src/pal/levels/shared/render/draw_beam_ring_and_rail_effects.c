#include "common.h"
#include "structs/camera.h"
#include "game/render.h"
#include "vector_math.h"
#include "structs/world_quad.h"
/* DrawBeamRingAndRailEffects_pal, the PAL copy of DrawBeamRingAndRailEffects: the same C, where each scroll step is scaled by 1.2f for 50 Hz.
 * Ring renderer, following draw_beam_ring_and_rail_effects in
 * OpenRAC/rac1-decomp's walloper_and_beam_effects.c (GPL-3.0).
 * The two texture scrolls cover the same visible ring segments.
 */
#include "structs/vector.h"
extern float g_ribbon_core_scroll_u __attribute__((sda)), g_ribbon_core_scroll_speed __attribute__((sda));
extern int g_ribbon_draw_param_a_l00 __attribute__((sda)), g_ribbon_draw_param_b_l00 __attribute__((sda));
extern float g_ribbon_width_scale __attribute__((sda)), g_ribbon_draw_param_c __attribute__((sda)), g_ribbon_draw_param_d __attribute__((sda));
extern int g_ribbon_color_a_l00 __attribute__((sda)), g_ribbon_color_b_l00 __attribute__((sda)), g_ribbon_edge_color __attribute__((sda)), g_ribbon_texture_id __attribute__((sda));
extern float g_ribbon_scroll_u_offset __attribute__((sda)), g_ribbon_scroll_v_offset __attribute__((sda)), g_ribbon_scroll_u __attribute__((sda)), g_ribbon_scroll_u_speed __attribute__((sda));
extern float g_ribbon_scroll_v __attribute__((sda)), g_ribbon_scroll_w __attribute__((sda)), g_ribbon_scroll_vw_speed __attribute__((sda));
extern Vec4 g_lightning_ribbon_inner_points[], g_lightning_ribbon_outer_points[], g_lightning_ribbon_surface_a[][20], g_lightning_ribbon_surface_b[][20];
extern CameraSystem g_camera_l00;
extern void DrawScrollingRibbonColored(void *, int, int, float, float, float, int, int);
extern void DrawLightningArcSparks2(void *), DrawBeamOriginCameraFacingQuads(void *);
void DrawBeamRingAndRailEffects_pal(void *object)
{
    WorldQuad packet;
    Vec4 edge, side, normal, eye;
    int row, i;
    float tex_u, tex_v, tex_w;
    g_ribbon_core_scroll_u -= g_ribbon_core_scroll_speed * 1.2f;
    if (g_ribbon_core_scroll_u <= -8.0f) g_ribbon_core_scroll_u += 8.0f;
    DrawScrollingRibbonColored(g_lightning_ribbon_inner_points, g_ribbon_draw_param_a_l00, g_ribbon_draw_param_b_l00, g_ribbon_width_scale, g_ribbon_draw_param_c, g_ribbon_draw_param_d, 12, g_ribbon_color_a_l00);
    DrawScrollingRibbonColored(g_lightning_ribbon_outer_points, g_ribbon_draw_param_a_l00, g_ribbon_draw_param_b_l00, g_ribbon_width_scale, g_ribbon_draw_param_c, g_ribbon_draw_param_d, 12, g_ribbon_color_b_l00);
    DrawLightningArcSparks2(object);
    DrawBeamOriginCameraFacingQuads(object);
    {
        int color = g_ribbon_edge_color;
        packet.tex0 = GetEffectTextureDescriptor(g_ribbon_texture_id);
        tex_u = g_ribbon_scroll_u;
        packet.tex1 = GS_TEX1_SMOOTH;
        packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
        packet.clamp = GS_CLAMP_REPEAT;
        packet.colors[3] = color; packet.colors[2] = color; packet.colors[1] = color; packet.colors[0] = color;
    }
    g_ribbon_scroll_u -= g_ribbon_scroll_u_speed * 1.2f;
    if (g_ribbon_scroll_u <= -8.0f) g_ribbon_scroll_u += 8.0f;
    g_ribbon_scroll_v -= g_ribbon_scroll_vw_speed * 1.2f;
    if (g_ribbon_scroll_v <= -7.0f) g_ribbon_scroll_v += 7.0f;
    g_ribbon_scroll_w += g_ribbon_scroll_vw_speed * 1.2f;
    if (g_ribbon_scroll_w >= 5.0f) g_ribbon_scroll_w -= 5.0f;
    {
        Vec4 *point2;
        for (row = 2; row < 12;) {
            int nextRow = row + 1;
            tex_v = g_ribbon_scroll_v; tex_w = g_ribbon_scroll_w;
            for (i = 0; i < 20; i++) {
                qcopy_nc(packet.corners, &g_lightning_ribbon_surface_a[row][i]);
                qcopy_nc(packet.corners[1], &g_lightning_ribbon_surface_a[row][(i + 1) % 20]);
                qcopy_nc(point2 = packet.corners[2], &g_lightning_ribbon_surface_b[row][i]);
                qcopy_nc(packet.corners[3], &g_lightning_ribbon_surface_b[row][(i + 1) % 20]);
                FastVecSub(&edge, packet.corners, packet.corners[1]);
                FastVecSub(&side, point2, packet.corners[1]);
                FastVecCross(&normal, &side, &edge);
                FastVecSub(&eye, packet.corners[1], g_camera_l00.pos);
                if (FastVecDot(&normal, &eye) >= 0) {
                    tex_v += g_ribbon_scroll_v_offset; tex_w += g_ribbon_scroll_v_offset;
                } else {
                    if (row == 11) { packet.colors[1] = g_ribbon_edge_color & 0xFFFFFF; packet.colors[0] = g_ribbon_edge_color & 0xFFFFFF; }
                    packet.uv[2][1] = tex_v;
                    packet.uv[0][1] = tex_v;
                    packet.uv[1][1] = tex_v + g_ribbon_scroll_v_offset;
                    packet.uv[2][0] = tex_u - g_ribbon_scroll_u_offset;
                    packet.uv[0][0] = tex_u;
                    packet.uv[1][0] = tex_u;
                    packet.uv[3][1] = tex_v + g_ribbon_scroll_v_offset;
                    packet.uv[3][0] = tex_u - g_ribbon_scroll_u_offset;
                    tex_v = tex_v + g_ribbon_scroll_v_offset;
                    draw_world_quad(&packet, 0, 0);
                    packet.uv[0][0] = tex_u;
                    packet.uv[0][1] = tex_w;
                    packet.uv[1][0] = tex_u;
                    packet.uv[1][1] = tex_w + g_ribbon_scroll_v_offset;
                    packet.uv[2][1] = tex_w;
                    packet.uv[2][0] = tex_u - g_ribbon_scroll_u_offset;
                    packet.uv[3][0] = tex_u - g_ribbon_scroll_u_offset;
                    packet.uv[3][1] = tex_w + g_ribbon_scroll_v_offset;
                    tex_w = tex_w + g_ribbon_scroll_v_offset;
                    draw_world_quad(&packet, 0, 0);
                }
            }
            row = nextRow;
            tex_u += g_ribbon_scroll_u_offset;
        }
    }
}
