/* cam_follow_update_us2, the USA v2.00 copy of cam_follow_update: the same C, where the state test reads
   g_camera_follow_state_l00 (+0x264) through value temp and the second-mode branch also clears +0x98 of the object at +0xC4. */
#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"
#include "game/camera.h"
#include "globals/camera_move_state.h"
#include "structs/camera.h"

typedef struct CameraParams {
    short h0;
    short flags;
    float distance, height, f0c, f10;
    float f14;
    float f18;
} CameraParams;

typedef struct CameraOffsets {
    float position[4];
    char pad10[0x40-0x10];
    float vector40[4], vector50[4], vector60[4];
    char pad70[0x90-0x70];
    float vector90[4];
    char pada0[0xb0-0xa0];
    float distance;
    char padb4[0xe4-0xb4];
    float weight;
    char pade8[8];
    float fF0;
    int ticks;
    char padf8[8];
} CameraOffsets;

typedef struct FollowParameters {
    float vector[4], copy[4];
    char pad20[0xc];
    float distance, height;
    char pad34[0x90-0x34];
} FollowParameters;

typedef struct CameraRates {
    char pad0[0x30];
    int i30;
    char pad34[8];
    float f3c;
    int i40;
    float f44;
    char pad48[6];
    short h4e;
} CameraRates;

typedef struct CameraVars {
    float position[4];
    short h10, timer12, timer14, timer16;
    char pad18[8];
    CameraParams params;
    char pad3c[0x60-0x3c];
    CameraOffsets offsets;
    FollowParameters follow;
    CameraRates rates;
    int state[5];
} CameraVars;

typedef struct CameraMoby {
    char pad0[0x30];
    float position[4];
    char pad40[0x70-0x40];
    CameraVars *vars;
} CameraMoby;

typedef struct CameraHooks {
    char pad0[0x10];
    void (*update)(void);
} CameraHooks;

extern int g_current_map_index MACRO_ADDR;
typedef struct FollowCameraGlobal {
    char pad0[0x284];
    char *target;
    int target_ticks;
    char pad28c[0x3a0-0x28c];
    CameraHooks hooks;
    char pad3b4[0x404-0x3b4];
    int state;
} FollowCameraGlobal;
extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00;
extern Moby *g_nearby_mobys_l00[];
extern float g_camera_default_view_y __attribute__((sda)), g_cam_follow_aim_distance __attribute__((sda)), g_cam_follow_distance_target __attribute__((sda));
extern float g_cam_follow_height_target __attribute__((sda)), g_cam_follow_rate_b __attribute__((sda)), g_cam_follow_rate_a __attribute__((sda));
extern float g_cam_follow_timer_threshold __attribute__((sda)), g_cam_follow_speed_max __attribute__((sda));
extern int g_cam_follow_mode_flag __attribute__((sda));
extern float g_follow_cam_lerp_factor_l00;
extern int coll_process_hit(void *,int,Moby *,int,float);
/* follow_camera_set_up_spring in most levels; its twin func_L16_0042FB58 in levels 16, 22, 23 and 26. */

