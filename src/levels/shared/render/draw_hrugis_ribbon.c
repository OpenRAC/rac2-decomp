#include "names.h"
/* Hrugis Cloud and Gorn variant of the colored polyline ribbon renderer (placed in levels 10 and 15).
 * It has its own unit because status_any_record_nonzero.c declares the function with another prototype for its caller. */
#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"
extern CameraSystem g_camera_l10;
/* Draws the ribbon (texture 14) and its camera-facing halo (texture 16) along
 * the point chain. Each colour carries its own alpha and fades to the bare
 * colour at both ends. The EE ABI independently orders integer and FP
 * arguments: count is a3, innerColor t0, outerColor t1, coreWidth f12,
 * width f13 and extend f14. */
void DrawHrugisRibbon(Vec4 *points, u32 alpha, u32 outerAlpha, float coreWidth, float width, float extend, int count, u32 innerColor, u32 outerColor) {
    WorldQuad core, halo;
    Vec4 normal, widthVector, eye, tangent, first, last, firstRay, lastRay, toEye, extension;
    float length, initialLength, haloLength, firstLength, lastLength;
    int i;
    u32 coreColor, haloColor;
    core.tex0 = GetEffectTextureDescriptor(14);
    coreColor = innerColor | (alpha << 24);
    core.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    core.tex1 = GS_TEX1_SMOOTH;
    core.clamp = GS_CLAMP_REPEAT;
    core.colors[3] = coreColor; core.colors[2] = coreColor;
    core.colors[1] = coreColor; core.colors[0] = coreColor;
    halo.tex0 = GetEffectTextureDescriptor(16);
    haloColor = outerColor | (outerAlpha << 24);
    halo.alpha = core.alpha; halo.tex1 = core.tex1; halo.clamp = core.clamp;
    halo.colors[3] = haloColor; halo.colors[2] = haloColor;
    halo.colors[1] = haloColor; halo.colors[0] = haloColor;
    halo.uv[0][0] = 0; halo.uv[0][1] = 0; halo.uv[1][0] = 0; halo.uv[1][1] = 1;
    halo.uv[2][0] = 1; halo.uv[2][1] = 0; halo.uv[3][0] = 1; halo.uv[3][1] = 1;
    core.uv[0][0] = 0; core.uv[0][1] = 0; core.uv[1][0] = 0; core.uv[1][1] = 1;
    core.uv[2][0] = 1; core.uv[2][1] = 0; core.uv[3][0] = 1; core.uv[3][1] = 1;
    FastVecSub(&eye, points, g_camera_l10.pos);
    FastVecSub(&tangent, points + 1, points);
    FastVecCross(&normal, &tangent, &eye);
    initialLength = FastVecLength(&normal);
    if (initialLength != 0) initialLength = 1.0f / initialLength;
    FastVecScale(&normal, &normal, coreWidth * initialLength);
    FastVecAdd(core.corners, points, &normal);
    FastVecSub(core.corners[1], points, &normal);
    for (i = 1; i < count - 1; i++) {
        /* The core loop declares its own zero constant, as in DrawScrollingRibbonWithFadedEnds. */
        float coreZero = 0.0f;

        FastVecSub(&eye, points + i, g_camera_l10.pos);
        FastVecSub(&tangent, points + i + 1, points + i);
        FastVecCross(&normal, &tangent, &eye);
        length = FastVecLength(&normal);
        if (length != coreZero) length = 1.0f / length;
        FastVecScale(&normal, &normal, coreWidth * length);
        FastVecAdd(core.corners[2], points + i, &normal);
        FastVecSub(core.corners[3], points + i, &normal);
        if (i == 1) { core.colors[1] = innerColor; core.colors[0] = innerColor; }
        /* Retail compares with the loop bound itself, so this variant never sets the end colours. */
        else if (i == count - 1) { core.colors[3] = innerColor; core.colors[2] = innerColor; }
        else if (i == 2) { core.colors[1] = coreColor; core.colors[0] = coreColor; }
        draw_world_quad(&core, 0, 0);
        qcopy(core.corners, core.corners[2]); qcopy(core.corners[1], core.corners[3]);
    }
    for (i = 0; i < count - 1; i++) {
        FastVecSub(&firstRay, points + i, g_camera_l10.pos);
        FastVecSub(&lastRay, points + i + 1, g_camera_l10.pos);
        firstLength = FastVecLength(&firstRay);
        lastLength = FastVecLength(&lastRay);
        if (lastLength < firstLength) {
            if (lastLength == 0) { qcopy(&lastRay, &firstRay); }
            else FastVecScale(&lastRay, &lastRay, firstLength / lastLength);
        } else if (firstLength == 0) { qcopy(&firstRay, &lastRay); }
        else FastVecScale(&firstRay, &firstRay, lastLength / firstLength);
        FastVecAdd(&first, g_camera_l10.pos, &firstRay);
        FastVecAdd(&last, g_camera_l10.pos, &lastRay);
        FastVecSub(&tangent, &last, &first);
        FastVecScale(&extension, &tangent, extend);
        FastVecSub(&first, &first, &extension);
        FastVecAdd(&last, &last, &extension);
        FastVecSub(&toEye, g_camera_l10.pos, &first);
        FastVecCross(&normal, &toEye, &tangent);
        haloLength = FastVecLength(&normal);
        if (haloLength != 0) haloLength = 1.0f / haloLength;
        FastVecScale(&widthVector, &normal, width * haloLength);
        FastVecAdd(halo.corners, &first, &widthVector);
        FastVecSub(halo.corners[1], &first, &widthVector);
        FastVecAdd(halo.corners[2], &last, &widthVector);
        FastVecSub(halo.corners[3], &last, &widthVector);
        if (i == 0) { halo.colors[1] = outerColor; halo.colors[0] = outerColor; }
        else if (i == count - 2) { halo.colors[3] = outerColor; halo.colors[2] = outerColor; }
        else if (i == 1) { halo.colors[1] = haloColor; halo.colors[0] = haloColor; }
        draw_world_quad(&halo, 0, 0);
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
