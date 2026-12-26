#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawWavyLinkStripVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} DrawWavyLinkStripVars;

/* -g is the file's reason to exist: its line labels give the second division below the two nops
   retail has in front of it, so the first division must stay on one line with its multiply. */

typedef struct {
    float pos[4][4];
    unsigned int color[4];
    float uv[4][2];
    unsigned long tag[4];
} WavyLinkStrip;
extern unsigned long GetEffectTextureDescriptor(int);
extern float FastVecLength(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastNormalizeAngle(float);
extern void draw_world_quad(void *, int, int);
extern char g_camera_l01_position[];
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Draws a wavy textured strip from the moby at data + 0x14 to this one, a quad per 0.2 units,
   with its width perpendicular to the view from D_L01_001B94C0. */
void DrawWavyLinkStrip(Moby *moby)
{
    WavyLinkStrip strip;
    float start[4] __attribute__((aligned(16)));
    float current[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float wave[4] __attribute__((aligned(16)));
    float view[4] __attribute__((aligned(16)));
    float width[4] __attribute__((aligned(16)));
    DrawWavyLinkStripVars *data;
    float distance, progress, step, phase, factor, timewave;
    float thickness = 0.05f;
    if (!moby) return;
    data = moby->pvars;
    if (!data) return;
    strip.tag[1] = GetEffectTextureDescriptor(15);
    strip.color[0] = strip.color[1] = strip.color[2] = strip.color[3] = 0x80808080;
    strip.tag[2] = 0xFF9000000260UL;
    strip.tag[0] = 5;
    strip.tag[3] = 0xFF00000044UL;
    strip.uv[0][0] = 0; strip.uv[0][1] = 0;
    strip.uv[1][0] = 1; strip.uv[1][1] = 0;
    strip.uv[2][0] = 0; strip.uv[2][1] = 1;
    strip.uv[3][0] = 1; strip.uv[3][1] = 1;
    moby_transform_joint_to_world(moby, 0, origin);
    qcopy(start, ((char *)data->unk_14) + 0x10);
    qcopy(current, start);
    FastVecSub(direction, origin, start);
    progress = 0;
    distance = FastVecLength(direction);
    qcopy(wave, direction);
    wave[2] -= 0.1f;
    FastVecCross(side, direction, wave);
    FastVecCross(up, direction, side);
    qcopy(strip.pos[0], start);
    qcopy(strip.pos[2], start);
    strip.pos[0][2] -= thickness;
    strip.pos[2][2] += thickness;
    factor = FastCos(FastNormalizeAngle(data->unk_18));
    while (progress < distance) {
        step = 0.2f;
        if (distance - progress < step) step = distance - progress;
        progress += step;
        phase = 3.1415927f; phase = progress * phase; timewave = FastSin(phase / distance);
        thickness = phase / data->unk_1C;
        thickness = FastNormalizeAngle(thickness);
        thickness = FastSin(thickness);
        thickness *= timewave;
        thickness *= factor;
        thickness *= data->unk_20;
        vec_scale_to_length(direction, direction, step);
        FastVecAdd(current, current, direction);
        qcopy(strip.pos[1], current);
        qcopy(strip.pos[3], current);
        FastVecSub(view, g_camera_l01_position, current);
        FastVecCross(width, view, direction);
        vec_scale_to_length(width, width, 0.05f);
        FastVecAdd(strip.pos[1], strip.pos[1], width);
        FastVecSub(strip.pos[3], strip.pos[3], width);
        vec_scale_to_length(wave, side, thickness);
        FastVecAdd(strip.pos[1], strip.pos[1], wave);
        FastVecAdd(strip.pos[3], strip.pos[3], wave);
        draw_world_quad(&strip, 0, 1);
        qcopy(start, current);
        qcopy(strip.pos[0], strip.pos[1]);
        qcopy(strip.pos[2], strip.pos[3]);
    }
}

