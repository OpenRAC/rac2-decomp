/* cam_update_pivot_state_pal, the PAL copy of cam_update_pivot_state: the same C, where the camera timers 15/16 become
   12/13 and three frame counts are scaled for 50 Hz (these counts are read here as int). */
#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/camera.h"
extern CameraSystem g_camera;
extern int g_spherical_world;
extern float g_cam_pivot_offset_scale __attribute__((sda));
extern int g_cam_pivot_mode_value __attribute__((sda)), g_cam_pivot_state_value_a __attribute__((sda)), g_cam_pivot_state_value_b __attribute__((sda)), g_cam_pivot_state_value_c __attribute__((sda)), g_cam_pivot_state_half __attribute__((sda));
extern float g_cam_pivot_angle_limit_a __attribute__((sda)), g_cam_pivot_angle_limit_b __attribute__((sda)), g_cam_pivot_lerp_factor __attribute__((sda));
extern int FastDecTimer(void *),cam_resolve_position(void *,int);
extern void hero_copy_vector_to_out(void *, VecQuad *);
/* Updates the camera pivot offset for the object, blending between the camera, hero and state
 * vectors by the pivot state (PAL: 50 Hz timings). */
void cam_update_pivot_state_pal(Camera *moby, void *result)
{
    Vec4 base_vec, temp_vec;

    CameraFollow *camera = (char *)g_camera.follow.pos;
    FollowCameraTarget *state = moby->state_buf+0x60;
    char *axis;
    int mode, blocked;
    float scalar;
    if (g_hero.magnet_mode || g_spherical_world || (state->pivot_phase && g_hero.air_frames)) {
        state->slide_frames_max=12;
        state->sliding=1;
        state->pivot_phase=1;
        FastVecScale(state->pos_up,camera->up_target,FastVecDot(state,camera->up_target));
        qcopy(state->move_from,state->pos_up);
        mode=state->mode;
        axis=camera->up_target;
        if ((unsigned)(mode-5)<3 || mode==3)
            cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
    } else {
        if (state->pivot_phase==1) {
            FastVecScale(state->pos_up,camera->up_target,FastVecDot(state,camera->up_target));
            qcopy(state->move_from,state->pos_up);
            mode=state->mode;
            axis=camera->up_target;
            if ((unsigned)(mode-5)<3 || mode==3)
                cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
            scalar=IntToFloat(state->slide_frames)/IntToFloat(12);
            state->slide_frames=FloatToInt(IntToFloat(state->slide_frames_max)*scalar);
            state->pivot_phase=2;
        } else {
            axis=camera->up_target;
            if (state->pivot_phase>=2) {
            scalar=FastVecDot(state,axis);
            FastVecScale(state->pos_up,axis,scalar);
            qcopy(state->move_from,state->pos_up);
            mode=state->mode;
            axis=camera->up_target;
            if ((unsigned)(mode-5)<3 || mode==3)
                cam_compute_offset(state->move_to,1,g_cam_pivot_offset_scale*0.5f);
            if (++state->pivot_phase>=13) state->pivot_phase=0;
            }
        }
    }
    hero_copy_vector_to_out(moby,&base_vec.q);
    if (g_hero.state.current==HERO_STATE_FATAL_FALL) {
        FastVecScale(result,axis,FastVecDot(state,axis));
        FastVecSub(state,state,result);
        FastVecScale(result,axis,FastVecDot(axis,state->eased));
        qcopy(state->pos_up,result);
        if (state->mode!=FOLLOW_CAMERA_FATAL_FALL) {
            FollowCameraView *mode_data;
            state->mode=FOLLOW_CAMERA_FATAL_FALL;
            qcopy(moby->type_data,moby);
            mode_data=moby->state_buf+0x20;
            mode_data->blend_frames=PAL_FRAMES(g_cam_pivot_mode_value);
            mode_data->blend_rate=1.0f/IntToFloat(mode_data->blend_frames);
        }
        return;
    }
    switch (state->mode) {
    case 2: {
        float angle;
        if (g_hero.state.current==HERO_STATE_WALL_JUMP || (g_hero.past_jump_apex && g_hero.ground_distance>0.2f && ((angle=cam_compute_signed_angle_to_point(moby,state->look_height))<g_cam_pivot_angle_limit_b || angle>g_cam_pivot_angle_limit_a))) {
            state->mode=FOLLOW_CAMERA_FALL;
            state->blend_frames=g_cam_pivot_state_value_a;
            state->blend_rate=1.0f/IntToFloat(state->blend_frames);
        }
        blocked=0;
        if (g_hero.frames_off_ground && (!g_hero.past_jump_apex || g_hero.past_apex_frames>=16)) blocked=1;
        else if (cam_resolve_position(&temp_vec,1)!=1) blocked=1;
        else {
            scalar=FastVecDot(&temp_vec,axis);
            if (scalar<FastVecLength(state->pos_up)) blocked=1;
        }
        if (blocked) {
            qcopy(result,state->pos_up);
            scalar=FastVecDot(&base_vec,axis);
            FastVecScale(&temp_vec,axis,scalar);
            FastVecSub(state,&base_vec,&temp_vec);
        } else {
            cam_resolve_position(&temp_vec,1);
            FastVecScale(result,axis,FastVecDot(&temp_vec,axis));
            FastVecSub(state,&temp_vec,result);
        }
        break;
    }
    case 3: case 5: case 6: case 7:
        lerp_vector(state->pos_up,state->move_to,state->move_from,(float)state->move_frames*state->move_rate);
        if (!state->move_hit && coll_test_point(moby->pos,18,0,0.2f)) {
            qcopy(state->move_to,state->pos_up); state->move_hit=1;
        }
        qcopy(result,state->pos_up);
        scalar=FastVecDot(&base_vec,axis);
        FastVecScale(&temp_vec,axis,scalar);
        FastVecSub(state,&base_vec,&temp_vec);
        if (FastDecTimer(&state->move_frames)) {
            if (state->mode==FOLLOW_CAMERA_SLAM) {
                state->mode=FOLLOW_CAMERA_SLAM_ENDS; state->move_frames=PAL_FRAMES(g_cam_pivot_state_half);
                qcopy(state->move_from,state->pos_up);
                FastVecScale(&temp_vec,axis,state->move_offset);
                FastVecSub(state->move_to,state->move_from,&temp_vec);
            } else if (state->mode==FOLLOW_CAMERA_HIGH_JUMP_UP) {
                state->mode=FOLLOW_CAMERA_HIGH_JUMP_DOWN; state->move_frames=PAL_FRAMES(g_cam_pivot_state_value_b);
                qcopy(state->move_to,state->move_from); qcopy(state->move_from,state->pos_up);
            } else {
                state->mode=FOLLOW_CAMERA_MOVE_DONE; state->blend_frames=g_cam_pivot_state_value_c;
                state->blend_rate=1.0f/IntToFloat(state->blend_frames);
            }
        }
        break;
    case 8:
        qcopy(result,state->pos_up);
        scalar=FastVecDot(&base_vec,axis);
        FastVecScale(&temp_vec,axis,scalar);
        FastVecSub(state,&base_vec,&temp_vec);
        break;
    case 9: case 10:
        FastVecScale(result,axis,FastVecDot(&base_vec,axis));
        FastVecSub(state,&base_vec,result);
        lerp_vector(result,result,state->move_from,g_cam_pivot_lerp_factor);
        break;
    default:
        FastVecScale(result,axis,FastVecDot(&base_vec,axis));
        FastVecSub(state,&base_vec,result);
        break;
    }
}
