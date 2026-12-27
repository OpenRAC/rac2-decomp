#include "common.h"
#include "structs/ship_flight.h"
#include "structs/camera.h"
#include "vector_math.h"

extern CameraSystem g_camera_l05;

/* When the camera is in the right mode, puts it at the given spot and turns it to look at the target. */
void ship_point_camera_at_target(void *target, void *position)
{
    Camera *camera = (unsigned char *)g_camera_l05.current;
    float up[4];
    if (camera->id == CAMERA_ID_SHIP) {
        qcopy(camera->pos, position);
        FastVecSub(camera, target, camera->pos);
        vec_scale_to_length(camera, camera, 1.0f);
        qcopy(up, camera->basis[2]);
        FastVecCross(camera->basis[1], camera, up);
        vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
        FastVecCross(camera->basis[2], camera->basis[1], camera);
        vec_scale_to_length(camera->basis[2], camera->basis[2], 1.0f);
        camera->pos[3] = 1.0f;
        camera->basis[0][3] = camera->basis[1][3] =
            camera->basis[2][3] = 0.0f;
    }
}
