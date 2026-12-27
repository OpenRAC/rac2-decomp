#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/text.h"
/* mesh_draw_four_signs_pal, the PAL copy of MeshDrawFourSigns: the same C, where wrap g_mesh_uv_scroll_rate (({e}) * 1.2f). */
/* mesh_draw_four_signs_pal needs -G8 (sda reads) and -frac2-sticky-volatile-refs:
 * retail leaves the slot of `jal font_queue_vu_state` empty because reorg's forward
 * search stops at qcopy's volatile asm, as in update_hero_moby and
 * gfx_draw_ribbon_strip (see tools/compiler/README.md).
 */
#include "structs/hero.h"
#include "structs/vector.h"
extern float g_mesh_uv_scroll __attribute__((sda)), g_mesh_uv_scroll_rate __attribute__((sda)), g_mesh_scale __attribute__((sda));
extern int g_mesh_effect_texture __attribute__((sda)), g_glint_effect_texture_a __attribute__((sda)), g_glint_effect_texture_b __attribute__((sda));
extern u32 g_mesh_alpha_bits __attribute__((sda));
extern int D_L00_001AF998_1[] __attribute__((sda)), D_L00_001AF9D0_1[] __attribute__((sda));
extern signed char D_L00_001AF9E8_1[] __attribute__((sda));
extern CameraSystem g_camera_l00 NOT_SDA;
extern float g_effect_mesh_vertices_a[][3], g_effect_mesh_vertices_b[][3];
extern float g_effect_mesh_uvs_a[][2], g_effect_mesh_uvs_b[][2];
extern u32 g_effect_mesh_colors_a[], g_effect_mesh_colors_b[];
static inline void MeshStorePoint(Vec3f *point, Vec4 *value)
{
    point->x = value->f[0];
    point->y = value->f[1];
    point->z = value->f[2];
}
/* Draws the four-sided glowing mesh that faces the camera, as eight flipped copies of two vertex
 * sets, fading with opacity. (PAL: 50 Hz timings) */
void mesh_draw_four_signs_pal(Moby *object, float opacity)
{
    Vec4 transform[4];
    Vec3f positions[148];
    float uv[148][2];
    Vec4 vertex;
    int alpha;
    unsigned char *origin;
    g_mesh_uv_scroll += ((g_mesh_uv_scroll_rate) * 1.2f);
    if (g_mesh_uv_scroll >= 7.0f) g_mesh_uv_scroll -= 7.0f;
    { u64 texture = GetEffectTextureDescriptor(g_mesh_effect_texture);
      origin = (unsigned char *)object->position;
      VU1_addGSregister(GS_REG_TEX0, texture); }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    font_queue_vu_state();
    FastVecSub(transform,g_camera_l00.pos,origin);
    vec_scale_to_length(transform,transform,1.0f);
    FastVecCross(&transform[1],transform,g_hero.gravity_dir);
    vec_scale_to_length(&transform[1],&transform[1],-1.0f);
    FastVecCross(&transform[2],&transform[1],transform);
    qcopy(&transform[3], origin);
    {
    int i;
    for (i=0;i<148;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = g_effect_mesh_vertices_a[i][1] * g_mesh_scale;
        vertex.f[2] = g_effect_mesh_vertices_a[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_a[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_a[i][0];
        if (g_effect_mesh_colors_a[i] & 0xFF000000) {
            alpha=FloatToInt(IntToFloat(D_L00_001AF9E8_1[7])*opacity);
            if (alpha < 1) alpha=1;
            alpha <<= 24;
            alpha |= g_mesh_alpha_bits;
            g_effect_mesh_colors_a[i] = alpha;
        } else g_effect_mesh_colors_a[i] = g_mesh_alpha_bits;
    }
    part_draw_glint_effect(g_glint_effect_texture_a,positions,g_glint_effect_texture_b,uv,1);
    }
    {
    int i;
    for (i=0;i<60;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = g_effect_mesh_vertices_b[i][1] * g_mesh_scale;
        vertex.f[2] = g_effect_mesh_vertices_b[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_b[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_b[i][0];
        if (g_effect_mesh_colors_b[i] & 0xFF000000) {
            alpha=FloatToInt(IntToFloat(D_L00_001AF9E8_1[7])*opacity);
            if (alpha < 1) alpha=1;
            alpha <<= 24;
            alpha |= g_mesh_alpha_bits;
            g_effect_mesh_colors_b[i] = alpha;
        } else g_effect_mesh_colors_b[i] = g_mesh_alpha_bits;
    }
    part_draw_glint_effect(D_L00_001AF998_1[1],positions,D_L00_001AF9D0_1[1],uv,1);
    }
    {
    int i;
    for (i=0;i<148;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = -g_effect_mesh_vertices_a[i][1] * g_mesh_scale;
        vertex.f[2] = g_effect_mesh_vertices_a[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_a[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_a[i][0];
    }
    part_draw_glint_effect(g_glint_effect_texture_a,positions,g_glint_effect_texture_b,uv,1);
    }
    {
    int i;
    for (i=0;i<60;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = -g_effect_mesh_vertices_b[i][1] * g_mesh_scale;
        vertex.f[2] = g_effect_mesh_vertices_b[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_b[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_b[i][0];
    }
    part_draw_glint_effect(D_L00_001AF998_1[1],positions,D_L00_001AF9D0_1[1],uv,1);
    }
    {
    int i;
    for (i=0;i<148;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = g_effect_mesh_vertices_a[i][1] * g_mesh_scale;
        vertex.f[2] = -g_effect_mesh_vertices_a[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_a[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_a[i][0];
    }
    part_draw_glint_effect(g_glint_effect_texture_a,positions,g_glint_effect_texture_b,uv,1);
    }
    {
    int i;
    for (i=0;i<60;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = g_effect_mesh_vertices_b[i][1] * g_mesh_scale;
        vertex.f[2] = -g_effect_mesh_vertices_b[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_b[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_b[i][0];
    }
    part_draw_glint_effect(D_L00_001AF998_1[1],positions,D_L00_001AF9D0_1[1],uv,1);
    }
    {
    int i;
    for (i=0;i<148;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = -g_effect_mesh_vertices_a[i][1] * g_mesh_scale;
        vertex.f[2] = -g_effect_mesh_vertices_a[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_a[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_a[i][0];
    }
    part_draw_glint_effect(g_glint_effect_texture_a,positions,g_glint_effect_texture_b,uv,1);
    }
    {
    int i;
    for (i=0;i<60;++i) {
        vertex.f[0] = 0.0f;
        vertex.f[1] = -g_effect_mesh_vertices_b[i][1] * g_mesh_scale;
        vertex.f[2] = -g_effect_mesh_vertices_b[i][0] * g_mesh_scale;
        vertex.f[3] = 1.0f;
        transform_vector(&vertex,&vertex,transform);
        MeshStorePoint(&positions[i], &vertex);
        uv[i][0] = g_effect_mesh_uvs_b[i][1] + g_mesh_uv_scroll;
        uv[i][1] = g_effect_mesh_uvs_b[i][0];
    }
    part_draw_glint_effect(D_L00_001AF998_1[1],positions,D_L00_001AF9D0_1[1],uv,1);
    }
}
