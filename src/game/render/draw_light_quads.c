#include "common.h"
/* Adapted from RAC1 draw_light_quads (src/game/draw.c). */
typedef float FVec4[4] __attribute__((aligned(16)));
typedef struct { FVec4 v; } FRow;
typedef struct { FRow pos; FRow dir; } LightRec;
extern float g_quad_uv_rows __attribute__((sda));
extern LightRec g_ground_shadows[];
extern int g_ground_shadow_count;
extern long long GetEffectTextureDescriptor(int);
extern void vec_scale_to_length(void *, void *, float);
extern void draw_world_quad(void *, int, int);
/* Draws one quad for each light record, centered on its position, sized by the position's w and
   flattened against the record's direction. */
void DrawLightQuads(void) {
    FRow corners[4];
    int colors[4];
    float uv[4][2];
    unsigned long gs_packet[4];
    FRow dir;
    int i;
    int j;

    gs_packet[1] = GetEffectTextureDescriptor(0);
    gs_packet[2] = 0xFF9000000260;
    gs_packet[0] = 5;
    gs_packet[3] = 0x8000000044;
    for (j = 0; j < 4; j++) {
        uv[j][0] = ((FRow *)&g_quad_uv_rows)[j].v[2];
        uv[j][1] = ((FRow *)&g_quad_uv_rows)[j].v[3];
        colors[j] = 0x40808080;
    }
    for (i = 0; i < g_ground_shadow_count; i++) {
        float size;
        int k;

        qcopy(&dir, &g_ground_shadows[i].dir);
        vec_scale_to_length(&dir, &dir, 1.0f);
        size = g_ground_shadows[i].pos.v[3];
        for (k = 0; k < 4; k++) {
            float corner_x = ((FRow *)&g_quad_uv_rows)[k].v[0];
            float dir_x = dir.v[0];
            float corner_y = ((FRow *)&g_quad_uv_rows)[k].v[1];
            float along = corner_x * dir_x + corner_y * dir.v[1];

            qcopy(&corners[k], &g_ground_shadows[i].pos);
            corners[k].v[0] += (corner_x - dir_x * along) * size;
            corners[k].v[1] += (corner_y - dir.v[1] * along) * size;
            corners[k].v[2] -= dir.v[2] * along * size;
        }
        draw_world_quad(corners, 0, 0);
    }
}
