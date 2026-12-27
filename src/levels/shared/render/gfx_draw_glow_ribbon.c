#include "common.h"
#include "pvars/timed_effect.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/hero.h"

extern Vec4A g_glow_ribbon_offset;
extern CameraSystem g_camera_l03;

/* Draws a glowing ribbon through a list of points: a bright inner strip with a wider glow, brighter where a pulse passes. */
void gfx_draw_glow_ribbon(Moby *object, Vec4A *points, int count,
                      int colorA, int colorB, int glowA, int glowB,
                      float innerA, float innerB, float outerA, float outerB, float extension) {
    TimedEffectVars *state = object->pvars;
    Vec4A view;
    WorldQuad outer, inner;
    Vec4A direction, side, origin, offset;
    float phase = 0.0f;
    float startBlend, endBlend, delta, distance, width, length;
    float startInner, endInner, startOuter, endOuter;
    int startColor, endColor, startGlow, endGlow;
    int i, j;
    float *uv;
    hit_info_init_l03((unsigned char *)&inner, state->core_texture, 1, colorA);
    inner.clamp = GS_CLAMP_REPEAT;
    for (uv = ((float *)inner.uv[0]), j = 3; j >= 0; j--, uv += 2)
        *uv += state->cycle;
    hit_info_init_l03((unsigned char *)&outer, state->glow_texture, 1, glowA);
    outer.clamp = GS_CLAMP_REPEAT;
    qcopy(&origin, object->position);
    origin.z += 1.1f;
    if (object->state == 3) {
        float phaseWidth = state->pulse_width;
        phase = (phaseWidth + phaseWidth + 1.0f) * (1.0f - (float)state->timer / (float)state->pulse_time) - phaseWidth;
        if (1.0f - phaseWidth < phase && (state->flags & 2)) {
            vec_scale_to_length(&offset, &g_glow_ribbon_offset, state->side_offset);
            FastVecAdd(object->position, state, &offset);
        }
    }
    for (i = 0; i < count - 1; i++) {
        startBlend = 0.0f;
        endBlend = 0.0f;
        if (object->state == 3) {
            FastVecSub(&offset, &origin, &points[i]);
            distance = FastVecLength(&offset) * 0.9090909f;
            delta = phase - distance;
            if (math_fabs(delta) < state->pulse_width)
                startBlend = 1.0f - math_fabs(delta) / state->pulse_width;
            FastVecSub(&offset, &origin, &points[i + 1]);
            distance = FastVecLength(&offset) * 0.9090909f;
            delta = phase - distance;
            if (math_fabs(delta) < state->pulse_width)
                endBlend = 1.0f - math_fabs(delta) / state->pulse_width;
        } else if (object->state == 2) {
            FastVecSub(&offset, &origin, &points[i]);
            distance = FastVecLength(&offset) * 0.9090909f;
            if (distance < state->pulse_width)
                startBlend = (1.0f - distance / state->pulse_width) *
                             (1.0f - (float)state->timer / (float)state->charge_time);
            FastVecSub(&offset, &origin, &points[i + 1]);
            distance = FastVecLength(&offset) * 0.9090909f;
            if (distance < state->pulse_width)
                endBlend = 1.0f - distance / state->pulse_width;
        }
        width = 1.0f;
        startColor = FastTweenColor(colorA, colorB, startBlend);
        startGlow = FastTweenColor(glowA, glowB, startBlend);
        startInner = math_lerp_float(innerA, innerB, startBlend);
        startOuter = math_lerp_float(outerA, outerB, startBlend);
        endColor = FastTweenColor(colorA, colorB, endBlend);
        endGlow = FastTweenColor(glowA, glowB, endBlend);
        endInner = math_lerp_float(innerA, innerB, endBlend);
        endOuter = math_lerp_float(outerA, outerB, endBlend);
        if (state->flags & 4) {
            float reach;
            FastVecSub(&direction, &points[i], &origin);
            reach = FastVecLength(&direction);
            if (reach < state->swell_reach)
                width = state->swell * (1.0f - reach / state->swell_reach) + 1.0f;
        }
        FastVecSub(&view, &points[i], g_camera_l03.pos);
        FastVecSub(&direction, &points[i + 1], &points[i]);
        length = FastVecLength(&direction);
        FastVecCross(&side, &direction, &view);
        inner.colors[0] = inner.colors[1] = inner.colors[2] = inner.colors[3] = startColor;
        vec_scale_to_length(&side, &side, width * startInner * length);
        FastVecAdd((Vec4A *)inner.corners[0], &points[i], &side);
        FastVecSub((Vec4A *)inner.corners[1], &points[i], &side);
        inner.colors[0] = inner.colors[1] = inner.colors[2] = inner.colors[3] = endColor;
        vec_scale_to_length(&side, &side, width * endInner * length);
        FastVecAdd((Vec4A *)inner.corners[2], &points[i + 1], &side);
        FastVecSub((Vec4A *)inner.corners[3], &points[i + 1], &side);
        draw_world_quad(&inner, 0, 0);
        outer.colors[0] = outer.colors[1] = outer.colors[2] = outer.colors[3] = startGlow;
        vec_scale_to_length(&side, &side, width * startOuter * length);
        FastVecAdd((Vec4A *)outer.corners[0], &points[i], &side);
        FastVecSub((Vec4A *)outer.corners[1], &points[i], &side);
        outer.colors[0] = outer.colors[1] = outer.colors[2] = outer.colors[3] = endGlow;
        vec_scale_to_length(&side, &side, width * endOuter * length);
        FastVecAdd((Vec4A *)outer.corners[2], &points[i + 1], &side);
        FastVecSub((Vec4A *)outer.corners[3], &points[i + 1], &side);
        FastVecScale(&direction, &direction, extension);
        FastVecSub((Vec4A *)outer.corners[0], (Vec4A *)outer.corners[0], &direction);
        FastVecSub((Vec4A *)outer.corners[1], (Vec4A *)outer.corners[1], &direction);
        FastVecAdd((Vec4A *)outer.corners[2], (Vec4A *)outer.corners[2], &direction);
        FastVecAdd((Vec4A *)outer.corners[3], (Vec4A *)outer.corners[3], &direction);
        draw_world_quad(&outer, 0, 0);
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
