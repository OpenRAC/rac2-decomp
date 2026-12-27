#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/world_quad.h"
#include "pvars/wavy_link.h"

/* -g is the file's reason to exist: its line labels give the second division below the two nops
   retail has in front of it, so the first division must stay on one line with its multiply. */

extern char g_wavy_link_strip_view_position[];

/* Draws a wavy textured strip from the moby at data + 0x14 to this one, a quad per 0.2 units,
   with its width perpendicular to the view from g_wavy_link_strip_view_position. */
void gfx_draw_wavy_link_strip(Moby *m)
{
    WorldQuad strip;
    float start[4] __attribute__((aligned(16)));
    float current[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));
    float wave[4] __attribute__((aligned(16)));
    float view[4] __attribute__((aligned(16)));
    float width[4] __attribute__((aligned(16)));
    WavyLinkVars *data;
    float distance, progress, step, phase, factor, timewave;
    float thickness = 0.05f;
    if (!m) return;
    data = m->pvars;
    if (!data) return;
    strip.tex0 = GetEffectTextureDescriptor(15);
    strip.colors[0] = strip.colors[1] = strip.colors[2] = strip.colors[3] = 0x80808080;
    strip.tex1 = GS_TEX1_SMOOTH;
    strip.clamp = GS_CLAMP_EDGE;
    strip.alpha = 0xFF00000044UL;
    strip.uv[0][0] = 0; strip.uv[0][1] = 0;
    strip.uv[1][0] = 1; strip.uv[1][1] = 0;
    strip.uv[2][0] = 0; strip.uv[2][1] = 1;
    strip.uv[3][0] = 1; strip.uv[3][1] = 1;
    moby_transform_joint_to_world(m, 0, origin);
    qcopy(start, *(char **)(&data->target) + 0x10);
    qcopy(current, start);
    FastVecSub(direction, origin, start);
    progress = 0;
    distance = FastVecLength(direction);
    qcopy(wave, direction);
    wave[2] -= 0.1f;
    FastVecCross(side, direction, wave);
    FastVecCross(up, direction, side);
    qcopy(strip.corners[0], start);
    qcopy(strip.corners[2], start);
    strip.corners[0][2] -= thickness;
    strip.corners[2][2] += thickness;
    factor = FastCos(FastNormalizeAngle(data->angle));
    while (progress < distance) {
        step = 0.2f;
        if (distance - progress < step) step = distance - progress;
        progress += step;
        phase = PI; phase = progress * phase; timewave = FastSin(phase / distance);
        thickness = phase / data->length;
        thickness = FastNormalizeAngle(thickness);
        thickness = FastSin(thickness);
        thickness *= timewave;
        thickness *= factor;
        thickness *= data->thickness;
        vec_scale_to_length(direction, direction, step);
        FastVecAdd(current, current, direction);
        qcopy(strip.corners[1], current);
        qcopy(strip.corners[3], current);
        FastVecSub(view, g_wavy_link_strip_view_position, current);
        FastVecCross(width, view, direction);
        vec_scale_to_length(width, width, 0.05f);
        FastVecAdd(strip.corners[1], strip.corners[1], width);
        FastVecSub(strip.corners[3], strip.corners[3], width);
        vec_scale_to_length(wave, side, thickness);
        FastVecAdd(strip.corners[1], strip.corners[1], wave);
        FastVecAdd(strip.corners[3], strip.corners[3], wave);
        draw_world_quad(&strip, 0, 1);
        qcopy(start, current);
        qcopy(strip.corners[0], strip.corners[1]);
        qcopy(strip.corners[2], strip.corners[3]);
    }
}
