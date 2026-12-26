#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
extern void FastVecScale(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float vec_length_xy(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
/* Places the follow camera behind the hero and builds its direction axes. */
void cam_update_follow_placement(Camera *camera)
{
    Vec4 matrix[4];
    Vec4 position;
    Vec4 up;
    unsigned char *direction;
    FollowCameraState *state;
    FastVecScale(matrix, &g_hero, -1.0f);
    FastVecScale(matrix + 1, &g_hero.rot_matrix[4], -1.0f);
    qcopy(matrix + 2, &g_hero.rot_matrix[8]);
    qcopy(matrix + 3, g_hero.motion.pos);
    direction = ((unsigned char *)camera->state_buf) + 0x70;
    transform_vector(camera->pos, direction, matrix);
    FastVecSub(direction, camera->pos, g_hero.motion.pos);
    *(float *)(direction + 0x10) = vec_length_xy(direction);
    state = camera->state_buf;
    qcopy(&position, g_hero.motion.pos);
    position.f[2] += state->target.move_to[0];
    up.q = 0;
    up.f[2] = 1.0f;
    up.f[3] = 1.0f;
    FastVecSub(camera, &position, camera->pos);
    vec_scale_to_length(camera, camera, 1.0f);
    FastVecCross(camera->basis[1], camera, &up);
    vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
    FastVecCross(camera->basis[2], camera->basis[1], camera);
}
