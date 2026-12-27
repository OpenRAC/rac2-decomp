#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/moby.h"
extern int g_museum_dust_big_param_a __attribute__((sda));
extern int g_museum_dust_param_a __attribute__((sda));
extern int g_vehicle_jump_boost_window __attribute__((sda));
extern int g_vehicle_jump_timer_max __attribute__((sda));
extern float g_museum_dust_big_param_f __attribute__((sda));
extern float g_museum_dust_big_param_e __attribute__((sda));
extern float g_museum_dust_big_param_c __attribute__((sda));
extern float g_museum_dust_big_param_b __attribute__((sda));
extern float g_museum_dust_big_param_d __attribute__((sda));
extern float g_museum_dust_param_f __attribute__((sda));
extern float g_museum_dust_param_e __attribute__((sda));
extern float g_museum_dust_param_c __attribute__((sda));
extern float g_museum_dust_param_b __attribute__((sda));
extern float g_museum_dust_param_d __attribute__((sda));
extern float g_vehicle_strafe_scale __attribute__((sda));
extern float g_vehicle_yaw_target_scale __attribute__((sda));
extern float g_vehicle_steer_uncontrolled_bonus __attribute__((sda));
extern float g_vehicle_lift_uncontrolled __attribute__((sda));
extern float g_vehicle_throttle_speed_scale __attribute__((sda));
extern float g_vehicle_min_speed_2_l30 __attribute__((sda));
extern float g_vehicle_ground_offset_2_l30 __attribute__((sda));
extern float g_vehicle_hit_param_c __attribute__((sda));
extern float g_vehicle_hit_param_b __attribute__((sda));
extern float g_vehicle_hit_param_a __attribute__((sda));
extern float g_vehicle_brake_strength __attribute__((sda));
extern float g_vehicle_speed_limit_2_l30 __attribute__((sda));
extern float g_vehicle_steer_speed_blend __attribute__((sda));
extern float g_vehicle_input_yaw_scale __attribute__((sda));
extern float g_vehicle_pitch_follow_b __attribute__((sda));
extern float g_vehicle_pitch_follow_a __attribute__((sda));
extern float g_vehicle_roll_throttle_blend __attribute__((sda));
extern float g_vehicle_steer_boost_scale __attribute__((sda));
extern float g_vehicle_reverse_throttle_scale __attribute__((sda));
extern float g_vehicle_roll_speed_scale __attribute__((sda));
extern float g_vehicle_roll_follow __attribute__((sda));
extern float g_vehicle_drag_scale_b __attribute__((sda));
extern float g_vehicle_drag_scale_a __attribute__((sda));
extern float g_vehicle_gravity_2_l30 __attribute__((sda));
extern float g_vehicle_ground_probe_radius __attribute__((sda));
extern float g_vehicle_hover_spring_2_l30 __attribute__((sda));
extern float g_vehicle_lift_controlled __attribute__((sda));
extern float g_vehicle_turn_speed __attribute__((sda));
extern float g_vehicle_drive_scale __attribute__((sda));
extern float g_vehicle_vertical_damping_2_l30 __attribute__((sda));
extern float g_vehicle_drag_scale __attribute__((sda));
extern float g_vehicle_steer_yaw_scale __attribute__((sda));
extern float g_vehicle_jump_boost __attribute__((sda));

extern int g_current_map_index;
typedef struct {
    Vec4A velocity;
    char gap10[0x10];
    float roll, pitch, yaw;
    char gap2c[0x30];
    float throttle;
    char gap60[8];
    float control;
    char gap6c[0x30];
    int jump_timer;
} HoverVehicleMotion;
extern CollisionHit g_collision_hit_l30;
extern void hover_read_inputs_full(float *,float *,float *,float *,float *,float *);
extern void part_spawn_museum_dust_burst_pal(void *,void *,int,float,float,float,float,float,float);
extern int coll_process_hit(void *,int,void *,void *,float);

