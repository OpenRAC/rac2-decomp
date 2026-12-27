#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "vector_math.h"

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Quad __attribute__((aligned(16)));

/* Rebuilds the camera's three axes so it looks from its position toward the player. */
void cam_look_at_player(Camera *obj) {
    Quad offset;
    Quad up_vector;
    char *axis_y;
    char *camera_data = obj->state_buf;

    qcopy(&offset, g_hero.motion.pos);
    offset.f[2] = offset.f[2] + *(float *)(camera_data + 0x90);
    up_vector.q = 0;
    up_vector.f[2] = 1.0f;
    up_vector.f[3] = 1.0f;
    FastVecSub(obj, &offset, obj->pos);
    vec_scale_to_length(obj, obj, 1.0f);
    axis_y = (char *)obj->basis[1];
    FastVecCross(axis_y, obj, &up_vector);
    vec_scale_to_length(axis_y, axis_y, 1.0f);
    FastVecCross(obj->basis[2], axis_y, obj);
}
