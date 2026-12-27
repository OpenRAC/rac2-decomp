#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern int g_museum_water_front_buffer __attribute__((sda));
extern float g_museum_water_height_raise __attribute__((sda));
extern int g_museum_water_alpha_high_word __attribute__((sda));
extern int g_museum_water_alpha_first __attribute__((sda));
extern int g_museum_water_alpha_second __attribute__((sda));
extern int g_museum_water_alpha_third __attribute__((sda));
extern int g_museum_water_alpha_fourth __attribute__((sda));
extern float g_museum_water_grids_l30[][24][24];
extern float g_museum_water_grid_points[24][24][2];
extern float g_museum_water_refract_uv[24][24][2];
extern float g_museum_water_reflect_uv[24][24][2];
extern unsigned char g_museum_water_brightness[24][24];
extern void UpdateMuseumWaterGridOptics(void *);

/* Draw the 24-by-24 grid twice as quads: once with the coordinates in g_museum_water_refract_uv and once,
   raised by g_museum_water_height_raise and blended by the packed GS ALPHA value, with those in g_museum_water_reflect_uv. */
void DrawMuseumWaterGrid(Moby *obj)
{
    WorldQuad q;
    unsigned int rgb;
    unsigned long tex0, tex1, alpha, alpha01, alpha012, alpha0123;
    int row, col;

    tex0 = GetEffectTextureDescriptor(0x47);
    tex1 = GetEffectTextureDescriptor(0x48);
    alpha01 = (unsigned long)g_museum_water_alpha_first | ((unsigned long)g_museum_water_alpha_second << 2);
    alpha012 = alpha01 | ((unsigned long)g_museum_water_alpha_third << 4);
    alpha0123 = alpha012 | ((unsigned long)g_museum_water_alpha_fourth << 6);
    alpha = alpha0123 | ((unsigned long)g_museum_water_alpha_high_word << 32);
    q.tex1 = GS_TEX1_SMOOTH;
    q.clamp = GS_CLAMP_REPEAT;
    UpdateMuseumWaterGridOptics(obj->position);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    q.alpha = 0x80000000A8UL;
    q.tex0 = tex1;
    row = 0;
    rgb = 0x808080;
    for (; row < 23; row++) {
        for (col = 0; col < 23; col++) {
            q.colors[0] = (g_museum_water_brightness[row][col] << 24) | rgb;
            q.corners[0][0] = g_museum_water_grid_points[row][col][0] + obj->position[0];
            q.corners[0][1] = g_museum_water_grid_points[row][col][1] + obj->position[1];
            q.corners[0][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row][col] + obj->position[2];
            q.corners[0][3] = 1.0f;
            q.colors[1] = (g_museum_water_brightness[row + 1][col] << 24) | rgb;
            q.corners[1][0] = g_museum_water_grid_points[row + 1][col][0] + obj->position[0];
            q.corners[1][1] = g_museum_water_grid_points[row + 1][col][1] + obj->position[1];
            q.corners[1][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row + 1][col] + obj->position[2];
            q.corners[1][3] = 1.0f;
            q.colors[2] = (g_museum_water_brightness[row][col + 1] << 24) | rgb;
            q.corners[2][0] = g_museum_water_grid_points[row][col + 1][0] + obj->position[0];
            q.corners[2][1] = g_museum_water_grid_points[row][col + 1][1] + obj->position[1];
            q.corners[2][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row][col + 1] + obj->position[2];
            q.corners[2][3] = 1.0f;
            q.colors[3] = (g_museum_water_brightness[row + 1][col + 1] << 24) | rgb;
            q.corners[3][0] = g_museum_water_grid_points[row + 1][col + 1][0] + obj->position[0];
            q.corners[3][1] = g_museum_water_grid_points[row + 1][col + 1][1] + obj->position[1];
            q.corners[3][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row + 1][col + 1] + obj->position[2];
            q.corners[3][3] = 1.0f;
            q.uv[0][0] = g_museum_water_refract_uv[row][col][0];
            q.uv[0][1] = g_museum_water_refract_uv[row][col][1];
            q.uv[1][0] = g_museum_water_refract_uv[row + 1][col][0];
            q.uv[1][1] = g_museum_water_refract_uv[row + 1][col][1];
            q.uv[2][0] = g_museum_water_refract_uv[row][col + 1][0];
            q.uv[2][1] = g_museum_water_refract_uv[row][col + 1][1];
            q.uv[3][0] = g_museum_water_refract_uv[row + 1][col + 1][0];
            q.uv[3][1] = g_museum_water_refract_uv[row + 1][col + 1][1];
            draw_world_quad(&q, 0, 0);
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    q.alpha = alpha;
    q.tex0 = tex0;
    for (row = 0; row < 23; row++) {
        for (col = 0; col < 23; col++) {
            q.colors[0] = (g_museum_water_brightness[row][col] << 24) | rgb;
            q.corners[0][0] = g_museum_water_grid_points[row][col][0] + obj->position[0];
            q.corners[0][1] = g_museum_water_grid_points[row][col][1] + obj->position[1];
            q.corners[0][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row][col] + obj->position[2] + g_museum_water_height_raise;
            q.corners[0][3] = 1.0f;
            q.colors[1] = (g_museum_water_brightness[row + 1][col] << 24) | rgb;
            q.corners[1][0] = g_museum_water_grid_points[row + 1][col][0] + obj->position[0];
            q.corners[1][1] = g_museum_water_grid_points[row + 1][col][1] + obj->position[1];
            q.corners[1][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row + 1][col] + obj->position[2] + g_museum_water_height_raise;
            q.corners[1][3] = 1.0f;
            q.colors[2] = (g_museum_water_brightness[row][col + 1] << 24) | rgb;
            q.corners[2][0] = g_museum_water_grid_points[row][col + 1][0] + obj->position[0];
            q.corners[2][1] = g_museum_water_grid_points[row][col + 1][1] + obj->position[1];
            q.corners[2][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row][col + 1] + obj->position[2] + g_museum_water_height_raise;
            q.corners[2][3] = 1.0f;
            q.colors[3] = (g_museum_water_brightness[row + 1][col + 1] << 24) | rgb;
            q.corners[3][0] = g_museum_water_grid_points[row + 1][col + 1][0] + obj->position[0];
            q.corners[3][1] = g_museum_water_grid_points[row + 1][col + 1][1] + obj->position[1];
            q.corners[3][2] = g_museum_water_grids_l30[g_museum_water_front_buffer][row + 1][col + 1] + obj->position[2] + g_museum_water_height_raise;
            q.corners[3][3] = 1.0f;
            q.uv[0][0] = g_museum_water_reflect_uv[row][col][0];
            q.uv[0][1] = g_museum_water_reflect_uv[row][col][1];
            q.uv[1][0] = g_museum_water_reflect_uv[row + 1][col][0];
            q.uv[1][1] = g_museum_water_reflect_uv[row + 1][col][1];
            q.uv[2][0] = g_museum_water_reflect_uv[row][col + 1][0];
            q.uv[2][1] = g_museum_water_reflect_uv[row][col + 1][1];
            q.uv[3][0] = g_museum_water_reflect_uv[row + 1][col + 1][0];
            q.uv[3][1] = g_museum_water_reflect_uv[row + 1][col + 1][1];
            draw_world_quad(&q, 0, 0);
        }
    }
}
