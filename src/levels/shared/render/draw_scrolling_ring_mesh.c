#include "common.h"
#include "structs/weapon_row.h"
#include "structs/world_quad.h"

extern float g_sheepinator_beam_uv_x_step __attribute__((sda)), g_sheepinator_beam_uv_y_step __attribute__((sda));
extern float g_sheepinator_beam_scroll_x __attribute__((sda)), g_sheepinator_beam_scroll_x_rate __attribute__((sda));
extern float g_sheepinator_beam_scroll_y __attribute__((sda)), g_sheepinator_beam_scroll_z __attribute__((sda));
extern float g_sheepinator_beam_scroll_rate __attribute__((sda));
extern int g_beam_ribbon_param_a __attribute__((sda)), g_beam_ribbon_param_b __attribute__((sda));
extern float g_beam_ribbon_width_scale __attribute__((sda)), g_beam_ribbon_halo_scale __attribute__((sda)), g_beam_ribbon_scroll_speed __attribute__((sda));
extern int g_beam_ribbon_halo_color_idle __attribute__((sda)), g_beam_ribbon_halo_color_active __attribute__((sda));
extern float g_beam_ribbon_uv_offset __attribute__((sda)), g_beam_ribbon_uv_rate __attribute__((sda));
extern int g_beam_packet_color_idle __attribute__((sda)), g_beam_packet_color_active __attribute__((sda)), g_beam_packet_texture_id __attribute__((sda));
extern char g_sheepinator_ribbon_inner_points[], g_sheepinator_ribbon_outer_points[];
extern float g_sheepinator_ribbon_surface_a[][20][4], g_sheepinator_ribbon_surface_b[][20][4];


extern char g_weapon_active_index[], g_camera_l00_position[];
extern WeaponRow g_weapon_l00_table[];

extern void DrawScrollingRibbonWithHalo(void *, int, int, int, float, float, float, int);
extern void DrawLightningArcSparks(void *), DrawTwoPassCameraQuad(void *);
extern u64 GetEffectTextureDescriptor(int);
extern void FastVecSub(void *, void *, void *), FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void draw_world_quad(void *, int, int);

typedef struct {
    float x, y, z, w;
} BeamVertex __attribute__((aligned(16)));


/* Scrolls the textures, draws the two halo ribbons and two child effects, then draws rows
 * 2 to 11 of a 20-column ring mesh, culling faces turned from the camera; each face is drawn
 * twice with its own scrolling V. Same mesh loop as RAC1's suck_beam_draw_mesh. */
