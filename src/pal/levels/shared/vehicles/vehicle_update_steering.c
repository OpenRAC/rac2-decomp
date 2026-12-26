#include "names.h"
/* func_PAL_L08_003D1540, the PAL copy of func_L08_003CD708: the same C, where the smoothing
 * rates are scaled by 1.44 and the limits by 1.2 for 50 Hz, and the angle constants change. */
#include "common.h"
#include "pvars/vehicle_handle.h"
#include "structs/hero.h"
#include "structs/pad.h"
extern PadState g_pad_state;
extern int g_vehicle_steering_flag __attribute__((sda)),g_vehicle_active_flag __attribute__((sda));
extern float g_vehicle_bank_limit_a __attribute__((sda));
extern float g_vehicle_bank_limit_b __attribute__((sda));
extern float g_vehicle_steer_gain_low __attribute__((sda));
extern float g_vehicle_steer_gain_high __attribute__((sda));
extern float g_vehicle_steer_gain_a __attribute__((sda));
extern float g_vehicle_steer_gain_b __attribute__((sda));
extern float g_vehicle_steer_limit_low __attribute__((sda));
extern float g_vehicle_steer_limit_high __attribute__((sda));
extern float g_vehicle_steer_limit_a __attribute__((sda));
extern float g_vehicle_steer_limit_b __attribute__((sda));
extern float g_vehicle_steer_limit2_low __attribute__((sda));
extern float g_vehicle_steer_limit2_high __attribute__((sda));
extern float g_vehicle_steer_limit_c __attribute__((sda));
extern float g_vehicle_steer_target_scale __attribute__((sda));
extern float g_vehicle_approach_target __attribute__((sda));
extern float g_vehicle_approach_accel __attribute__((sda));
extern float g_vehicle_approach_decel __attribute__((sda));
extern float g_vehicle_steer_divisor_y __attribute__((sda));
extern float g_vehicle_steer_rotation_scale_y __attribute__((sda));
extern float g_vehicle_steer_divisor_x __attribute__((sda));
extern float g_vehicle_steer_multiplier_y __attribute__((sda));
extern float g_vehicle_steer_multiplier_x __attribute__((sda));
extern float g_vehicle_bank_limit_degrees __attribute__((sda));
extern float g_vehicle_turn_step_scale __attribute__((sda));
extern float g_vehicle_tick_turn_scale __attribute__((sda));
extern float g_vehicle_bank_approach_rate __attribute__((sda));
extern float math_spring_float_to_goal(float *,float *,float,float,float,float);
extern float ApproachValue(float *,float,float);
extern float math_approach_with_velocity(float *,float,float *,float,float,float,int);
extern float fast_subtract_rotations(float,float),FastAddRotations(float,float),math_fabs(float);

typedef struct { unsigned char pad[0x20]; unsigned char mode; } SteeringObject;

/* Smooth the steering and orientation targets from the combined controls.
 * mode is 64-bit: its (zero_extend:DI (mem:QI)) differs from the (zero_extend:SI) of the first
 * test, so gcse keeps the second read of the field that retail has. */