/* Per-frame follow camera update (US2 copy of cam_follow_update): applies the camera settings for the hero's current state, tracks the lock-on target and eases the follow speed. */
void cam_follow_update_us2(CameraMoby *camera_moby)
{
    float temp[4];
    Moby *target;
    CameraVars *camera_vars=camera_moby->vars;
    int *state=camera_vars->state;
    CameraRates *camera_rates=&camera_vars->rates;
    CameraOffsets *cam_offsets=&camera_vars->offsets;
    int special=0, override_mode=cam_update_overrides(), i, hit_count;
    float a,b;
    if (g_hero.state.current==HERO_STATE_FREEZE_IN_WATER || g_hero.state.current==HERO_STATE_DEADLY_GROUND_SINK) camera_rates->h4e=1;
    if (!g_hero.grounded_frames || cam_offsets->ticks) {
        float a=cam_offsets->fF0;
        if (a>2.0f) a=2.0f;
        cam_offsets->weight=(g_camera_default_view_y-0.002f)*(a*0.5f)+0.002f;
        if (g_hero.grounded_frames) fast_dec_word_timer(&cam_offsets->ticks);
        else cam_offsets->ticks=15;
    }
    if (g_hero.state.control_mode==HERO_MODE_LEVITATOR) {
        camera_moby->vars->offsets.distance=0.75f;
        follow_camera_set_up_spring(0.04f,0.2f);
    }
    if (g_current_map_index==LEVEL_OOZLA && g_hero.state.current==HERO_STATE_SLIDE && g_hero.motion.pos[2]>75.0f && g_hero.motion.pos[2]<105.0f) {
        follow_camera_set_auto_pitch(DEG(50));
        follow_camera_lock_stick();
    }
    if (g_hero.camera_id==HERO_CAMERA_LEDGE && g_hero.ledge_camera_timer) {
        a=FastAddRotations(g_hero.ledge_normal_yaw,DEG(180));
        temp[0]=FastCos(a);
        temp[1]=FastSin(a);
        temp[2]=0;
        follow_camera_turn_to_direction_at(temp,DEG(12),temp[2]);
        follow_camera_start_slide();
    }
    if (g_hero.state.control_mode==HERO_MODE_SWIM) {
        camera_moby->vars->offsets.distance=0.25f;
        follow_camera_set_height(0.5f,0.003f);
    }
    if (g_hero.state.control_mode==HERO_MODE_GLIDE && !g_spherical_world_l00) {
        CameraOffsets *specialVars=&camera_moby->vars->offsets; special=1;
        if (g_hero.vehicle_mode==HERO_AS_CLANK && override_mode==-1) {
            specialVars->distance=0.25f;
            follow_camera_set_height(1.5f,0.003f);
        } else {
            specialVars->distance=0.25f;
            follow_camera_set_height(2.5f,0.003f);
        }
    }
    if (g_hero.state.control_mode==HERO_MODE_SLIDE) camera_moby->vars->offsets.distance=0.25f;
    if (g_hero.vehicle_mode==HERO_AS_CLANK) {
        if (!state[0] && override_mode==-1) {
            CameraOffsets *followVars=&camera_moby->vars->offsets;
            follow_camera_set_distance(1,3.0f,0.003f);
            if (!special) { followVars->distance=1.0f;follow_camera_set_height(1.0f,0.003f); }
        }
        camera_moby->vars->rates.f3c=0.6f;
    }
    if (g_hero.vehicle_mode==HERO_AS_GIANT_CLANK) {
        CameraMoveState *cam=(CameraMoveState *)g_camera_l00.follow.pos;
        if (state[4]<2) {
            follow_camera_set_look_height(0,g_cam_follow_aim_distance,0.005f);
            follow_camera_set_distance(1,g_cam_follow_distance_target,0.003f);
            follow_camera_set_height(g_cam_follow_height_target,0.003f);
            if (g_camera_l00.water_frames<2) {
                CameraVars *base=camera_moby->vars;
                FollowParameters *follow=&base->follow;
                float *pos=camera_moby->position,*dir=g_hero.motion.pos,*aim=cam_offsets->vector50;
                follow->distance=g_cam_follow_distance_target;
                follow->height=g_cam_follow_height_target;
                cam_offsets->distance=g_cam_follow_aim_distance;
                cam_follow_update_orientation(1);
                {
                CameraRates *rates=&camera_moby->vars->rates;
                CameraVars *vars=camera_moby->vars;
                CameraParams *params=&vars->params;
                FastVecScale(temp,g_hero.gravity_dir,-follow->height);
                FastVecAdd(aim,dir,temp);
                FastVecSub(follow,pos,aim);
                qcopy(base->follow.copy,follow->vector);
                FastVecScale(temp,g_hero.gravity_dir,-cam_offsets->distance);
                FastVecAdd(cam_offsets->vector40,dir,temp);
                qcopy(cam_offsets->vector90,cam_offsets->vector40);
                qcopy(cam_offsets->position,dir);
                qcopy(cam_offsets->vector60,cam_offsets->position);
                qcopy(vars,pos);
                qcopy((char *)vars+0x210,pos);
                rates->i30=0;params->f14=0.0f;
                params->distance=cam_offsets->distance;
                {
                    float zero=params->f14;
                    params->height=follow->height;
                    params->flags=0;
                    params->f18=zero;
                    params->f10=zero;
                    params->f0c=zero;
                }
                }
            }
        }
        follow_camera_no_pull_back();
        target=cam->unk_0C4;
        if (target) target->collision=0;
        {
            CameraRates *rates=&camera_moby->vars->rates;
            rates->f3c=g_cam_follow_rate_a;
            rates->f44=g_cam_follow_rate_b;
        }
    }
    {
    CameraHooks *hooks=(CameraHooks *)&g_camera_l00.target_look.camera;
    FollowCameraGlobal *camera;
    if (hooks->update) hooks->update();
    camera=(FollowCameraGlobal *)((char *)hooks-0x3a0);
    target=camera->target;
    if (target && state[4]<2) {
        int target_state=target->state;
        if (target_state==254) camera->target=0;
        else if (target_state==253) camera->target=0;
        else {
            if (math_fabs(g_pad_state.analog[0])>=0.3f || math_fabs(g_pad_state.analog[1])>=0.3f) camera->target_ticks=640;
            if (g_camera_l00.follow.look_frames>400) {
                fast_dec_word_timer(&g_camera_l00.follow.look_frames);
                if (g_camera_l00.follow.look_frames<401) g_camera_l00.follow.look_frames=0;
            } else {
                g_camera_l00.follow.look_frames++;
                if (g_camera_l00.follow.look_frames>400) g_camera_l00.follow.look_frames=400;
                a=IntToFloat(g_camera_l00.follow.look_frames);a/=IntToFloat(400);
                follow_camera_turn_to_point_at(g_camera_l00.follow.look_moby->position,a*DEG(90),0.0f);
                follow_camera_start_slide();follow_camera_set_lateral_spring(0.03f,0.2f);
            }
        }
    }
    }
    if (g_hero.lock_target && (signed char)g_hero.lock_target->state>=0) {
        g_camera_l00.follow.look_frames++;
        if (g_camera_l00.follow.look_frames>400) g_camera_l00.follow.look_frames=400;
        a=IntToFloat(g_camera_l00.follow.look_frames);a/=IntToFloat(400);
        follow_camera_turn_to_point_at(g_hero.lock_target->position,a*DEG(90),0.0f);
        follow_camera_start_slide();follow_camera_set_lateral_spring(0.03f,0.2f);
    }
    if (!g_camera_l00.follow.look_moby && !g_hero.lock_target) g_camera_l00.follow.look_frames=0;
    if (g_hero.state.current==HERO_STATE_BOUNCE_JUMP) {
        follow_camera_start_slide();follow_camera_set_lateral_spring(1,1);
        follow_camera_set_up_spring(0.06f,0.2f);follow_camera_no_pull_back();
    }
    if (g_hero.state.current==HERO_STATE_CHARGE_BOOTS) {
        follow_camera_set_lateral_spring(0.04f,0.2f);
        follow_camera_turn_to_direction_at(g_hero.moby->rot_rows,DEG(45),0);
        follow_camera_set_distance(0,3,0.003f);follow_camera_no_pull_back();
    }
    if (state[4]<2 && g_hero.state.current!=HERO_STATE_BOUNCE_JUMP &&
        (g_hero.state.current==126 || g_hero.state.current==HERO_STATE_LEVITATOR || g_hero.locked_on) && (g_pad_state.held&(PAD_L2 | PAD_R2))) {
        CameraVars *resetVars;
        set_follow_camera_orbit_clamp_mode(0);follow_camera_start_slide();follow_camera_set_lateral_spring(0.04f,0.2f);
        resetVars=camera_moby->vars;resetVars->timer16=0;resetVars->timer12=0;resetVars->timer14=0;
    } else if (g_cam_follow_mode_flag) {
        CameraVars *timerVars=camera_moby->vars;
        CameraMoveState *cam=(CameraMoveState *)g_camera_l00.follow.pos;
        a=0;
        for(i=0;i<4;i++) { temp[i]=FastDiffRots(cam->samples[i],cam->samples[i+1]);a+=temp[i]; }
        b=5.0f;a*=0.25f;b=a*b;if(b>1)b=1;b=1-b;
        if (b<g_cam_follow_timer_threshold) timerVars->timer12=32;
        if (timerVars->timer12) {
            if (FastDecTimer(&timerVars->timer12)) timerVars->timer14=45;
            follow_camera_start_slide();timerVars->timer16++;
            if (timerVars->timer16>30) timerVars->timer16=30;
            a=IntToFloat(timerVars->timer16);a/=IntToFloat(30);
            follow_camera_set_lateral_spring((g_cam_follow_speed_max-0.015f)*a+0.015f,0.2f);
            g_follow_cam_lerp_factor_l00=0;
        } else {
            if (timerVars->timer14) {
                FastDecTimer(&timerVars->timer14);
                a=IntToFloat(timerVars->timer14);a/=IntToFloat(45);
                a*=-0.85f;
                a+=0.85f;
                g_follow_cam_lerp_factor_l00=a;
                timerVars->timer16=0;
            } else {
                timerVars->timer16=0;
                g_follow_cam_lerp_factor_l00=0.85f;
            }
        }
    }
    state[4]=0;
    hit_count=coll_process_hit(g_hero.motion.pos,1,g_hero.moby,0,15.0f);
    if (hit_count>0) {
    int targetIndex;
    for(targetIndex=0;targetIndex<hit_count;targetIndex++) {
        TargetInfo *target_vars=moby_get_target_info(g_nearby_mobys_l00[targetIndex]);
        if (target_vars && (float)*(unsigned char *)(&target_vars->pushes_camera)!=0.0f) { state[4]=1;break; }
    }
    }
}
