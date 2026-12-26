#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"

extern char g_camera_move_state[];
extern int cam_resolve_position(void *, int);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_clear_128(void *);
/* Projects the direction onto the fixed axes and initializes the linked vectors. */
void cam_init_state_vectors(Camera *self)
{
    float direction[4], projected[4], offset[4];
    FollowCameraState *data = self->state_buf;
    char *base = g_camera_move_state;
    char *axis = base + 0x30;
    FollowCameraTarget *position = &data->target;
    FollowCameraOrbit *end;
    float dot;
    float *temp;
    cam_resolve_position(direction, 0);
    dot = FastVecDot(direction, axis);
    end = &data->orbit;
    temp = projected;
    FastVecScale(temp, axis, dot);
    FastVecSub(position, direction, projected);
    *(VecQuad *)data->target.pos_up = *(VecQuad *)projected;
    FastVecAdd(position, position, data->target.pos_up);
    base += 0x20;
    FastVecScale(offset, base, position->look_height);
    FastVecAdd(data->target.look, offset, position);
    FastVecAdd(data->target.eased_look, offset, position);
    vec_clear_128(data->target.eased_look_vel);
    position->mode = FOLLOW_CAMERA_ON_GROUND;
    position->blend_rate = 1.0f;
    position->prev_mode = 0;
    position->blend_frames = 0;
    *(VecQuad *)data->target.eased = *(VecQuad *)position;
    vec_clear_128(data->target.side_vel);
    vec_clear_128(data->target.up_vel);
    FastVecScale(offset, base, end->height);
    FastVecAdd(data->target.origin, offset, position);
}
