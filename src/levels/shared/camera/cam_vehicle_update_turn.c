#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"

extern char g_camera_move_state[];
extern float g_cam_vehicle_spring_stiffness __attribute__((sda)), g_cam_vehicle_spring_damping __attribute__((sda));
extern float g_cam_vehicle_turn_factor_idle __attribute__((sda)), g_cam_vehicle_turn_factor_straight __attribute__((sda));
extern float g_cam_vehicle_turn_limit __attribute__((sda)), g_cam_vehicle_turn_divisor __attribute__((sda));
extern float math_step_spring_damper_clamped(void *,float,float,float,float,float);
extern float math_fabs(float);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern float FastVecDot(void *,void *);
extern float FastVecLength(void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern float fast_arc_tan(float,float);
extern float FastAddRotations(float,float);
extern float fast_subtract_rotations(float,float);
/* Updates the camera turn for a vehicle from forward and turn input. It smooths the speed and bends the camera's direction toward the turn. */
void cam_vehicle_update_turn(char *obj,float forward,float turn)
{
    float axis[4];
    FollowCameraState *base=*(char **)((u8 *)obj + 0x70);
    FollowCameraTurn *state=&base->turn;
    FollowCameraOrbit *movement=&base->orbit;
    CameraFollow *camera=g_camera_move_state;
    float factor, angle, length, dot, amount;
    state->yaw=math_step_spring_damper_clamped(&state->yaw_vel,state->yaw,forward,g_cam_vehicle_spring_stiffness,g_cam_vehicle_spring_damping,0.0f);
    movement->yaw_step=state->yaw_speed*state->yaw;
    if(turn<-0.3f) turn=(turn+0.3f)*1.4285714626312256f;
    else if(turn>0.3f) turn=(turn-0.3f)*1.4285714626312256f;
    else turn=0;
    if(turn==0) factor=g_cam_vehicle_turn_factor_straight;
    else if(math_fabs(turn)<math_fabs(state->pitch)) {
        factor = ((turn>0 && state->pitch>0) || (turn<0 && state->pitch<0))
            ? g_cam_vehicle_turn_factor_straight : g_cam_vehicle_turn_factor_idle;
    } else factor=g_cam_vehicle_turn_factor_idle;
    {
        float value=math_step_spring_damper_clamped(&state->pitch_vel,state->pitch,turn,g_cam_vehicle_spring_stiffness,g_cam_vehicle_spring_damping,factor);
        amount=g_cam_vehicle_turn_divisor*value;
        state->pitch=value;
    }
    if(forward==0) math_apply_axis_rotation_to_quat(movement,movement,camera->up,state->carry_yaw);
    else math_apply_axis_rotation_to_quat(movement,movement,camera->up,movement->yaw_step);
    dot=FastVecDot(movement,camera->up);
    length=FastVecLength(movement);
    FastVecCross(axis,camera->up,movement);
    vec_scale_to_length(axis,axis,1.0f);
    angle=fast_arc_tan(length,dot);
    if(math_fabs(angle)<math_fabs(amount) && factor==g_cam_vehicle_turn_factor_straight)
        state->pitch=angle/g_cam_vehicle_turn_divisor;
    if(angle<amount) {
        if(amount<FastAddRotations(angle,g_cam_vehicle_turn_limit))
            movement->pitch_step=fast_subtract_rotations(amount,angle);
        else movement->pitch_step=g_cam_vehicle_turn_limit;
    } else if(amount<angle && *(short *)((u8 *)*(char **)((u8 *)obj + 0x70) + 552)>=0) {
        if(FastAddRotations(angle,-g_cam_vehicle_turn_limit)<amount)
            movement->pitch_step=fast_subtract_rotations(amount,angle);
        else movement->pitch_step=-g_cam_vehicle_turn_limit;
    } else movement->pitch_step=0;
    if(amount<0) *(short *)((u8 *)*(char **)((u8 *)obj + 0x70) + 34)=1;
    math_apply_axis_rotation_to_quat(movement,movement,axis,movement->pitch_step);
}
