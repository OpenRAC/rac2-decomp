#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern char g_camera_move_state[], g_hero_l00_position[], g_collision_position[];
extern int g_current_map_index;
extern float g_cam_eye_spring_stiffness __attribute__((sda)), g_cam_eye_spring_damping __attribute__((sda));
extern float g_cam_eye_turn_spring_stiffness __attribute__((sda)), g_cam_eye_turn_spring_damping __attribute__((sda));
extern void FastVecAdd(void *,void *,void *), FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float),FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float),math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern float FastVecLength(void *),FastVecDot(void *,void *),math_fabs(float),FastArcSin(float);
extern float math_step_spring_damper_clamped(void *,float,float,float,float,float),math_step_spring_damper_stored(void *,float,float,float,float,float);
extern int coll_test_point(void *,int,int,float);
extern void cam_follow_get_ease_speeds_pal(char *,float *,float *);
/* Moves the camera eye toward its wanted spot and pushes it out of walls so it never clips into the level. */
void cam_follow_move_eye_pal(char *camera_moby)
{
    FollowCameraState *vars=*(char **)((u8 *)camera_moby + 0x70);
    FollowCameraOrbit *rates=&vars->orbit;
    FollowCameraTarget *follow=&vars->target;
    CameraFollow *view=g_camera_move_state;
    char wanted_vertical[16],wanted_flat[16],current_vertical[16],current_flat[16],side[16],direction[16],height_offset[16],pivot[16],unpushed_position[16],push[16];
    float spring,damping;
    float wanted_length,length,wanted_up,wanted_elevation,elevation,dot2,len,yaw_step,eased_elevation;
    int pushed,i;
    float ratio, sign;
    FastVecAdd(vars,vars->target.origin,rates);
    wanted_length=FastVecLength(rates);
    length=FastVecLength(rates->eased_offset);
    elevation=0.0f;
    cam_follow_get_ease_speeds_pal(camera_moby,&spring,&damping);
    length=math_step_spring_damper_clamped(&rates->dist_vel,length,wanted_length,spring,damping,elevation);
    wanted_up=FastVecDot(rates,view->up);
    if(math_fabs(wanted_length)<0.0001f) wanted_elevation=0.0f;
    else {
        ratio=wanted_up/wanted_length;
        if(ratio>1.0f) ratio=1.0f;
        else if(ratio< -1.0f) ratio= -1.0f;
        wanted_elevation=FastArcSin(ratio);
    }
    /* From here this holds the current offset's component along the up axis. */
    wanted_length=FastVecDot(rates->eased_offset,view->up);
    if(math_fabs(length)<0.0001f) elevation=0.0f;
    else {
        ratio=wanted_length/length;
        if(ratio>1.0f) ratio=1.0f;
        else if(ratio< -1.0f) ratio= -1.0f;
        elevation=FastArcSin(ratio);
    }
    eased_elevation=math_step_spring_damper_stored(&rates->pitch_vel,elevation,wanted_elevation,g_cam_eye_turn_spring_stiffness,g_cam_eye_turn_spring_damping,0.0f);
    FastVecScale(wanted_vertical,view->up,wanted_up);
    FastVecSub(wanted_flat,rates,wanted_vertical);
    FastVecScale(current_vertical,view->up,wanted_length);
    FastVecSub(current_flat,rates->eased_offset,current_vertical);
    /* Reused: now the dot product of the two flattened offsets. */
    wanted_up=FastVecDot(wanted_flat,current_flat);
    len=FastVecLength(wanted_flat);
    len*=FastVecLength(current_flat);
    {
        float yaw_difference;
        if(len<0.0001f) yaw_difference=0.0f;
        else yaw_difference=1.5707963705062866f-FastArcSin(wanted_up/len);
        yaw_step=math_step_spring_damper_stored(&rates->yaw_vel,0.0f,yaw_difference,g_cam_eye_spring_stiffness,g_cam_eye_spring_damping,0.0f);
    }
    FastVecCross(side,current_flat,view->up);
    dot2=FastVecDot(side,wanted_flat);
    sign=-1.0f;
    if(dot2>=0.0f) sign=1.0f;
    math_apply_axis_rotation_to_quat(direction,current_flat,view->up,yaw_step*sign);
    FastVecCross(side,view->up,direction);
    math_apply_axis_rotation_to_quat(direction,direction,side,eased_elevation);
    vec_scale_to_length(rates->eased_offset,direction,length);
    FastVecScale(height_offset,view->up,rates->height);
    FastVecAdd(pivot,height_offset,follow->eased);
    FastVecAdd(camera_moby+48,pivot,rates->eased_offset);
    qcopy(unpushed_position,camera_moby+48);
    pushed=0;
    if(g_current_map_index==13 && *(float *)((u8 *)((char *)g_hero.moby) + 24)<120.0f) {
        int j=0;
        while(j<3) {
            if(coll_test_point(camera_moby+48,54,0,0.3f)) {
                pushed=1;
                qcopy(camera_moby+48,g_collision_position);
                j++;
            } else break;
        }
    } else {
        i=0;
        do {
            if(!coll_test_point(camera_moby+48,54,0,0.25f)) break;
            FastVecSub(push,g_hero_l00_position,camera_moby+48);
            vec_scale_to_length(push,push,1.0f);
            if(math_fabs(FastVecDot(camera_moby+32,push))<=0.5f) break;
            pushed=1;
            qcopy(camera_moby+48,g_collision_position);
        } while(++i<3);
    }
    if(pushed) {
        FastVecSub(push,camera_moby+48,unpushed_position);
        FastVecAdd(follow,follow,push);
        FastVecAdd(follow->eased,follow->eased,push);
        FastVecAdd(follow->eased_look,follow->eased_look,push);
        FastVecAdd(follow->move_to,follow->move_to,push);
    }
}
