#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/text.h"
#include "game/particles.h"
#include "vector_math.h"
/* Adapted from OpenRAC rac1-decomp, GPL-3.0, heavy_interceptor_and_turrets.c,
 * Revision a23a07114bae7547adffb442b0f23fc295a48238,
 * draw_blarg_heavy_interceptor_light_ring. The four-row frame, 82 XYZ
 * vertices, 84 colors and temporary vector agree with the measured RAC2
 * frame; source tables retain incomplete outer extents.
 */
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LightRingVars {
    /* 0x00 */ u8 pad_00[0x340];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x20];
    /* 0x370 */ f32 unk_370[4];
    /* 0x380 */ u8 pad_380[0xA2];
    /* 0x422 */ s16 unk_422;
} LightRingVars;

extern void beam_draw_tip_glow(char *);
extern CameraSystem g_camera_l09;
extern int g_light_ring_point_count __attribute__((sda));
extern float g_light_ring_points[][3];
extern u32 g_color_pulse_colors[];
extern char g_light_ring_uvs[];

/* Draws the object's ring of lights facing the camera, once on each side. */
void light_ring_draw(Moby *moby) {
    LightRingVars *vars = moby->pvars;
    struct {
        float mat[4][4]; /* camera-facing frame */
        float verts[82][3]; /* ring vertices transformed by mat */
    } frame;
    u32 colors[84];
    float point[4];
    int i;
    int j;

    beam_draw_tip_glow(moby);
    qcopy(frame.mat[0], vars->unk_340);
    FastVecSub(frame.mat[2], vars->unk_370, g_camera_l09.pos);
    FastVecCross(frame.mat[1], frame.mat[0], frame.mat[2]);
    vec_scale_to_length(frame.mat[1], frame.mat[1], 1.0f);
    FastVecCross(frame.mat[2], frame.mat[1], frame.mat[0]);
    qcopy(frame.mat[3], vars->unk_370);
    frame.mat[3][3] = 1.0f;
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(0x16));
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_EDGE);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_FBA, 0);
    font_queue_vu_state();
    for (i = 0; i < g_light_ring_point_count; i++) {
        float *src = g_light_ring_points[i];
        float *out = frame.verts[i];
        point[0] = src[0];
        point[1] = src[1];
        point[2] = src[2];
        point[3] = 1.0f;
        transform_vector(point, point, frame.mat);
        out[0] = point[0];
        out[1] = point[1];
        out[2] = point[2];
        if (vars->unk_422 != 0) {
            colors[i] = g_color_pulse_colors[i] & 0xFF0000FF;
        }
    }
    if (vars->unk_422 != 0) {
        part_draw_glint_effect(g_light_ring_point_count, frame.verts, colors, g_light_ring_uvs, 1);
    } else {
        part_draw_glint_effect(g_light_ring_point_count, frame.verts, g_color_pulse_colors, g_light_ring_uvs, 1);
    }
    FastVecScale(frame.mat[1], frame.mat[1], -1.0f);
    FastVecScale(frame.mat[2], frame.mat[2], -1.0f);
    for (j = 0; j < g_light_ring_point_count; j++) {
        float *out = frame.verts[j];
        float *src = g_light_ring_points[j];
        point[0] = src[0];
        point[1] = src[1];
        point[2] = src[2];
        point[3] = 1.0f;
        transform_vector(point, point, frame.mat);
        out[0] = point[0];
        out[1] = point[1];
        out[2] = point[2];
    }
    if (vars->unk_422 != 0) {
        part_draw_glint_effect(g_light_ring_point_count, frame.verts, colors, g_light_ring_uvs, 1);
    } else {
        part_draw_glint_effect(g_light_ring_point_count, frame.verts, g_color_pulse_colors, g_light_ring_uvs, 1);
    }
}
