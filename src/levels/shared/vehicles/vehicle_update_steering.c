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

/* Turns the stick input into smooth steering, pitch and banking values for the ridden vehicle,
   limited by its mode and by whether the boost button is held. */
/* Smooth the steering and orientation targets from the combined controls.
 * mode is 64-bit: its (zero_extend:DI (mem:QI)) differs from the (zero_extend:SI) of the first
 * test, so gcse keeps the second read of the field that retail has. */
void vehicle_update_steering(SteeringObject *vehicle,VehicleHandleVars *steer,float inputScale)
{
    u64 mode;

    float gain=g_vehicle_steer_gain_a;
    float targetX,targetY,pitch_bias=0.0f;
    float limit=g_vehicle_steer_limit_a;
    float bank_limit,turn_rate,turn_step;
    float magnitude;
    Hero *hero;
    if (vehicle->mode==8) {
        limit=g_vehicle_steer_limit_c;
        if (steer->boost_frames==0) pitch_bias=-2.0f;
    }
    targetX=(g_pad_state.analog[2]-g_pad_state.analog[5]+g_pad_state.analog[4])*inputScale;
    targetY=(g_pad_state.analog[3]-g_pad_state.analog[6]+g_pad_state.analog[7]+pitch_bias)*inputScale;
    if (targetX>inputScale) targetX=inputScale;
    else if (targetX < -inputScale) targetX=-inputScale;
    if (targetY>inputScale) targetY=inputScale;
    else if (targetY < -inputScale) targetY=-inputScale;
    if (g_pad_state.held&PAD_L3) {
        targetX/=g_vehicle_steer_divisor_x;
        targetY/=g_vehicle_steer_divisor_y;
        targetX*=g_vehicle_steer_multiplier_x;
        targetY*=g_vehicle_steer_multiplier_y;
        gain=g_vehicle_steer_gain_b;
        limit=g_vehicle_steer_limit_b;
    }
    mode=vehicle->mode;
    if (mode != 7 && mode >= 6) {
        if (g_vehicle_steering_flag) {
            if (mode!=8) {
                math_spring_float_to_goal((float *)&steer->lean_y,(float *)&steer->lean_y_speed,targetY,
                              g_vehicle_steer_limit_low,g_vehicle_steer_limit_high,limit);
                if (g_vehicle_active_flag)
                    steer->turn_speed[1]=fast_subtract_rotations(steer->turn_speed[1],(steer->lean_y*0.0002908882452175021f)*g_vehicle_steer_divisor_y);
                bank_limit=g_vehicle_bank_limit_a;
            } else {
                math_spring_float_to_goal((float *)&steer->lean_y,(float *)&steer->lean_y_speed,targetY,
                              g_vehicle_steer_limit2_low,g_vehicle_steer_limit2_high,limit);
                if (g_vehicle_active_flag)
                    steer->turn_speed[1]=fast_subtract_rotations(steer->turn_speed[1],(steer->lean_y*0.0002908882452175021f)*g_vehicle_steer_rotation_scale_y);
                bank_limit=g_vehicle_bank_limit_b;
            }
            bank_limit*=0.01745329424738884f;
            if (steer->turn_speed[1]>bank_limit) steer->turn_speed[1]=bank_limit;
            else if (steer->turn_speed[1]<-bank_limit) steer->turn_speed[1]=-bank_limit;
        } else {
            hero=&g_hero;
            magnitude=math_fabs(hero->stick_y);
            if (magnitude<math_fabs(steer->lean_y))
                ApproachValue((float *)&steer->lean_y,-hero->stick_y,g_vehicle_bank_approach_rate);
            else steer->lean_y=-hero->stick_y;
            turn_step=(steer->lean_y*0.01745329424738884f)*g_vehicle_turn_step_scale;
            if (math_fabs(steer->lean_y)>0.2f) {
                turn_rate=fast_subtract_rotations(turn_step,steer->turn_speed[1]);
                bank_limit=g_vehicle_bank_limit_degrees*0.0002908882452175021f;
                if (turn_rate>bank_limit) turn_rate=bank_limit;
                else if (turn_rate<-bank_limit) turn_rate=-bank_limit;
                ApproachValue((float *)&steer->lean_y_speed,turn_rate,
                             g_vehicle_tick_turn_scale*(g_hero.stick_magnitude*4.848137450608192e-06f));
                steer->turn_speed[1]=FastAddRotations(steer->turn_speed[1],steer->lean_y_speed);
            } else {
                math_approach_with_velocity((float *)&steer->turn_speed[1],0.0f,(float *)&steer->lean_y_speed,
                              0.010999999940395355f,0.3f,0.01454441249370575f,0);
            }
        }
    }
    math_spring_float_to_goal((float *)&steer->lean_x,(float *)(steer->lean_velocity),targetX,
                  g_vehicle_steer_gain_low,g_vehicle_steer_gain_high,gain);
    if (g_vehicle_active_flag)
        math_approach_with_velocity((float *)steer->turn_speed,steer->lean_x*g_vehicle_steer_target_scale,
                      (float *)(&steer->approach_velocity),g_vehicle_approach_target,g_vehicle_approach_accel,g_vehicle_approach_decel,0);
    if (g_vehicle_active_flag)
        steer->turn_speed[2]=fast_subtract_rotations(steer->turn_speed[2],(steer->lean_x*0.0002908882452175021f)*g_vehicle_steer_divisor_x);
}