/* Moves the hover vehicle for one frame from the player's steering, speed, height and what it bumps into (PAL version). */
void UpdateHoverVehicleMotion_pal(Moby *object,int input)
{
    struct {
        Vec4A dir, accel, old;
        Vec4A matrix[4];
        Vec4A pos;
        union { Vec4A inverse[4]; struct { Vec4A delta, normal; } contact; } scratch;
    } frame;
    HoverVehicleMotion *motion=object->pvars;
    struct { float steer, throttle, yaw, brake, strafe, jump; } in;
    float control, height, speed, turnSpeed, lift, sign, amplitude, desiredHeight, acceleration, brakeScale;
    float speedLimit, steeringDelta, driveRatio, drive, angleDelta, targetAngle, projection, steerRadians, rollSpeed, targetRoll, steeringBoost, strafeDelta, strafeScale, yawHalf;
    int special, apply;
    in.jump=in.strafe=in.brake=in.yaw=in.throttle=in.steer=0.0f;
    if(input) hover_read_inputs_full(&in.steer,&in.throttle,&in.yaw,&in.brake,&in.strafe,&in.jump);
    control=motion->control;
    in.throttle*=control;
    in.brake+=1.0f-motion->control;
    in.strafe*=motion->control;
    in.jump*=motion->control;
    motion->throttle=in.throttle;
    lift=g_vehicle_lift_controlled*motion->control+g_vehicle_lift_uncontrolled*(1.0f-motion->control);
    in.yaw*=DEG(1);
    in.yaw*=g_vehicle_input_yaw_scale;
    speed=FastVecLength(motion)*motion->control;
    turnSpeed=g_vehicle_turn_speed*PAL_SPEED(PER_SEC(1));
    speedLimit=g_vehicle_speed_limit_2_l30*PAL_SPEED(PER_SEC(1));
    steeringDelta=in.steer*((speed<speedLimit?speed:speedLimit)/speedLimit*g_vehicle_steer_speed_blend+(1.0f-g_vehicle_steer_speed_blend)+g_vehicle_steer_uncontrolled_bonus*(1.0f-motion->control));
    steeringDelta*=PAL_SPEED(DEG_PER_SEC(1));
    motion->yaw=FastAddRotations(motion->yaw,g_vehicle_steer_yaw_scale*steeringDelta);
    steerRadians=in.steer*DEG(1);
    rollSpeed=g_vehicle_roll_speed_scale*steerRadians;
    rollSpeed*=motion->control;
    targetRoll=rollSpeed*(g_vehicle_roll_throttle_blend*in.throttle+(1.0f-g_vehicle_roll_throttle_blend));
    motion->roll+=(targetRoll-object->rot[0])*g_vehicle_roll_follow;
    frame.dir.x=FastCos(motion->yaw);
    frame.dir.y=FastSin(motion->yaw); frame.dir.z=0;
    if(in.throttle<0) in.throttle*=g_vehicle_reverse_throttle_scale;
    sign=1.0f;
    if(in.throttle<0) sign=-1.0f;
    amplitude=math_fabs(in.steer); driveRatio=IntegerPower(2,(turnSpeed-speed)/turnSpeed);
    steeringBoost=g_vehicle_steer_boost_scale*amplitude;
    steeringBoost*=sign;
    drive=in.throttle+steeringBoost;
    drive*=PAL_ACCEL(PER_SEC_SQ(1));
    object->anim_speed+=(in.throttle*g_vehicle_throttle_speed_scale-object->anim_speed)*0.02f;
    drive*=g_vehicle_drive_scale;
    acceleration=drive*driveRatio;
    FastVecAdd(&frame.old,(Vec4A *)object->position,motion);
    height=coll_probe_ground_height_below(&frame.old,0,0.5f);
    special=0;
    if(GetCollHitMaterial()==1 || GetCollHitMaterial()==11) special=1;
    if(object->position[2]<height+lift+0.3f && special) object->state=5;
    desiredHeight=height+lift;
    if(g_vehicle_jump_timer_max-g_vehicle_jump_boost_window<motion->jump_timer) motion->velocity.z+=g_vehicle_jump_boost*PAL_ACCEL(PER_SEC_SQ(1));
    else motion->velocity.z-=g_vehicle_gravity_2_l30*PAL_ACCEL(PER_SEC_SQ(1));
    if(height!=0) {
        apply=1;
        if(desiredHeight<frame.old.z) {
            angleDelta=fast_subtract_rotations(in.yaw,motion->pitch);
            motion->pitch=FastAddRotations(motion->pitch,angleDelta*g_vehicle_pitch_follow_b);
            if(g_current_map_index==LEVEL_TABORA) apply=0;
        } else {
            if(motion->jump_timer==0 && in.jump>0.2f) motion->jump_timer=PAL_FRAMES(g_vehicle_jump_timer_max);
            if(height>frame.old.z+0.1f || special) {
                frame.old.z=height;
                FastVecScale(motion,motion,g_vehicle_drag_scale_b);
            }
            motion->velocity.z+=((desiredHeight-frame.old.z)*g_vehicle_hover_spring_2_l30-motion->velocity.z)*g_vehicle_hover_spring_2_l30;
            if(in.brake>0) {
                brakeScale=1.0f-g_vehicle_brake_strength*in.brake;
                motion->velocity.x*=brakeScale; motion->velocity.y*=brakeScale;
            }
            {
                Vec4A *right=frame.matrix, *up, *ahead=&frame.matrix[2];
                vec_scale_to_length(ahead,(Vec4A *)&g_collision_hit_l30.normal,1.0f);
                up=&frame.matrix[1];
                FastVecCross(up,(Vec4A *)object->rot_rows[0],ahead);
                FastVecCross(right,up,ahead);
            }
            qzero_nc(&frame.matrix[3]);
            mat_get_euler_angles(frame.matrix,&frame.pos);
            yawHalf=in.yaw*0.5f;
            targetAngle=FastAddRotations(-frame.pos.y,yawHalf*(g_vehicle_yaw_target_scale*(motion->control+1.0f)));
            angleDelta=fast_subtract_rotations(targetAngle,motion->pitch);
            motion->pitch=FastAddRotations(motion->pitch,angleDelta*g_vehicle_pitch_follow_a);
            FastVecScale(motion,motion,g_vehicle_drag_scale);
            matrix_from_basis_rows(frame.scratch.inverse,(Vec4A *)object->rot_rows[0]);
            transform_vector(motion,motion,frame.scratch.inverse);
            motion->velocity.y*=g_vehicle_vertical_damping_2_l30;
            matrix_mul_vec3(motion,motion,(Vec4A *)object->rot_rows[0]);
        }
        if(apply) {
            vec_scale_to_length(&frame.accel,(Vec4A *)object->rot_rows[0],acceleration);
            strafeDelta=in.strafe*PAL_ACCEL(PER_SEC_SQ(1));
            strafeScale=g_vehicle_strafe_scale*strafeDelta;
            vec_scale_to_length(frame.matrix,(Vec4A *)object->rot_rows[1],strafeScale*motion->control);
            FastVecAdd(&frame.accel,&frame.accel,frame.matrix);
            FastVecAdd(motion,motion,&frame.accel);
        }
    }
    make_hit_descriptor(frame.matrix,object,0x10000,motion,g_vehicle_hit_param_b);
    qcopy((Vec4A *)object->position,&frame.old);
    moby_transform_joint_to_world(object,0,&frame.matrix[3]);
    frame.matrix[3].z+=g_vehicle_ground_probe_radius-g_vehicle_lift_uncontrolled;
    FastVecSub(&frame.pos,(Vec4A *)object->position,&frame.matrix[3]);
    if(coll_process_triangles(&frame.matrix[3],g_vehicle_ground_probe_radius) || coll_test_point(&frame.matrix[3],2,object,g_vehicle_ground_probe_radius)) {
        if(GetCollHitMaterial()==1 || GetCollHitMaterial()==11) object->state=5;
        if((void *)g_collision_hit_l30.moby!=g_hero.moby) {
            g_collision_hit_l30.pushed.f[0]-=frame.matrix[3].x; g_collision_hit_l30.pushed.f[1]-=frame.matrix[3].y;
            g_collision_hit_l30.pushed.f[0]*=motion->control; g_collision_hit_l30.pushed.f[1]*=motion->control;
            g_collision_hit_l30.pushed.f[0]+=frame.matrix[3].x; g_collision_hit_l30.pushed.f[1]+=frame.matrix[3].y;
            FastVecAdd((Vec4A *)object->position,(Vec4A *)&g_collision_hit_l30.pushed,&frame.pos);
            FastVecCross(&frame.scratch.contact.normal,(Vec4A *)&g_collision_hit_l30.normal,motion);
            FastVecCross(&frame.scratch.contact.delta,&frame.scratch.contact.normal,(Vec4A *)&g_collision_hit_l30.normal);
            vec_scale_to_length(&frame.scratch.contact.delta,&frame.scratch.contact.delta,1.0f);
            projection=FastVecDot(motion,&frame.scratch.contact.delta);
            vec_scale_to_length(motion,&frame.scratch.contact.delta,projection*motion->control);
            FastVecScale(motion,motion,g_vehicle_drag_scale_a);
        }
    }
    if(object->state==3) {
        if(motion->control<0.98f && (g_pad_state.held&PAD_L1))
            part_spawn_museum_dust_burst_pal(object,(Vec4A *)&g_collision_hit_l30.point,g_museum_dust_big_param_a,g_museum_dust_big_param_b,g_museum_dust_big_param_c,g_museum_dust_big_param_d,g_museum_dust_big_param_d,g_museum_dust_big_param_e,g_museum_dust_big_param_f);
        part_spawn_museum_dust_burst_pal(object,(Vec4A *)&g_collision_hit_l30.point,g_museum_dust_param_a,g_museum_dust_param_b,g_museum_dust_param_c,g_museum_dust_param_d,g_museum_dust_param_e,g_museum_dust_param_f,1.0f);
    }
    moby_transform_joint_to_world(object,0,&frame.matrix[3]);
    frame.matrix[3].z+=g_vehicle_ground_offset_2_l30;
    coll_process_hit(&frame.matrix[3],0,object,frame.matrix,g_vehicle_hit_param_a);
    if(FastVecLength(motion)>g_vehicle_min_speed_2_l30*PAL_SPEED(PER_SEC(1))) {
        moby_transform_joint_to_world(object,1,&frame.scratch.contact.delta);
        coll_process_hit(&frame.scratch.contact.delta,0,object,frame.matrix,g_vehicle_hit_param_c);
    }
}
