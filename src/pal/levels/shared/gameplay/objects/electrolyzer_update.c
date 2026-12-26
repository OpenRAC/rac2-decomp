#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "globals/partial_camera_lock.h"

#include "pvars/electrolyzer.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
typedef struct {Vec4 position,angles;} PartialCameraPose;
extern PartialCameraPose g_camera_l00_position;
extern PartialCameraLock g_partial_camera_lock __attribute__((sda));
extern int g_hero_locked_flag;
extern Vec4 g_camera_offset_vector MACRO_ADDR;
extern float g_electrolyzer_turn_step __attribute__((sda));
extern void cam_set_mode_state(int);
extern void level_start_timed_object_once_pal(void);
extern s32 hero_l00_set_move_state_pal(int,int);
extern void cam_set_state_rotation(void *);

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
        if((unsigned int)g_pad_state.held&PAD_TRIANGLE)ApproachValue(state,-PAL_SPEED(PER_SEC(40)),PAL_ACCEL(PER_SEC_SQ(7)));
        else if((unsigned int)g_pad_state.held&PAD_CROSS)ApproachValue(state,PAL_SPEED(PER_SEC(40)),PAL_ACCEL(PER_SEC_SQ(7)));
        vec_scale_to_length(&movement,matrix,state->speed);
        FastVecAdd(&position,&position,&movement);
        step=g_electrolyzer_turn_step*PAL_ACCEL(DEG_PER_SEC_SQ(1));
        if(g_hero.stick_magnitude>0.1f)step*=g_hero.stick_magnitude;
        ApproachValue(&state->turn,-g_hero.stick_x*PAL_SPEED(PER_SEC(DEG(180))),step);
        ApproachValue(&state->pitch,-g_hero.stick_y*PAL_SPEED(PER_SEC(DEG(180))),step);
        gravity_get_up_direction(&position,&forward,1);
        FastVecCross(&cross,matrix,&forward);
        pitch=state->pitch;
        if(g_hero_locked_flag) {
            distance=fast_vec_dist(&position,&g_camera_offset_vector);
            projection=math_fabs(FastVecDot(&forward,&movement));
            pitch=state->pitch+fast_arc_tan(distance,state->speed-projection);
        }
        vec_set_direction_with_complement(&turn,&forward,state->turn*0.5f);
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
