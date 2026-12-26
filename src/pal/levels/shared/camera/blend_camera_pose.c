#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 rotation[3], source[3], quaternion, angles; float position[4] __attribute__((aligned(16))); } BlendWorkspace;
extern float math_step_value_toward_target(float *,float,float *,float,float,float);
extern void euler_rotation_basis(void *,void *);
extern float fast_arc_tan(float,float);
extern float vec_length_xy(void *);
extern float math_move_angle_toward_target(float,float,float);
extern float FastCos(float);
extern float FastSin(float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void quaternion_nlerp(void *,void *,void *,float);
extern void quaternion_to_rotation_basis(void *,void *);
extern void mat_get_euler_angles(float *,float *);
extern void object_copy_vector_to_selected(void *);
extern void cam_set_state_rotation(void *);
extern float g_cam_blend_start_rotation[4] MACRO_ADDR;
extern float g_cam_blend_end_rotation[4] MACRO_ADDR;
extern float g_cam_blend_start_offset[4] MACRO_ADDR;
extern float g_cam_blend_end_offset[4] MACRO_ADDR;

/* Blends the camera smoothly from its start view to the target view over time and applies the
 * result (PAL: 50 Hz rates). */
void BlendCameraPose_pal(Moby *object)
{
    BlendWorkspace local;
    char *vars=object->pvars;
    float start_angle,end_angle,start_length,end_length,start_height,end_height,angle,length;
    float *position;
    if (*(int *)(vars+4)==-1) return;
    if (*(float *)(vars+0x4c)<1.0f) math_step_value_toward_target((float *)(vars+0x4c),1.0f,(float *)(vars+0x50),0.00026640002f,0.00026640002f,0.013320001f);
    euler_rotation_basis(local.source,vars+0x20);
    if (*(float *)(vars+0x4c)<1.0f) {
        start_angle=fast_arc_tan(g_cam_blend_start_offset[0],g_cam_blend_start_offset[1]);
        end_angle=fast_arc_tan(g_cam_blend_end_offset[0],g_cam_blend_end_offset[1]);
        start_length=vec_length_xy(g_cam_blend_start_offset);
        end_length=vec_length_xy(g_cam_blend_end_offset);
        start_height=g_cam_blend_start_offset[2]; end_height=g_cam_blend_end_offset[2];
        angle=math_move_angle_toward_target(start_angle,end_angle,*(float *)(vars+0x4c));
        length=(end_length-start_length)*(*(float *)(vars+0x4c))+start_length;
        local.position[0]=FastCos(angle)*length;
        local.position[1]=FastSin(angle)*length;
        local.position[2]=0.0f;
        local.position[2]=(end_height-start_height)*(*(float *)(vars+0x4c))+start_height;
    } else { qcopy(local.position,g_cam_blend_end_offset); }
    position=local.position;
    matrix_mul_vec3(position,position,local.source);
    FastVecAdd(position,position,vars+0x10);
    quaternion_nlerp(&local.quaternion,g_cam_blend_start_rotation,g_cam_blend_end_rotation,*(float *)(vars+0x4c));
    quaternion_to_rotation_basis(&local.quaternion,local.rotation);
    mat_get_euler_angles((float *)local.rotation,(float *)&local.angles);
    object_copy_vector_to_selected(position);
    cam_set_state_rotation(&local.angles);
}
