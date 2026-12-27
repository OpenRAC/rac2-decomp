#include "names.h"
/* Adapted from OpenRAC/rac1-decomp walloper_and_beam_effects.c (GPL-3.0):
 * draw_scrolling_ribbon_colored, after func_L00_003973E8 in this repository.
 */
#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera_l00;
extern float g_ribbon_core_scroll_u __attribute__((sda));
extern float g_ribbon_width_scale __attribute__((sda));
extern int g_ribbon_l00_core_texture_2 __attribute__((sda));
extern int g_ribbon_l00_halo_texture_2 __attribute__((sda));
extern int g_ribbon_l00_core_color_3 __attribute__((sda));

/* Draws the narrow ribbon and its camera-facing halo along the point chain.
 * The core takes its colour from g_ribbon_l00_core_color_3 with alpha coreAlpha; the halo
 * is haloRgb with alpha haloAlpha, fading to haloRgb alone at both ends. */
void DrawScrollingRibbonColored(Vec4 *points, int coreAlpha, int haloAlpha, float unused, float width,
                       float extend, int count, int haloRgb)
{
    WorldQuad core, halo;
    Vec4 normal, widthVector, eye, tangent, first, last, firstRay, lastRay, toEye, extension;
    float length, initialLength, haloLength, firstLength, lastLength;
    int i;
    int coreColor, haloColor;

    core.tex0 = GetEffectTextureDescriptor(g_ribbon_l00_core_texture_2);
    coreColor = g_ribbon_l00_core_color_3 | (coreAlpha << 24);
    core.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    core.tex1 = GS_TEX1_SMOOTH;
    core.clamp = GS_CLAMP_REPEAT;
    core.colors[3] = coreColor;
    core.colors[2] = coreColor;
    core.colors[1] = coreColor;
    core.colors[0] = coreColor;

    halo.tex0 = GetEffectTextureDescriptor(g_ribbon_l00_halo_texture_2);
    haloColor = haloRgb | (haloAlpha << 24);
    halo.alpha = core.alpha;
    halo.tex1 = core.tex1;
    halo.clamp = core.clamp;
    halo.colors[3] = haloColor;
    halo.colors[2] = haloColor;
    halo.colors[1] = haloColor;
    halo.colors[0] = haloColor;
    halo.uv[0][0] = 0;
    halo.uv[0][1] = 0;
    halo.uv[1][0] = 0;
    halo.uv[1][1] = 1;
    halo.uv[2][0] = 1;
    halo.uv[2][1] = 0;
    halo.uv[3][0] = 1;
    halo.uv[3][1] = 1;

    core.uv[0][0] = g_ribbon_core_scroll_u;
    core.uv[0][1] = 0;
    core.uv[1][0] = g_ribbon_core_scroll_u;
    core.uv[1][1] = 1;
    core.uv[2][0] = g_ribbon_core_scroll_u + 1.0f;
    core.uv[2][1] = 0;
    core.uv[3][0] = g_ribbon_core_scroll_u + 1.0f;
    core.uv[3][1] = 1;

    FastVecSub(&eye, points, g_camera_l00.pos);
    FastVecSub(&tangent, points + 1, points);
    FastVecCross(&normal, &tangent, &eye);
    initialLength = FastVecLength(&normal);
    if (initialLength != 0)
        initialLength = 1.0f / initialLength;
    FastVecScale(&normal, &normal, g_ribbon_width_scale * initialLength);
    FastVecAdd(core.corners, points, &normal);
    FastVecSub(core.corners[1], points, &normal);

    for (i = 1; i < count - 1; i++) {
        FastVecSub(&eye, points + i, g_camera_l00.pos);
        FastVecSub(&tangent, points + i + 1, points + i);
        FastVecCross(&normal, &tangent, &eye);
        length = FastVecLength(&normal);
        if (length != 0)
            length = 1.0f / length;
        FastVecScale(&normal, &normal, g_ribbon_width_scale * length);
        FastVecAdd(core.corners[2], points + i, &normal);
        FastVecSub(core.corners[3], points + i, &normal);
        if (i == 1) {
            core.colors[1] = g_ribbon_l00_core_color_3;
            core.colors[0] = g_ribbon_l00_core_color_3;
        } else if (i == count - 2) {
            core.colors[3] = g_ribbon_l00_core_color_3;
            core.colors[2] = g_ribbon_l00_core_color_3;
        } else if (i == 2) {
            core.colors[1] = coreColor;
            core.colors[0] = coreColor;
        }
        draw_world_quad(&core, 0, 0);
        qcopy(core.corners, core.corners[2]);
        qcopy(core.corners[1], core.corners[3]);
    }

    for (i = 0; i < count - 1; i++) {
        FastVecSub(&firstRay, points + i, g_camera_l00.pos);
        FastVecSub(&lastRay, points + i + 1, g_camera_l00.pos);
        firstLength = FastVecLength(&firstRay);
        lastLength = FastVecLength(&lastRay);
        if (lastLength < firstLength) {
            if (lastLength == 0)
                qcopy(&lastRay, &firstRay);
            else
                FastVecScale(&lastRay, &lastRay, firstLength / lastLength);
        } else if (firstLength == 0) {
            qcopy(&firstRay, &lastRay);
        } else {
            FastVecScale(&firstRay, &firstRay, lastLength / firstLength);
        }
        FastVecAdd(&first, g_camera_l00.pos, &firstRay);
        FastVecAdd(&last, g_camera_l00.pos, &lastRay);
        FastVecSub(&tangent, &last, &first);
        FastVecScale(&extension, &tangent, extend);
        FastVecSub(&first, &first, &extension);
        FastVecAdd(&last, &last, &extension);
        FastVecSub(&toEye, g_camera_l00.pos, &first);
        FastVecCross(&normal, &toEye, &tangent);
        haloLength = FastVecLength(&normal);
        if (haloLength != 0)
            haloLength = 1.0f / haloLength;
        FastVecScale(&widthVector, &normal, width * haloLength);
        FastVecAdd(halo.corners, &first, &widthVector);
        FastVecSub(halo.corners[1], &first, &widthVector);
        FastVecAdd(halo.corners[2], &last, &widthVector);
        FastVecSub(halo.corners[3], &last, &widthVector);
        if (i == 0) {
            halo.colors[1] = haloRgb;
            halo.colors[0] = haloRgb;
        } else if (i == count - 2) {
            halo.colors[3] = haloRgb;
            halo.colors[2] = haloRgb;
        } else if (i == 1) {
            halo.colors[1] = haloColor;
            halo.colors[0] = haloColor;
        }
        draw_world_quad(&halo, 0, 0);
    }

    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