void vehicle_update_steering_pal(SteeringObject *object,VehicleHandleVars *state,float input_scale)
{
    u64 mode;

    float gain=g_vehicle_steer_gain_a;
    float target_x,target_y,bias=0.0f;
    float limit=g_vehicle_steer_limit_a;
    float bound,value,step;
    float magnitude;
    Hero *hero;
    if (object->mode==8) {
        limit=g_vehicle_steer_limit_c;
        if (state->boost_frames==0) bias=-2.0f;
    }
    target_x=(g_pad_state.analog[2]-g_pad_state.analog[5]+g_pad_state.analog[4])*input_scale;
    target_y=(g_pad_state.analog[3]-g_pad_state.analog[6]+g_pad_state.analog[7]+bias)*input_scale;
    if (target_x>input_scale) target_x=input_scale;
    else if (target_x < -input_scale) target_x=-input_scale;
    if (target_y>input_scale) target_y=input_scale;
    else if (target_y < -input_scale) target_y=-input_scale;
    if (g_pad_state.held&PAD_L3) {
        target_x/=g_vehicle_steer_divisor_x;
        target_y/=g_vehicle_steer_divisor_y;
        target_x*=g_vehicle_steer_multiplier_x;
        target_y*=g_vehicle_steer_multiplier_y;
        gain=g_vehicle_steer_gain_b;
        limit=g_vehicle_steer_limit_b;
    }
    mode=object->mode;
    if (mode != 7 && mode >= 6) {
        if (g_vehicle_steering_flag) {
            if (mode!=8) {
                math_spring_float_to_goal((float *)&state->lean_y,(float *)&state->lean_y_speed,target_y,
                              g_vehicle_steer_limit_low*1.44f,g_vehicle_steer_limit_high*1.44f,limit*1.2f);
                if (g_vehicle_active_flag)
                    state->turn_speed[1]=fast_subtract_rotations(state->turn_speed[1],(state->lean_y*0.0003490659f)*g_vehicle_steer_divisor_y);
                bound=g_vehicle_bank_limit_a;
            } else {
                math_spring_float_to_goal((float *)&state->lean_y,(float *)&state->lean_y_speed,target_y,
                              g_vehicle_steer_limit2_low*1.44f,g_vehicle_steer_limit2_high*1.44f,limit*1.2f);
                if (g_vehicle_active_flag)
                    state->turn_speed[1]=fast_subtract_rotations(state->turn_speed[1],(state->lean_y*0.0003490659f)*g_vehicle_steer_rotation_scale_y);
                bound=g_vehicle_bank_limit_b;
            }
            bound*=0.01745329424738884f;
            if (state->turn_speed[1]>bound) state->turn_speed[1]=bound;
            else if (state->turn_speed[1]<-bound) state->turn_speed[1]=-bound;
        } else {
            hero=&g_hero;
            magnitude=math_fabs(hero->stick_y);
            if (magnitude<math_fabs(state->lean_y))
                ApproachValue((float *)&state->lean_y,-hero->stick_y,g_vehicle_bank_approach_rate*1.44f);
            else state->lean_y=-hero->stick_y;
            step=(state->lean_y*0.01745329424738884f)*g_vehicle_turn_step_scale;
            if (math_fabs(state->lean_y)>0.2f) {
                value=fast_subtract_rotations(step,state->turn_speed[1]);
                bound=g_vehicle_bank_limit_degrees*0.0003490659f;
                if (value>bound) value=bound;
                else if (value<-bound) value=-bound;
                ApproachValue((float *)&state->lean_y_speed,value,
                             g_vehicle_tick_turn_scale*(g_hero.stick_magnitude*6.981318e-06f));
                state->turn_speed[1]=FastAddRotations(state->turn_speed[1],state->lean_y_speed);
            } else {
                math_approach_with_velocity((float *)&state->turn_speed[1],0.0f,(float *)&state->lean_y_speed,
                              0.015840001f,0.43200004f,0.01745329424738884f,0);
            }
        }
    }
    math_spring_float_to_goal((float *)&state->lean_x,(float *)(state->lean_velocity),target_x,
                  g_vehicle_steer_gain_low*1.44f,g_vehicle_steer_gain_high*1.44f,gain*1.2f);
    if (g_vehicle_active_flag)
        math_approach_with_velocity((float *)state->turn_speed,state->lean_x*g_vehicle_steer_target_scale,
                      (float *)(&state->approach_velocity),g_vehicle_approach_target*1.44f,g_vehicle_approach_accel*1.44f,g_vehicle_approach_decel*1.2f,0);
    if (g_vehicle_active_flag)
        state->turn_speed[2]=fast_subtract_rotations(state->turn_speed[2],(state->lean_x*0.0003490659f)*g_vehicle_steer_divisor_x);
}
