#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

typedef struct { Vec4 v[9]; } DrawPacket;

extern Vec4 g_facing_sprite_corners[4] __attribute__((sda));
extern CameraSystem g_camera_l30;

/* Draws a flat four-corner sprite that faces the camera, with a given size and sideways offset. */
void gfx_l30_draw_facing_sprite(Vec4 *position, DrawPacket *source, float scale, float offset) {
    struct { DrawPacket packet; Vec4 up, side, forward, normal, point, temp; } f;
    int i;
    f.packet = *source;
    source = &f.packet;
    f.up.q = 0; f.up.f[2] = 1; f.up.f[3] = 1;
    qcopy(&f.point, position);
    FastVecSub(&f.side, g_camera_l30.pos, &f.point);
    vec_scale_to_length(&f.side, &f.side, 1.0f);
    FastVecCross(&f.forward, &f.side, &f.up);
    vec_scale_to_length(&f.forward, &f.forward, 1.0f);
    FastVecCross(&f.normal, &f.forward, &f.side);
    FastVecScale(&f.temp, &f.side, offset);
    FastVecAdd(&f.point, &f.point, &f.temp);
    for (i = 0; i < 4; i++) {
        FastVecScale(&f.packet.v[i], &g_facing_sprite_corners[i], scale);
        transform_vector(&f.packet.v[i], &f.packet.v[i], &f.side);
    }
    draw_world_quad(source, 0, 0);
}
