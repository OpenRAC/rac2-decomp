#include "common.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern char g_camera_l00_position[];
extern float g_ribbon_core_scroll_u_alt __attribute__((sda));
extern int g_core_effect_texture_id __attribute__((sda));
extern int g_halo_effect_texture_id __attribute__((sda));
extern u32 g_ribbon_core_color_alt __attribute__((sda));
extern u32 g_ribbon_l00_halo_color_3 __attribute__((sda));

/* Draws the narrow ribbon and its camera-facing halo along the point chain.
 * The EE ABI orders the integer and FP banks independently: count is a3,
 * and coreWidth, width and extend are f12, f13 and f14. */
void DrawScrollingRibbonWithFadedEnds(Vec4 *points, u32 alpha, u32 outerAlpha, float coreWidth, float width, float extend, int count)
{
    WorldQuad core, halo;
    Vec4 normal, widthVector, eye, tangent, first, last, firstRay, lastRay, toEye, extension;
    float length, initialLength, haloLength, firstLength, lastLength;
    int i;
    u32 coreColor, haloColor;
    /* Separate zero constants for the setup and for each loop. */
    const float zero = 0.0f;

    core.tex0 = GetEffectTextureDescriptor(g_core_effect_texture_id);
    coreColor = g_ribbon_core_color_alt | (alpha << 24);
    core.alpha = 0x8000000048ULL;
    core.tex1 = 0xFF9000000260ULL;
    core.clamp = GS_CLAMP_REPEAT;
    core.colors[3] = coreColor;
    core.colors[2] = coreColor;
    core.colors[1] = coreColor;
    core.colors[0] = coreColor;

    halo.tex0 = GetEffectTextureDescriptor(g_halo_effect_texture_id);
    halo.alpha = core.alpha;
    halo.tex1 = core.tex1;
    halo.clamp = core.clamp;
    haloColor = g_ribbon_l00_halo_color_3 | (outerAlpha << 24);
    halo.colors[3] = haloColor;
    halo.colors[2] = haloColor;
    halo.colors[1] = haloColor;
    halo.colors[0] = haloColor;

    halo.uv[0][0] = zero;
    halo.uv[0][1] = zero;
    halo.uv[1][0] = zero;
    halo.uv[1][1] = 1;
    halo.uv[2][0] = 1;
    halo.uv[2][1] = zero;
    halo.uv[3][0] = 1;
    halo.uv[3][1] = 1;

    core.uv[0][0] = g_ribbon_core_scroll_u_alt;
    core.uv[0][1] = zero;
    core.uv[1][0] = g_ribbon_core_scroll_u_alt;
    core.uv[1][1] = 1;
    core.uv[2][0] = g_ribbon_core_scroll_u_alt + 1.0f;
    core.uv[2][1] = zero;
    core.uv[3][0] = g_ribbon_core_scroll_u_alt + 1.0f;
    core.uv[3][1] = 1;

    FastVecSub(&eye, points, g_camera_l00_position);
    FastVecSub(&tangent, points + 1, points);
    FastVecCross(&normal, &tangent, &eye);
    initialLength = FastVecLength(&normal);
    if (initialLength != zero)
        initialLength = 1.0f / initialLength;
    FastVecScale(&normal, &normal, coreWidth * initialLength);
    FastVecAdd(core.corners, points, &normal);
    FastVecSub(core.corners[1], points, &normal);

    for (i = 1; i < count - 1; i++) {
        float coreZero = 0.0f;

        FastVecSub(&eye, points + i, g_camera_l00_position);
        FastVecSub(&tangent, points + i + 1, points + i);
        FastVecCross(&normal, &tangent, &eye);
        length = FastVecLength(&normal);
        if (length != coreZero)
            length = 1.0f / length;
        FastVecScale(&normal, &normal, coreWidth * length);
        FastVecAdd(core.corners[2], points + i, &normal);
        FastVecSub(core.corners[3], points + i, &normal);

        if (i == 1) {
            core.colors[1] = g_ribbon_core_color_alt;
            core.colors[0] = g_ribbon_core_color_alt;
        } else if (i == count - 2) {
            core.colors[3] = g_ribbon_core_color_alt;
            core.colors[2] = g_ribbon_core_color_alt;
        } else if (i == 2) {
            core.colors[1] = coreColor;
            core.colors[0] = coreColor;
        }

        draw_world_quad(&core, 0, 0);
        qcopy(core.corners, core.corners[2]);
        qcopy(core.corners[1], core.corners[3]);
    }

    for (i = 0; i < count - 1; i++) {
        float haloZero = 0.0f;

        FastVecSub(&firstRay, points + i, g_camera_l00_position);
        FastVecSub(&lastRay, points + i + 1, g_camera_l00_position);
        firstLength = FastVecLength(&firstRay);
        lastLength = FastVecLength(&lastRay);
        if (lastLength < firstLength) {
            if (lastLength == haloZero)
                qcopy(&lastRay, &firstRay);
            else
                FastVecScale(&lastRay, &lastRay, firstLength / lastLength);
        } else {
            if (firstLength == haloZero)
                qcopy(&firstRay, &lastRay);
            else
                FastVecScale(&firstRay, &firstRay, lastLength / firstLength);
        }

        FastVecAdd(&first, g_camera_l00_position, &firstRay);
        FastVecAdd(&last, g_camera_l00_position, &lastRay);
        FastVecSub(&tangent, &last, &first);
        FastVecScale(&extension, &tangent, extend);
        FastVecSub(&first, &first, &extension);
        FastVecAdd(&last, &last, &extension);

        FastVecSub(&toEye, g_camera_l00_position, &first);
        FastVecCross(&normal, &toEye, &tangent);
        haloLength = FastVecLength(&normal);
        if (haloLength != haloZero)
            haloLength = 1.0f / haloLength;
        FastVecScale(&widthVector, &normal, width * haloLength);
        FastVecAdd(halo.corners, &first, &widthVector);
        FastVecSub(halo.corners[1], &first, &widthVector);
        FastVecAdd(halo.corners[2], &last, &widthVector);
        FastVecSub(halo.corners[3], &last, &widthVector);

        if (i == 0) {
            halo.colors[1] = g_ribbon_l00_halo_color_3;
            halo.colors[0] = g_ribbon_l00_halo_color_3;
        } else if (i == count - 2) {
            halo.colors[3] = g_ribbon_l00_halo_color_3;
            halo.colors[2] = g_ribbon_l00_halo_color_3;
        } else if (i == 1) {
            halo.colors[1] = haloColor;
            halo.colors[0] = haloColor;
        }

        draw_world_quad(&halo, 0, 0);
    }

    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
