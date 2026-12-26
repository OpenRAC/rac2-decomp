#include "include_asm.h"

#include "common.h"
#include "pvars/electrolyzer.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
typedef struct {Vec4 position,angles;} PartialCameraPose;
extern PartialCameraPose g_camera_l00_position;
extern PadState g_pad_state;
typedef struct { short vector[4]; int active; } PartialCameraLock;
extern PartialCameraLock g_partial_camera_lock __attribute__((sda));
extern int g_hero_locked_flag;
extern Vec4 g_camera_offset_vector MACRO_ADDR;
extern float g_electrolyzer_turn_step __attribute__((sda));
extern void moby_set_state(unsigned char *,int,int),cam_set_mode_state(int);
extern void level_start_timed_object_once_pal(void);
extern s32 hero_l00_set_move_state_pal(int,int);
extern int ForceClaimNotice(int,int,int);
extern void euler_rotation_basis(float *,float *),vec_scale_to_length(void *,void *,float),FastVecAdd(void *,void *,void *);
extern float ApproachValue(float *,float,float),fast_vec_dist(void *,void *),FastVecDot(void *,void *),math_fabs(float),fast_arc_tan(float,float);
extern void gravity_get_up_direction(void *,void *,int),FastVecCross(void *,void *,void *),vec_set_direction_with_complement(void *,void *,float);
extern void quaternion_to_rotation_basis(void *,void *),multiply_matrix3x3(void *,void *,void *);
extern void object_copy_vector_to_selected(void *),mat_get_euler_angles(float *,float *),cam_set_state_rotation(void *);

/* Lets the player fly the camera freely with the controller (Electrolyzer). It moves forward and
 * back and turns the view smoothly. (PAL) */
void electrolyzer_update_pal(Moby *object)
{
    Vec4 position,angles;
    float matrix[12] __attribute__((aligned(16)));
    Vec4 movement,turn,cross,forward;
    float rotation[12] __attribute__((aligned(16)));
    ElectrolyzerVars *state=object->pvars;
    float step,pitch,distance,projection;
    switch(object->state) {
    case 0:
        moby_set_state(object,1,-1);
        break;
    case 1:
        break;
    case 2:
        if((unsigned int)g_pad_state.pressed&PAD_L3) {cam_set_mode_state(0);hero_l00_set_move_state_pal(HERO_STATE_IDLE,1);moby_set_state(object,1,-1);}
        level_start_timed_object_once_pal();
        object->in_view=0;object->flags|=MOBY_HIDDEN;
        g_partial_camera_lock.active=1;
        ForceClaimNotice(6,0,1);
        qcopy(&position,&g_camera_l00_position.position);
        qcopy(&angles,&g_camera_l00_position.angles);
        euler_rotation_basis(matrix,angles.f);
        if((unsigned int)g_pad_state.held&PAD_TRIANGLE)ApproachValue(state,-0.8000001f,0.0028000001f);
        else if((unsigned int)g_pad_state.held&PAD_CROSS)ApproachValue(state,0.8000001f,0.0028000001f);
        vec_scale_to_length(&movement,matrix,state->unk_00);
        FastVecAdd(&position,&position,&movement);
        step=g_electrolyzer_turn_step*6.981318e-06f;
        if(g_hero.stick_magnitude>0.1f)step*=g_hero.stick_magnitude;
        ApproachValue(&state->unk_04,-g_hero.stick_x*0.062831864f,step);
        ApproachValue(&state->pitch,-g_hero.stick_y*0.062831864f,step);
        gravity_get_up_direction(&position,&forward,1);
        FastVecCross(&cross,matrix,&forward);
        pitch=state->pitch;
        if(g_hero_locked_flag) {
            distance=fast_vec_dist(&position,&g_camera_offset_vector);
            projection=math_fabs(FastVecDot(&forward,&movement));
            pitch=state->pitch+fast_arc_tan(distance,state->unk_00-projection);
        }
        vec_set_direction_with_complement(&turn,&forward,state->unk_04*0.5f);
        vec_set_direction_with_complement(&cross,&cross,pitch*0.5f);
        quaternion_to_rotation_basis(&turn,rotation);
        multiply_matrix3x3(matrix,rotation,matrix);
        quaternion_to_rotation_basis(&cross,rotation);
        multiply_matrix3x3(matrix,rotation,matrix);
        object_copy_vector_to_selected(&position);
        mat_get_euler_angles(matrix,angles.f);
        cam_set_state_rotation(&angles);
        break;
    }
}
