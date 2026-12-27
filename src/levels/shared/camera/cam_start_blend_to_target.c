#include "common.h"
#include "structs/camera.h"
#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"

typedef struct { VecQuad rotation[3], inverse[4], axes[3], point, angles; } AimWorkspace;
extern Moby *g_moby_pool_start_l16[] __attribute__((sda));
extern CameraSystem g_camera_l16;
extern VecQuad g_cam_blend_start_rotation[] __attribute__((sda));
extern VecQuad g_cam_blend_end_rotation[] __attribute__((sda));
extern VecQuad g_cam_blend_start_offset[] __attribute__((sda));
extern VecQuad g_cam_blend_end_offset[] __attribute__((sda));
extern VecQuad g_camera_blend_vector __attribute__((sda));
/* Sets up the camera move toward the object's chosen target, recording where the camera starts and where it should end. */
void cam_start_blend_to_target(Moby *object)
{
    AimWorkspace local;
    SpinningObjectVars *state=object->pvars;
    char *camera;
    char *cameraPosition;
    Moby *target;
    if (state->linked_moby==-1) return;
    camera=(char *)g_camera_l16.pos;
    cameraPosition=camera+0x10;
    target=&g_moby_pool_start_l16[0][state->linked_moby];
    SetCamera5Pose(camera,cameraPosition,1,0,0);
    state->grow=0; state->grow_speed=0;
    euler_rotation_basis(local.rotation,state->rotation);
    matrix_from_basis_rows(local.inverse,local.rotation);
    mat_build_rotation_from_angles(g_cam_blend_start_rotation,(float *)cameraPosition);
    FastVecSub(g_cam_blend_start_offset,camera,state->last_position);
    matrix_mul_vec3(g_cam_blend_start_offset,g_cam_blend_start_offset,local.inverse);
    vec_scale_to_length(&local.point,target->rot_rows[2],3.0f);
    FastVecAdd(&local.point,&local.point,target->position);
    FastVecSub(local.axes,&local.point,object->position);
    vec_scale_to_length(local.axes,local.axes,1.0f);
    qcopy(&local.axes[2],&local.rotation[2]);
    FastVecCross(&local.axes[1],local.axes,&local.axes[2]);
    matrix_mul_vec3(g_cam_blend_end_offset,&g_camera_blend_vector,local.axes);
    matrix_mul_vec3(g_cam_blend_end_offset,g_cam_blend_end_offset,local.inverse);
    mat_get_euler_angles((float *)local.axes,(float *)&local.angles);
    mat_build_rotation_from_angles(g_cam_blend_end_rotation,(float *)&local.angles);
}