/* Draws the Sheepinator beam as a twisting tube with glowing edges. */
void DrawScrollingRingMesh(char *moby)
{
    WorldQuad packet;
    float edge_a[4], edge_b[4], face_normal[4], view_vector[4];
    float u_coord, v_coord, v_coord_second;
    int color, j;

    g_beam_ribbon_uv_offset -= g_beam_ribbon_uv_rate;
    if (g_beam_ribbon_uv_offset <= -8.0f) g_beam_ribbon_uv_offset += 8.0f;
    DrawScrollingRibbonWithHalo(g_sheepinator_ribbon_inner_points, g_beam_ribbon_param_a, g_beam_ribbon_param_b, 12, g_beam_ribbon_width_scale, g_beam_ribbon_halo_scale, g_beam_ribbon_scroll_speed, g_beam_ribbon_halo_color_idle);
    DrawScrollingRibbonWithHalo(g_sheepinator_ribbon_outer_points, g_beam_ribbon_param_a, g_beam_ribbon_param_b, 12, g_beam_ribbon_width_scale, g_beam_ribbon_halo_scale, g_beam_ribbon_scroll_speed, g_beam_ribbon_halo_color_active);
    DrawLightningArcSparks(moby);
    DrawTwoPassCameraQuad(moby);
    color = g_weapon_l00_table[(unsigned char)g_weapon_active_index[0]].level ? g_beam_packet_color_active : g_beam_packet_color_idle;
    packet.tex0 = GetEffectTextureDescriptor(g_beam_packet_texture_id);
    packet.tex1 = 0xff9000000260ULL;
    packet.alpha = 0x8000000048ULL;
    packet.clamp = 0;
    u_coord = g_sheepinator_beam_scroll_x;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = color;
    g_sheepinator_beam_scroll_x -= g_sheepinator_beam_scroll_x_rate;
    if (g_sheepinator_beam_scroll_x <= -8.0f) g_sheepinator_beam_scroll_x += 8.0f;
    g_sheepinator_beam_scroll_y -= g_sheepinator_beam_scroll_rate;
    if (g_sheepinator_beam_scroll_y <= -7.0f) g_sheepinator_beam_scroll_y += 7.0f;
    g_sheepinator_beam_scroll_z += g_sheepinator_beam_scroll_rate;
    if (g_sheepinator_beam_scroll_z >= 5.0f) g_sheepinator_beam_scroll_z -= 5.0f;
    {
        int i;

        for (i = 2; i < 12; i++) {
            v_coord = g_sheepinator_beam_scroll_y;
            v_coord_second = g_sheepinator_beam_scroll_z;
            for (j = 0; j < 20; j++) {
                qcopy((BeamVertex *)packet.corners[0], g_sheepinator_ribbon_surface_a[i][j]);
                qcopy((BeamVertex *)packet.corners[1], g_sheepinator_ribbon_surface_a[i][(j + 1) % 20]);
                qcopy((BeamVertex *)packet.corners[2], g_sheepinator_ribbon_surface_b[i][j]);
                qcopy((BeamVertex *)packet.corners[3], g_sheepinator_ribbon_surface_b[i][(j + 1) % 20]);
                FastVecSub(edge_a, (BeamVertex *)packet.corners[0], (BeamVertex *)packet.corners[1]);
                FastVecSub(edge_b, (BeamVertex *)packet.corners[2], (BeamVertex *)packet.corners[1]);
                FastVecCross(face_normal, edge_b, edge_a);
                FastVecSub(view_vector, (BeamVertex *)packet.corners[1], g_camera_l00_position);
                if (FastVecDot(face_normal, view_vector) >= 0.0f) {
                    v_coord += g_sheepinator_beam_uv_y_step;
                    v_coord_second += g_sheepinator_beam_uv_y_step;
                    continue;
                }
                if (i == 11) {
                    packet.colors[0] = packet.colors[1] = g_beam_packet_color_idle & 0xffffff;
                }
                packet.uv[1][0] = packet.uv[0][0] = u_coord;
                packet.uv[0][1] = packet.uv[2][1] = v_coord;
                packet.uv[1][1] = v_coord + g_sheepinator_beam_uv_y_step;
                packet.uv[2][0] = u_coord - g_sheepinator_beam_uv_x_step;
                packet.uv[3][0] = u_coord - g_sheepinator_beam_uv_x_step;
                packet.uv[3][1] = v_coord + g_sheepinator_beam_uv_y_step;
                v_coord += g_sheepinator_beam_uv_y_step;
                draw_world_quad((BeamVertex *)packet.corners[0], 0, 0);
                packet.uv[1][0] = packet.uv[0][0] = u_coord;
                packet.uv[0][1] = packet.uv[2][1] = v_coord_second;
                packet.uv[1][1] = v_coord_second + g_sheepinator_beam_uv_y_step;
                packet.uv[2][0] = u_coord - g_sheepinator_beam_uv_x_step;
                packet.uv[3][0] = u_coord - g_sheepinator_beam_uv_x_step;
                packet.uv[3][1] = v_coord_second + g_sheepinator_beam_uv_y_step;
                v_coord_second += g_sheepinator_beam_uv_y_step;
                draw_world_quad((BeamVertex *)packet.corners[0], 0, 0);
            }
            u_coord += g_sheepinator_beam_uv_x_step;
        }
    }
}
