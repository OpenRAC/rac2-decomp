#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/text.h"
#include "game/particles.h"
#include "structs/orbit_spark.h"
#include "structs/world_quad.h"

/* gfx_draw_glow_sphere needs -fno-sched-interblock (config/cflags.txt): retail's inner-loop
   arms keep the index load common to both and the increments at the join. The basis pointer
   is taken before the first vector call: a frame address first used after a call is
   anchored behind it. */

extern int g_glow_sphere_texture __attribute__((sda));
extern float g_glow_sphere_scale __attribute__((sda));
extern float g_glow_sphere_inner_scale __attribute__((sda));
extern float g_glow_sphere_outer_ratio __attribute__((sda));
extern unsigned int g_glow_sphere_color __attribute__((sda));
extern CameraSystem g_camera_l00;
extern float g_nanotech_ball_points_l00[][3];
extern float g_nanotech_ball_vertices_l00[][4];
extern float g_nanotech_ball_uvs_l00[][2];
extern float g_nanotech_ball_scales_l00[][4];
extern short g_nanotech_ball_indices_l00[][4];

/* The quad draw_world_quad draws: four corners, their colours and texture coordinates, then the
   four GS register values it is drawn with. */
/* The record the owner points to at 0x68. */
typedef struct {
    char pad_00[8];
    unsigned int color;
    char pad_0C[0x24];
    float position[4];
} Context;

/* Builds a basis that faces the point at g_camera_eye_l00 from the owner's record, transforms the
   290 points of g_nanotech_ball_vertices_l00 through it and draws them as three strips in the record's
   colour, then draws 32 quads whose corners are g_nanotech_ball_scales_l00 points picked by g_nanotech_ball_indices_l00,
   corners 0-1 scaled by g_glow_sphere_inner_scale and corners 2-3 by that times g_glow_sphere_outer_ratio. */
/* Draws the glowing sphere effect: a ring of lit points facing the camera, then 32 soft quads around it. */
void gfx_draw_glow_sphere(Moby *owner)
{
    struct {
        WorldQuad quad;
        float basis[3][4];
        float position[4], delta[4], up[4], point[4];
        unsigned int colors[290];
    } frame __attribute__((aligned(16)));
    Context *ctx = owner->pvars;
    float (*basis)[4];
    unsigned int rgba, rim;
    int i, j, k;
    short *indices;
    float scale, scale2;

    frame.quad.tex0 = GetEffectTextureDescriptor(g_glow_sphere_texture);
    frame.quad.tex1 = GS_TEX1_SMOOTH;
    frame.quad.alpha = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    frame.quad.clamp = GS_CLAMP_REPEAT;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    qcopy(frame.position, ctx->position);
    frame.position[3] = 1.0f;
    basis = frame.basis;
    FastVecSub(frame.delta, g_camera_l00.pos, frame.position);
    vec_scale_to_length(basis[0], frame.delta, 1.0f);
    FastVecScale(frame.up, g_hero.gravity_dir, -1.0f);
    FastVecCross(basis[1], basis[0], frame.up);
    vec_scale_to_length(basis[1], basis[1], 1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);
    FastVecScale(basis[0], basis[0], g_glow_sphere_scale);
    FastVecScale(basis[1], basis[1], g_glow_sphere_scale);
    FastVecScale(basis[2], basis[2], g_glow_sphere_scale);
    rgba = g_glow_sphere_color | ctx->color;
    frame.quad.colors[3] = rgba;
    frame.quad.colors[2] = rgba;
    frame.quad.colors[1] = rgba;
    frame.quad.colors[0] = rgba;
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(g_glow_sphere_texture));
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_FBA, 0);
    font_queue_vu_state();
    for (j = 0; j < 290; j++) {
        transform_vector(frame.point, g_nanotech_ball_vertices_l00[j], frame.basis);
        g_nanotech_ball_points_l00[j][0] = frame.point[0];
        g_nanotech_ball_points_l00[j][1] = frame.point[1];
        g_nanotech_ball_points_l00[j][2] = frame.point[2];
        frame.colors[j] = frame.quad.colors[0];
    }
    part_draw_glint_effect(148, g_nanotech_ball_points_l00[0], frame.colors, g_nanotech_ball_uvs_l00[0], 1);
    part_draw_glint_effect(109, g_nanotech_ball_points_l00[146], &frame.colors[146], g_nanotech_ball_uvs_l00[146], 1);
    part_draw_glint_effect(36, g_nanotech_ball_points_l00[254], &frame.colors[254], g_nanotech_ball_uvs_l00[254], 1);

    frame.quad.tex0 = GetEffectTextureDescriptor(11);
    frame.quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    scale = g_glow_sphere_inner_scale;
    rim = ctx->color | 0x40000000;
    scale2 = scale * g_glow_sphere_outer_ratio;
    frame.quad.colors[3] = 0;
    frame.quad.colors[1] = rim;
    frame.quad.colors[0] = rim;
    frame.quad.colors[2] = 0;
    for (i = 0; i < 32; i++) {
        indices = g_nanotech_ball_indices_l00[i];
        for (j = 0; j < 4; j++) {
            k = indices[j];
            if (j >= 2)
                FastVecScale(frame.quad.corners[j], g_nanotech_ball_scales_l00[k], scale2);
            else
                FastVecScale(frame.quad.corners[j], g_nanotech_ball_scales_l00[k], scale);
        }
        frame.quad.uv[0][0] = 0.5f;
        frame.quad.uv[0][1] = 0.5f;
        frame.quad.uv[1][0] = 0.5f;
        frame.quad.uv[1][1] = 0.5f;
        frame.quad.uv[2][0] = 0.5f;
        frame.quad.uv[2][1] = 1.0f;
        frame.quad.uv[3][0] = 0.5f;
        frame.quad.uv[3][1] = 1.0f;
        draw_world_quad(&frame.quad, frame.basis, 0);
    }
}

extern char g_spark_slot_records[] __attribute__((nosda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ s32 unk_64;
} EffectDrawSlotSpritesP;

/* Walks the level's table of records and draws the two sprites of the record the owner
   holds, when that record is still free. The record's own field is the owner, the one
   after it says whether it is free. Without interblock scheduling the two skips stay likely
   branches. Each sprite's colour is its own local: one shared variable dies twice, becomes a
   global pseudo, and the shifted alpha no longer ties to its saved register. */
/* Draws two small sprites for each effect slot that belongs to this owner and is still active. */
void effect_draw_slot_sprites(char *owner)
{
    unsigned int firstRGB = 0x103080;
    unsigned int secondRGB = 0xFFFFFF;
    OrbitSpark *base = g_spark_slot_records;
    char *p = base->end;
    char *q = base;
    int i;
    int first_color;
    int second_color;
    float scroll;

    for (i = 29; i >= 0; p += 0xA0, i--, q += 0xA0) {
        if (((EffectDrawSlotSpritesP *)p)->unk_5C == (int)owner) {
            lightning_draw_curve(owner, q);
            if (((EffectDrawSlotSpritesP *)p)->unk_64 == 0) {
                first_color = math_random_int_range(0x50, 0x60);
                first_color = (int)(first_color << 24) | firstRGB;
                scroll = math_random_angle();
                gfx_draw_billboard_quad(p, 0x31, first_color, 1, 0.5f, 0.15f, scroll);
                second_color = math_random_int_range(0x50, 0x60);
                second_color = (int)(second_color << 24) | secondRGB;
                scroll = math_random_angle();
                gfx_draw_billboard_quad(p, 0x31, second_color, 1, 0.3f, 0.151f, scroll);
            }
        }
    }
}
