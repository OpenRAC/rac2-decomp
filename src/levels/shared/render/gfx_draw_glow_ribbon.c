#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw11Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x14];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad_40[0x40];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x14];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0xC];
    /* 0xAC */ f32 width;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x18];
    /* 0xCC */ f32 phase_width;
    /* 0xD0 */ f32 unk_D0;
} GfxDraw11Vars;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) RibbonVector;
extern void part_l03_init_effect_record(unsigned char *, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float math_fabs(float);
extern int FastTweenColor(float, int, int);
extern float math_lerp_float(float, float, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void draw_world_quad(void *, int, int);
extern void VU1_addGSregister(int, unsigned long long);
extern RibbonVector g_glow_ribbon_offset;
extern RibbonVector g_camera_pose_buffer;

/* Draws a glowing ribbon through a list of points: a bright inner strip with a wider glow, brighter where a pulse passes. */
void gfx_draw_glow_ribbon(Moby *object, RibbonVector *points, int count,
                      int colorA, int colorB, int glowA, int glowB,
                      float innerA, float innerB, float outerA, float outerB, float extension) {
    GfxDraw11Vars *state = object->pvars;
    RibbonVector view;
    WorldQuad outer, inner;
    RibbonVector direction, side, origin, offset;
    float phase = 0.0f;
    float startBlend, endBlend, delta, distance, width, length;
    float startInner, endInner, startOuter, endOuter;
    int startColor, endColor, startGlow, endGlow;
    int i, j;
    float *uv;
    part_l03_init_effect_record((unsigned char *)&inner, state->unk_9C, 1, colorA);
    inner.clamp = 0;
    for (uv = ((float *)inner.uv[0]), j = 3; j >= 0; j--, uv += 2)
        *uv += state->unk_84;
    part_l03_init_effect_record((unsigned char *)&outer, state->unk_80, 1, glowA);
    outer.clamp = 0;
    qcopy(&origin, object->position);
    origin.z += 1.1f;
    if (object->state == 3) {
        float phaseWidth = state->phase_width;
        phase = (phaseWidth + phaseWidth + 1.0f) * (1.0f - (float)state->unk_24 / (float)state->unk_1C) - phaseWidth;
        if (1.0f - phaseWidth < phase && (state->unk_3C & 2)) {
            vec_scale_to_length(&offset, &g_glow_ribbon_offset, state->unk_D0);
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
            if (math_fabs(delta) < state->phase_width)
                startBlend = 1.0f - math_fabs(delta) / state->phase_width;
            FastVecSub(&offset, &origin, &points[i + 1]);
            distance = FastVecLength(&offset) * 0.9090909f;
            delta = phase - distance;
            if (math_fabs(delta) < state->phase_width)
                endBlend = 1.0f - math_fabs(delta) / state->phase_width;
        } else if (object->state == 2) {
            FastVecSub(&offset, &origin, &points[i]);
            distance = FastVecLength(&offset) * 0.9090909f;
            if (distance < state->phase_width)
                startBlend = (1.0f - distance / state->phase_width) *
                             (1.0f - (float)state->unk_24 / (float)state->unk_18);
            FastVecSub(&offset, &origin, &points[i + 1]);
            distance = FastVecLength(&offset) * 0.9090909f;
            if (distance < state->phase_width)
                endBlend = 1.0f - distance / state->phase_width;
        }
        width = 1.0f;
        startColor = FastTweenColor(startBlend, colorA, colorB);
        startGlow = FastTweenColor(startBlend, glowA, glowB);
        startInner = math_lerp_float(innerA, innerB, startBlend);
        startOuter = math_lerp_float(outerA, outerB, startBlend);
        endColor = FastTweenColor(endBlend, colorA, colorB);
        endGlow = FastTweenColor(endBlend, glowA, glowB);
        endInner = math_lerp_float(innerA, innerB, endBlend);
        endOuter = math_lerp_float(outerA, outerB, endBlend);
        if (state->unk_3C & 4) {
            float reach;
            FastVecSub(&direction, &points[i], &origin);
            reach = FastVecLength(&direction);
            if (reach < state->unk_B0)
                width = state->width * (1.0f - reach / state->unk_B0) + 1.0f;
        }
        FastVecSub(&view, &points[i], &g_camera_pose_buffer);
        FastVecSub(&direction, &points[i + 1], &points[i]);
        length = FastVecLength(&direction);
        FastVecCross(&side, &direction, &view);
        inner.colors[0] = inner.colors[1] = inner.colors[2] = inner.colors[3] = startColor;
        vec_scale_to_length(&side, &side, width * startInner * length);
        FastVecAdd((RibbonVector *)inner.corners[0], &points[i], &side);
        FastVecSub((RibbonVector *)inner.corners[1], &points[i], &side);
        inner.colors[0] = inner.colors[1] = inner.colors[2] = inner.colors[3] = endColor;
        vec_scale_to_length(&side, &side, width * endInner * length);
        FastVecAdd((RibbonVector *)inner.corners[2], &points[i + 1], &side);
        FastVecSub((RibbonVector *)inner.corners[3], &points[i + 1], &side);
        draw_world_quad(&inner, 0, 0);
        outer.colors[0] = outer.colors[1] = outer.colors[2] = outer.colors[3] = startGlow;
        vec_scale_to_length(&side, &side, width * startOuter * length);
        FastVecAdd((RibbonVector *)outer.corners[0], &points[i], &side);
        FastVecSub((RibbonVector *)outer.corners[1], &points[i], &side);
        outer.colors[0] = outer.colors[1] = outer.colors[2] = outer.colors[3] = endGlow;
        vec_scale_to_length(&side, &side, width * endOuter * length);
        FastVecAdd((RibbonVector *)outer.corners[2], &points[i + 1], &side);
        FastVecSub((RibbonVector *)outer.corners[3], &points[i + 1], &side);
        FastVecScale(&direction, &direction, extension);
        FastVecSub((RibbonVector *)outer.corners[0], (RibbonVector *)outer.corners[0], &direction);
        FastVecSub((RibbonVector *)outer.corners[1], (RibbonVector *)outer.corners[1], &direction);
        FastVecAdd((RibbonVector *)outer.corners[2], (RibbonVector *)outer.corners[2], &direction);
        FastVecAdd((RibbonVector *)outer.corners[3], (RibbonVector *)outer.corners[3], &direction);
        draw_world_quad(&outer, 0, 0);
    }
    VU1_addGSregister(0x47, 0x5360B);
}
