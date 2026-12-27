#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"



extern CameraSystem g_camera_l00;

/* Draws two fading textured ribbons along a list of weighted points. */
void DrawFadingDualRibbon(VecQuad *points, int firstTexture, int secondTexture, int count,
                       unsigned int firstColor, unsigned int secondColor, float unused,
                       float width, float uv)
{
    struct {
        WorldQuad first, second;
        VecQuad side, offset, eye, tangent;
    } frame;

    int index, alpha;
    float fade, zero;
    unsigned int firstAlpha = firstColor >> 24, secondAlpha = secondColor >> 24;

    gfx_init_quad_packet_state(frame.first.corners[0], firstTexture, 1, 128);
    /* Clear the template U word before capturing its float zero. */
    *(u32 *)frame.first.uv[0] = 0;
    zero = frame.first.uv[0][0];
    frame.first.colors[3] = firstColor;
    frame.first.colors[2] = firstColor;
    frame.first.colors[1] = firstColor;
    frame.first.colors[0] = firstColor;
    frame.first.uv[0][1] = 0;
    frame.first.uv[1][1] = 1;
    frame.first.uv[2][1] = 0;
    frame.first.uv[3][1] = 1;
    frame.first.uv[1][0] = uv;
    frame.first.uv[0][0] = uv;
    frame.first.uv[3][0] = uv + 1;
    frame.first.uv[2][0] = uv + 1;

    gfx_init_quad_packet_state(frame.second.corners[0], secondTexture, 1, 128);
    frame.second.colors[3] = secondColor;
    frame.second.colors[2] = secondColor;
    frame.second.colors[1] = secondColor;
    frame.second.colors[0] = secondColor;
    frame.second.uv[0][1] = zero;
    frame.second.uv[1][1] = 1;
    frame.second.uv[1][0] = uv;
    frame.second.uv[3][0] = uv + 1;
    frame.second.uv[2][1] = zero;
    frame.second.uv[3][1] = 1;
    frame.second.uv[0][0] = uv;
    frame.second.uv[2][0] = uv + 1;

    FastVecSub(&frame.eye, points, g_camera_l00.pos);
    FastVecSub(&frame.tangent, points + 1, points);
    FastVecCross(&frame.side, &frame.tangent, &frame.eye);
    vec_scale_to_length(&frame.offset, &frame.side, ((float *)points)[3]);
    FastVecAdd(frame.first.corners, points, &frame.offset);
    FastVecSub(frame.first.corners[1], points, &frame.offset);
    FastVecScale(&frame.offset, &frame.offset, width);
    FastVecAdd(frame.second.corners, points, &frame.offset);
    FastVecSub(frame.second.corners[1], points, &frame.offset);

    for (index = 1; index < count; index++) {
        FastVecSub(&frame.eye, &points[index], g_camera_l00.pos);
        FastVecSub(&frame.tangent, &points[index], &points[index - 1]);
        FastVecCross(&frame.side, &frame.tangent, &frame.eye);
        vec_scale_to_length(&frame.offset, &frame.side, ((float *)&points[index])[3]);
        FastVecAdd(frame.first.corners[2], &points[index], &frame.offset);
        FastVecSub(frame.first.corners[3], &points[index], &frame.offset);
        FastVecScale(&frame.offset, &frame.offset, width);
        FastVecAdd(frame.second.corners[2], &points[index], &frame.offset);
        FastVecSub(frame.second.corners[3], &points[index], &frame.offset);

        fade = 1.0f - IntToFloat(index) / IntToFloat(count);
        alpha = FloatToInt(IntToFloat(firstAlpha) * fade);
        frame.first.colors[3] = FastTweenColor(0x1010ff, firstColor & 0xffffff, fade) |
                                     ((unsigned int)alpha << 24);
        frame.first.colors[2] = frame.first.colors[3];
        alpha = FloatToInt(IntToFloat(secondAlpha) * fade);
        frame.second.colors[3] = FastTweenColor(0x1010ff, secondColor & 0xffffff, fade) |
                                      ((unsigned int)alpha << 24);
        frame.second.colors[2] = frame.second.colors[3];

        draw_world_quad(&frame.first, 0, 0);
        draw_world_quad(&frame.second, 0, 0);

        qcopy(frame.first.corners, frame.first.corners[2]);
        qcopy(frame.first.corners[1], frame.first.corners[3]);
        qcopy(frame.second.corners, frame.second.corners[2]);
        qcopy(frame.second.corners[1], frame.second.corners[3]);
        frame.first.colors[0] = frame.first.colors[2];
        frame.first.colors[1] = frame.first.colors[3];
        frame.second.colors[0] = frame.second.colors[2];
        frame.second.colors[1] = frame.second.colors[3];
    }
}
