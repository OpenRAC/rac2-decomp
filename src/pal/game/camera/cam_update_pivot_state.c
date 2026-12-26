/* func_PAL_00336710, the PAL copy of func_00334A88: the same C, where the camera timers 15/16 become
   12/13 and three frame counts are scaled for 50 Hz (these counts are read here as int). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
extern char g_camera_follow_state[];
extern int g_ground_check_inhibit;
extern float g_cam_pivot_offset_scale __attribute__((sda));
extern int g_cam_pivot_mode_value __attribute__((sda)), g_cam_pivot_state_value_a __attribute__((sda)), g_cam_pivot_state_value_b __attribute__((sda)), g_cam_pivot_state_value_c __attribute__((sda)), g_cam_pivot_state_half __attribute__((sda));
extern float g_cam_pivot_angle_limit_a __attribute__((sda)), g_cam_pivot_angle_limit_b __attribute__((sda)), g_cam_pivot_lerp_factor __attribute__((sda));
extern float FastVecDot(void *, void *), FastVecLength(void *), IntToFloat(int), cam_compute_signed_angle_to_point(void *,float);
extern int FloatToInt(float), coll_test_point(void *,int,int,float),FastDecTimer(void *),cam_resolve_position(void *,int);
extern void FastVecScale(void *,void *,float),FastVecSub(void *,void *,void *),lerp_vector(void *,void *,void *,float);
extern void hero_copy_vector_to_out(int, VecQuad *);
extern void cam_compute_offset(void *,int,float);
/* Updates the camera pivot offset for the object, blending between the camera, hero and state
 * vectors by the pivot state (PAL: 50 Hz timings). */
void cam_update_pivot_state_pal(char *obj, void *out)
{
    Vec4 base, temp;

    CameraFollow *cam = g_camera_follow_state;
    FollowCameraTarget *state = *(char **)(obj+0x70)+0x60;
    char *axis;
    int mode, blocked;
    float factor;
    if (g_hero.magnet_mode || g_ground_check_inhibit || (state->pivot_phase && g_hero.air_frames)) {
        state->slide_frames_max=12;
        state->sliding=1;
        state->pivot_phase=1;
        FastVecScale(state->pos_up,cam->up_target,FastVecDot(state,cam->up_target));
        qcopy(state->move_from,state->pos_up);
        mode=state->mode;
        axis=cam->up_target;
        if ((unsigned)(mode-5)<3 || mode==3)
            cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
    } else {
        if (state->pivot_phase==1) {
            FastVecScale(state->pos_up,cam->up_target,FastVecDot(state,cam->up_target));
            qcopy(state->move_from,state->pos_up);
            mode=state->mode;
            axis=cam->up_target;
            if ((unsigned)(mode-5)<3 || mode==3)
                cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
            factor=IntToFloat(state->slide_frames)/IntToFloat(12);
            state->slide_frames=FloatToInt(IntToFloat(state->slide_frames_max)*factor);
            state->pivot_phase=2;
        } else {
            axis=cam->up_target;
            if (state->pivot_phase>=2) {
            factor=FastVecDot(state,axis);
            FastVecScale(state->pos_up,axis,factor);
            qcopy(state->move_from,state->pos_up);
            mode=state->mode;
            axis=cam->up_target;
            if ((unsigned)(mode-5)<3 || mode==3)
                cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
            if (++state->pivot_phase>=13) state->pivot_phase=0;
            }
        }
    }
    hero_copy_vector_to_out((int)obj,&base.q);
    if (g_hero.state.current==HERO_STATE_FATAL_FALL) {
        FastVecScale(out,axis,FastVecDot(state,axis));
        FastVecSub(state,state,out);
        FastVecScale(out,axis,FastVecDot(axis,state->eased));
        qcopy(state->pos_up,out);
        if (state->mode!=11) {
            FollowCameraView *timer_state;
            state->mode=11;
            qcopy(obj+0x40,obj);
            timer_state=*(char **)(obj+0x70)+0x20;
            timer_state->blend_frames=((s32)(g_cam_pivot_mode_value) * 5 + 2) / 6;
            timer_state->blend_rate=1.0f/IntToFloat(timer_state->blend_frames);
        }
        return;
    }
    switch (state->mode) {
    case 2: {
        float angle;
        if (g_hero.state.current==HERO_STATE_WALL_JUMP || (g_hero.past_jump_apex && g_hero.ground_distance>0.2f && ((angle=cam_compute_signed_angle_to_point(obj,state->look_height))<g_cam_pivot_angle_limit_b || angle>g_cam_pivot_angle_limit_a))) {
            state->mode=1;
            state->blend_frames=g_cam_pivot_state_value_a;
            state->blend_rate=1.0f/IntToFloat(state->blend_frames);
        }
        blocked=0;
        if (g_hero.frames_off_ground && (!g_hero.past_jump_apex || g_hero.past_apex_frames>=16)) blocked=1;
        else if (cam_resolve_position(&temp,1)!=1) blocked=1;
        else {
            factor=FastVecDot(&temp,axis);
            if (factor<FastVecLength(state->pos_up)) blocked=1;
        }
        if (blocked) {
            qcopy(out,state->pos_up);
            factor=FastVecDot(&base,axis);
            FastVecScale(&temp,axis,factor);
            FastVecSub(state,&base,&temp);
        } else {
            cam_resolve_position(&temp,1);
            FastVecScale(out,axis,FastVecDot(&temp,axis));
            FastVecSub(state,&temp,out);
        }
        break;
    }
    case 3: case 5: case 6: case 7:
        lerp_vector(state->pos_up,state->move_to,state->move_from,(float)state->move_frames*state->move_rate);
        if (!state->move_hit && coll_test_point(obj+0x30,18,0,0.2f)) {
            qcopy(state->move_to,state->pos_up); state->move_hit=1;
        }
        qcopy(out,state->pos_up);
        factor=FastVecDot(&base,axis);
        FastVecScale(&temp,axis,factor);
        FastVecSub(state,&base,&temp);
        if (FastDecTimer(&state->move_frames)) {
            if (state->mode==9) {
                state->mode=10; state->move_frames=((s32)(g_cam_pivot_state_half) * 5 + 2) / 6;
                qcopy(state->move_from,state->pos_up);
                FastVecScale(&temp,axis,state->move_offset);
                FastVecSub(state->move_to,state->move_from,&temp);
            } else if (state->mode==6) {
                state->mode=7; state->move_frames=((s32)(g_cam_pivot_state_value_b) * 5 + 2) / 6;
                qcopy(state->move_to,state->move_from); qcopy(state->move_from,state->pos_up);
            } else {
                state->mode=4; state->blend_frames=g_cam_pivot_state_value_c;
                state->blend_rate=1.0f/IntToFloat(state->blend_frames);
            }
        }
        break;
    case 8:
        qcopy(out,state->pos_up);
        factor=FastVecDot(&base,axis);
        FastVecScale(&temp,axis,factor);
        FastVecSub(state,&base,&temp);
        break;
    case 9: case 10:
        FastVecScale(out,axis,FastVecDot(&base,axis));
        FastVecSub(state,&base,out);
        lerp_vector(out,out,state->move_from,g_cam_pivot_lerp_factor);
        break;
    default:
        FastVecScale(out,axis,FastVecDot(&base,axis));
        FastVecSub(state,&base,out);
        break;
    }
}
