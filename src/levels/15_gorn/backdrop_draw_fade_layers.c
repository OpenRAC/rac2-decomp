#include "common.h"
#include "structs/moby.h"
typedef int GornQuad __attribute__((mode(TI)));
typedef union { GornQuad q; float f[4]; } GornVector;
typedef struct { GornVector position[4]; unsigned int color[4]; float uv[8]; char draw[32]; } GornLayer;
extern char *g_moby_base;
extern GornVector g_backdrop_basis_vectors[];
extern int g_backdrop_fade_layers_enabled;
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void vec_scale_to_length(float, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern int FloatToInt(float);
extern void draw_world_quad(void *, void *, int);
/* Draws the backdrop's scrolling translucent layers on one quad, with alpha set by the tracked
   moby's height. Two layers are always drawn; two more only while that moby is below height 465
   and the fade layers are enabled. */
void backdrop_draw_fade_layers(Moby *moby)
{
    GornLayer layer_v, layer_u, low_layer_v, low_layer_u;
    GornVector center, up, side, corner;
    char *pvars = moby->pvars;
    char *tracked_moby = g_moby_base + (*(int *)pvars << 8);
    int alpha, fade;
    unsigned int color;
    gfx_init_quad_packet_state(&layer_v, 0x48, 0, 0x80);
    qcopy(&center, &g_backdrop_basis_vectors[0]);
    vec_scale_to_length(0.5f, &center, &center);
    FastVecAdd(&center, (char *)g_backdrop_basis_vectors - 0x230, &center);
    qcopy(&up, &g_backdrop_basis_vectors[1]);
    vec_scale_to_length(0.35f, &up, &up);
    qcopy(&side, &g_backdrop_basis_vectors[2]);
    vec_scale_to_length(0.35f, &side, &side);
    FastVecSub(&corner, &center, &up);
    FastVecAdd(&corner, &corner, &side);
    qcopy(&layer_v.position[0], &corner);
    qcopy(&layer_u.position[0], &corner);
    qcopy(&low_layer_v.position[0], &corner);
    qcopy(&low_layer_u.position[0], &corner);
    FastVecSub(&corner, &center, &up);
    FastVecSub(&corner, &corner, &side);
    qcopy(&layer_v.position[1], &corner);
    qcopy(&layer_u.position[1], &corner);
    qcopy(&low_layer_v.position[1], &corner);
    qcopy(&low_layer_u.position[1], &corner);
    FastVecAdd(&corner, &center, &up);
    FastVecAdd(&corner, &corner, &side);
    qcopy(&layer_v.position[2], &corner);
    qcopy(&layer_u.position[2], &corner);
    qcopy(&low_layer_v.position[2], &corner);
    qcopy(&low_layer_u.position[2], &corner);
    FastVecAdd(&corner, &center, &up);
    FastVecSub(&corner, &corner, &side);
    qcopy(&layer_v.position[3], &corner);
    qcopy(&layer_u.position[3], &corner);
    qcopy(&low_layer_v.position[3], &corner);
    qcopy(&low_layer_u.position[3], &corner);
    /* Each layer keeps its own texture scroll offset in pvars, wrapped by 8; the layers
       alternate between scrolling in V and in U. */
    *(float *)(pvars + 4) -= 0.00025f;
    if (*(float *)(pvars + 4) <= -8.0f) *(float *)(pvars + 4) += 8.0f;
    layer_v.uv[0] = 0; layer_v.uv[1] = *(float *)(pvars + 4);
    layer_v.uv[2] = 0; layer_v.uv[3] = *(float *)(pvars + 4) + 1;
    layer_v.uv[4] = 1; layer_v.uv[5] = *(float *)(pvars + 4);
    layer_v.uv[6] = 1; layer_v.uv[7] = *(float *)(pvars + 4) + 1;
    alpha = FloatToInt(650.0f - *(float *)(tracked_moby + 0x18));
    if (alpha > 90) alpha = 90;
    layer_v.color[0] = layer_v.color[1] = layer_v.color[2] = layer_v.color[3] = ((unsigned int)(128 - alpha) << 24) | 0x808080;
    draw_world_quad(&layer_v, 0, 0);
    gfx_init_quad_packet_state(&layer_u, 0x48, 0, 0x80);
    *(float *)(pvars + 0x10) -= 0.0015f;
    if (*(float *)(pvars + 0x10) <= -8.0f) *(float *)(pvars + 0x10) += 8.0f;
    layer_u.uv[0] = *(float *)(pvars + 16); layer_u.uv[1] = 0;
    layer_u.uv[2] = *(float *)(pvars + 16); layer_u.uv[3] = 1;
    layer_u.uv[4] = *(float *)(pvars + 16) + 1; layer_u.uv[5] = 0;
    layer_u.uv[6] = *(float *)(pvars + 16) + 1; layer_u.uv[7] = 1;
    color = ((unsigned int)(90 - alpha) << 24) | 0x808080;
    layer_u.color[0] = layer_u.color[1] = layer_u.color[2] = layer_u.color[3] = color;
    draw_world_quad(&layer_u, 0, 0);
    if (*(float *)(tracked_moby + 0x18) < 465.0f && g_backdrop_fade_layers_enabled) {
    gfx_init_quad_packet_state(&low_layer_v, 0x48, 0, 0x80);
    *(float *)(pvars + 0x14) -= 0.0025f;
    if (*(float *)(pvars + 0x14) <= -8.0f) *(float *)(pvars + 0x14) += 8.0f;
    low_layer_v.uv[0] = 0; low_layer_v.uv[1] = *(float *)(pvars + 0x14);
    low_layer_v.uv[2] = 0; low_layer_v.uv[3] = *(float *)(pvars + 0x14) + 1;
    low_layer_v.uv[4] = 1; low_layer_v.uv[5] = *(float *)(pvars + 0x14);
    low_layer_v.uv[6] = 1; low_layer_v.uv[7] = *(float *)(pvars + 0x14) + 1;
    fade = FloatToInt(*(float *)(tracked_moby + 0x18) - 422.0f);
    if (fade > 42) fade = 42;
    alpha = 64 - fade * 3;
    if (alpha > 128) alpha = 128; else if (alpha < 0) alpha = 0;
    color = ((unsigned int)alpha << 24) | 0x808080;
    low_layer_v.color[0] = low_layer_v.color[1] = low_layer_v.color[2] = low_layer_v.color[3] = color;
    draw_world_quad(&low_layer_v, 0, 0);
    gfx_init_quad_packet_state(&low_layer_u, 0x48, 0, 0x80);
    *(float *)(pvars + 0x18) -= 0.0035f;
    if (*(float *)(pvars + 0x18) <= -8.0f) *(float *)(pvars + 0x18) += 8.0f;
    low_layer_u.uv[0] = *(float *)(pvars + 24); low_layer_u.uv[1] = 0;
    low_layer_u.uv[2] = *(float *)(pvars + 24); low_layer_u.uv[3] = 1;
    low_layer_u.uv[4] = *(float *)(pvars + 24) + 1; low_layer_u.uv[5] = 0;
    low_layer_u.uv[6] = *(float *)(pvars + 24) + 1; low_layer_u.uv[7] = 1;
    alpha -= 40;
    if (alpha < 0) alpha = 0;
    color = ((unsigned int)alpha << 24) | 0x808080;
    low_layer_u.color[0] = low_layer_u.color[1] = low_layer_u.color[2] = low_layer_u.color[3] = color;
    draw_world_quad(&low_layer_u, 0, 0);
    }
}
