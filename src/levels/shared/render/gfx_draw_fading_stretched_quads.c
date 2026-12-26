#include "common.h"
#include "structs/moby.h"

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;
typedef struct {
    Vector vertex[4];
    unsigned int color[4];
    float uv[4][2];
    long f70, f78, f80, flags;
} RenderPacket;
extern char g_default_vector[] MACRO_ADDR;
extern char g_scratch_vec_pair[];
extern int FloatToInt(float);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void draw_world_quad(char *, int, int);

/* Debug line labels reproduce the measured assembler division padding. */
/* Draws a stretched square many times along a line, with each copy fainter than the one before. */
void gfx_draw_fading_stretched_quads(Moby *moby)
{
    RenderPacket packet;
    Vector travel_step, corner_step0, corner_step1, corner_step2, corner_step3, center, scaled;
    char *vars = moby->pvars;
    int count = *(int *)(vars + 0x20);
    int i = 0;
    float scale_step, divisor;
    packet.color[3] = 0x08404040;
    packet.color[2] = 0x08404040;
    packet.color[1] = 0x08404040;
    packet.color[0] = 0x08404040;
    *(int *)&packet.uv[0][0] = 0;
    *(int *)&packet.uv[0][1] = 0;
    *(int *)&packet.uv[1][0] = 0;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    *(int *)&packet.uv[2][1] = 0;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    gfx_init_quad_packet_state(&packet, *(int *)(vars + 0x48), 1, 0x80);
    packet.f70 = 0;
    VU1_addGSregister(0x42, 0x8000000048ULL);
    VU1_addGSregister(8, 0);
    VU1_addGSregister(0x14, 0xFF9000000260ULL);
    VU1_addGSregister(0x47, 0x513F1);
    FastVecSub(&corner_step0, g_default_vector, g_scratch_vec_pair);
    FastVecSub(&corner_step0, &corner_step0, g_scratch_vec_pair + 0x10);
    FastVecSub(&corner_step1, g_scratch_vec_pair + 0x10, g_scratch_vec_pair);
    FastVecSub(&corner_step2, g_scratch_vec_pair, g_scratch_vec_pair + 0x10);
    FastVecAdd(&corner_step3, g_scratch_vec_pair, g_scratch_vec_pair + 0x10);
    FastVecSub(&center, g_scratch_vec_pair - 0x240, vars);
    vec_scale_to_length(&center, &center, 0.75f);
    FastVecAdd(&center, vars, &center);
    FastVecScale(&scaled, &corner_step0, *(float *)(vars + 0xC));
    FastVecAdd(&packet.vertex[0], &scaled, &center);
    FastVecScale(&scaled, &corner_step1, *(float *)(vars + 0xC));
    FastVecAdd(&packet.vertex[1], &scaled, &center);
    FastVecScale(&scaled, &corner_step2, *(float *)(vars + 0xC));
    FastVecAdd(&packet.vertex[2], &scaled, &center);
    FastVecScale(&scaled, &corner_step3, *(float *)(vars + 0xC));
    FastVecAdd(&packet.vertex[3], &scaled, &center);
    divisor = count - 1;
    scale_step = (*(float *)(vars + 0x1C) - *(float *)(vars + 0xC)) / divisor;
    FastVecSub(&travel_step, vars + 0x10, vars);
    FastVecScale(&travel_step, &travel_step, 1.0f / divisor);
    FastVecScale(&scaled, &corner_step0, scale_step);
    FastVecAdd(&corner_step0, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step1, scale_step);
    FastVecAdd(&corner_step1, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step2, scale_step);
    FastVecAdd(&corner_step2, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step3, scale_step);
    FastVecAdd(&corner_step3, &scaled, &travel_step);
    for (; i < count; i++) {
        int alpha;
        unsigned int color;
        FastVecAdd(&packet.vertex[0], &packet.vertex[0], &corner_step0);
        FastVecAdd(&packet.vertex[1], &packet.vertex[1], &corner_step1);
        FastVecAdd(&packet.vertex[2], &packet.vertex[2], &corner_step2);
        FastVecAdd(&packet.vertex[3], &packet.vertex[3], &corner_step3);
        alpha = FloatToInt((float)*(int *)(vars + 0x2C) * (float)(count - i) / (float)count);
        if (alpha > 255) alpha = 255;
        else if (alpha < 0) alpha = 0;
        color = *(unsigned int *)(vars + 0x40) + (alpha << 24);
        packet.color[3] = color;
        packet.color[2] = color;
        packet.color[1] = color;
        packet.color[0] = color;
        if (alpha > 0) draw_world_quad((char *)&packet, 0, 0);
    }
}
