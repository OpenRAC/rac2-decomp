#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BlendCameraPoseVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x1C];
    /* 0x4C */ f32 unk_4C;
} BlendCameraPoseVars;

typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 rotation[3], source[3], quaternion, angles; float position[4] __attribute__((aligned(16))); } BlendWorkspace;
/* Integer and FP arguments retain their order within the EE ABI register banks. */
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
/* Blends the camera smoothly from its start view to the target view over time and applies the result. */
void BlendCameraPose(Moby *object)
{
    BlendWorkspace local;
    BlendCameraPoseVars *state=object->pvars;
    float startAngle,endAngle,startLength,endLength,startHeight,endHeight,angle,length;
    float *position;
    if (state->unk_04==-1) return;
    if (state->unk_4C<1.0f) math_step_value_toward_target(&state->unk_4C,1.0f,(float *)((char *)state+0x50),0.0001850000117f,0.0001850000117f,0.01110000070f);
    euler_rotation_basis(local.source,state->unk_20);
    if (state->unk_4C<1.0f) {
        startAngle=fast_arc_tan(g_cam_blend_start_offset[0],g_cam_blend_start_offset[1]);
        endAngle=fast_arc_tan(g_cam_blend_end_offset[0],g_cam_blend_end_offset[1]);
        startLength=vec_length_xy(g_cam_blend_start_offset);
        endLength=vec_length_xy(g_cam_blend_end_offset);
        startHeight=g_cam_blend_start_offset[2]; endHeight=g_cam_blend_end_offset[2];
        angle=math_move_angle_toward_target(startAngle,endAngle,state->unk_4C);
        length=(endLength-startLength)*(state->unk_4C)+startLength;
        local.position[0]=FastCos(angle)*length;
        local.position[1]=FastSin(angle)*length;
        local.position[2]=0.0f;
        local.position[2]=(endHeight-startHeight)*(state->unk_4C)+startHeight;
    } else { qcopy(local.position,g_cam_blend_end_offset); }
    position=local.position;
    matrix_mul_vec3(position,position,local.source);
    FastVecAdd(position,position,state->unk_10);
    quaternion_nlerp(&local.quaternion,g_cam_blend_start_rotation,g_cam_blend_end_rotation,state->unk_4C);
    quaternion_to_rotation_basis(&local.quaternion,local.rotation);
    mat_get_euler_angles((float *)local.rotation,(float *)&local.angles);
    object_copy_vector_to_selected(position);
    cam_set_state_rotation(&local.angles);
}
