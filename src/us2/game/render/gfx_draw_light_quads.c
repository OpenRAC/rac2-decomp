#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/gs_packet.h"
/* gfx_draw_light_quads_us2, the v2.00 copy of DrawLightQuads: the same C, with an early return when
   g_ground_shadow_count is 0 and GetEffectTextureDescriptor becoming tex_get_effect_descriptor_us2. */
/* Adapted from RAC1 draw_light_quads (src/game/draw.c). */
typedef float FVec4[4] __attribute__((aligned(16)));
typedef struct { FVec4 v; } FRow;
typedef struct { FRow pos; FRow dir; } LightRec;
extern float g_quad_uv_rows __attribute__((sda));
extern LightRec g_ground_shadows[];
extern int g_ground_shadow_count;
extern unsigned long tex_get_effect_descriptor_us2(int);
/* Draws the ground shadow quads: each light record projects a flat quad onto the ground along its direction (USA v2.00: returns early when there are none). */
void gfx_draw_light_quads_us2(void) {
    FRow quad[4];
    int colors[4];
    float uv[4][2];
    unsigned long pkt[4];
    FRow dir;
    int i;
    int j;

    if (g_ground_shadow_count == 0) {
        return;
    }
    pkt[1] = tex_get_effect_descriptor_us2(0);
    pkt[2] = GS_TEX1_SMOOTH;
    pkt[0] = 5;
    pkt[3] = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    for (j = 0; j < 4; j++) {
        uv[j][0] = ((FRow *)&g_quad_uv_rows)[j].v[2];
        uv[j][1] = ((FRow *)&g_quad_uv_rows)[j].v[3];
        colors[j] = 0x40808080;
    }
    for (i = 0; i < g_ground_shadow_count; i++) {
        float scale;
        int k;

        qcopy(&dir, &g_ground_shadows[i].dir);
        vec_scale_to_length(&dir, &dir, 1.0f);
        scale = g_ground_shadows[i].pos.v[3];
        for (k = 0; k < 4; k++) {
            float corner_x = ((FRow *)&g_quad_uv_rows)[k].v[0];
            float dir_x = dir.v[0];
            float corner_y = ((FRow *)&g_quad_uv_rows)[k].v[1];
            float dot = corner_x * dir_x + corner_y * dir.v[1];

            qcopy(&quad[k], &g_ground_shadows[i].pos);
            quad[k].v[0] += (corner_x - dir_x * dot) * scale;
            quad[k].v[1] += (corner_y - dir.v[1] * dot) * scale;
            quad[k].v[2] -= dir.v[2] * dot * scale;
        }
        draw_world_quad(quad, 0, 0);
    }
}
