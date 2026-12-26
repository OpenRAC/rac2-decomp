#include "common.h"
#include "structs/world_quad.h"
#include "structs/vector.h"


extern long long GetEffectTextureDescriptor(int);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecCross(char *, char *, char *);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void transform_vector(char *, char *, char *);
extern void draw_world_quad(char *, char *, int);
extern char g_camera_position_vec[];
extern float g_billboard_quad_table[16] SDATA(D_001AA310);

/* Draws a single camera-facing quad of the given color near a position. */
void gfx_l00_draw_billboard_quad(char *source, int color, float alpha, float distance)
{
    WorldQuad work;
    float up[4];
    char basis[0x30];
    char position[16];
    char scaled[16];
    char *table;
    char *p;
    int i;

    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;
    work.tex0 = GetEffectTextureDescriptor(0xB);
    work.alpha = 0x0000008000000048LL;
    work.tex1 = 0x0000FF9000000260LL;
    work.clamp = 5;
    work.uv[0][0] = 0.0f;
    work.uv[0][1] = 0.0f;
    work.uv[1][0] = 0.0f;
    work.uv[1][1] = 1.0f;
    work.uv[2][0] = 1.0f;
    work.uv[2][1] = 0.0f;
    work.uv[3][0] = 1.0f;
    work.uv[3][1] = 1.0f;
    qcopy(position, source);
    FastVecSub(basis, g_camera_position_vec, position);
    vec_scale_to_length(basis, basis, 1.0f);
    FastVecCross(basis + 0x10, basis, (char *)up);
    vec_scale_to_length(basis + 0x10, basis + 0x10, 1.0f);
    FastVecCross(basis + 0x20, basis + 0x10, basis);
    FastVecScale(scaled, basis, distance);
    FastVecAdd(position, position, scaled);
    work.colors[3] = color;
    work.colors[2] = color;
    work.colors[1] = color;
    work.colors[0] = color;
    table = (char *)g_billboard_quad_table;
    p = &work;
    for (i = 3; i >= 0; i--) {
        FastVecScale(p, table, alpha);
        table += 0x10;
        transform_vector(p, p, basis);
        p += 0x10;
    }
    draw_world_quad(&work, 0, 0);
}
