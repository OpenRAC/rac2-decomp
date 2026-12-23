#include "common.h"
typedef int Quad __attribute__((mode(TI)));
#define B(p,n) (*(unsigned char *)((char *)(p)+(n)))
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
typedef struct HeroCameraSource {
    char pad0[0x80];
    float position[4];
    char pad90[0x21a-0x90];
    short h21a;
    char pad21c[0x2c0-0x21c];
    float direction[4];
    char pad2d0[0x340-0x2d0];
    int i340;
    char pad344[0x574-0x344];
    float f574;
    char pad578[0x1450-0x578];
    char *p1450;
    short h1454;
    char pad1456[0x2290-0x1456];
    char *p2290;
    int state;
    int i2298;
    int moveState;
    char pad22a0[0x22b4-0x22a0];
    unsigned char b22b4;
    char pad22b5[0x24a0-0x22b5];
    int i24a0;
} HeroCameraSource;
extern HeroCameraSource g_hero_state;
typedef struct CameraInput {
    char pad0[0x100];
    float stickX, stickY;
    char pad108[0x1a0-0x108];
    int buttons;
} CameraInput;
extern CameraInput g_pad_state;
extern int g_current_map_index MACRO_ADDR;
typedef struct CameraHooks {
    char pad0[0x10];
    void (*update)(void);
} CameraHooks;
typedef struct FollowCameraGlobal {
    char pad0[0x284];
    char *target;
    int targetTicks;
    char pad28c[0x3a0-0x28c];
    CameraHooks hooks;
    char pad3b4[0x404-0x3b4];
    int state;
} FollowCameraGlobal;
extern FollowCameraGlobal g_scalar_transition_state;
typedef struct CameraInputSamples {
    char pad0[0xac];
    float samples[5];
} CameraInputSamples;
extern CameraInputSamples g_camera_move_state;
extern int g_hero_locked_flag;
extern char *g_area_hit_targets[];
extern float g_camera_default_view_y __attribute__((sda)), g_cam_follow_aim_distance __attribute__((sda)), g_cam_follow_distance_target __attribute__((sda));
extern float g_cam_follow_height_target __attribute__((sda)), g_cam_follow_rate_b __attribute__((sda)), g_cam_follow_rate_a __attribute__((sda));
extern float g_cam_follow_timer_threshold __attribute__((sda)), g_cam_follow_speed_max __attribute__((sda));
extern int g_cam_follow_mode_flag __attribute__((sda));
extern float g_follow_cam_lerp_factor;
extern int cam_update_overrides(void);
extern int math_fast_float_d(int *);
extern int FastDecTimer(short *);
extern float math_fabs(float), math_fast_sin_or_cos_a(float), math_fast_sin_or_cos_b(float);
extern float FastAddRotations(float,float), FastDiffRots(float,float), IntToFloat(int);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *), FastVecSub(void *,void *,void *);
extern int coll_process_hit(void *,int,int,int,float);
extern char *moby_get_private_value_0(char *);
extern void cam_follow_update_orientation(int);
/* func_L00_00424BB8 in every level; levels 16, 22, 23 and 26 also have the q+0x20 setter func_L16_0042FB10. */
extern void ref_L00_004224D0_00(float,float);
extern void cam_set_tuning_value(float);
extern void cam_set_input_flags(void),cam_set_lock_flag(void),cam_set_snap_flag(void);
extern void cam_set_strength_and_steer(char *,float,float),cam_set_strength_and_steer_target(char *,float,float);
extern void follow_camera_set_height(float,float),follow_camera_set_distance(int,float,float);
extern void cam_set_aim_offset_target(int,float,float),cam_set_speeds_if_nonzero(float,float);
extern void set_follow_camera_orbit_clamp_mode(int);

/* Updates the follow camera each frame: sets its distance, height and speed to suit what the hero is doing, eases toward a locked-on target, and tracks whether something is blocking the view. */
void cam_follow_update(CameraMoby *camera_moby)
{
    float temp[4];
    CameraVars *camera_vars=camera_moby->vars;
    int *state=camera_vars->state;
    CameraRates *camera_rates=&camera_vars->rates;
    CameraOffsets *offsets=&camera_vars->offsets;
    int special=0, override_mode=cam_update_overrides(), i, hit_count;
    float a,b;
    if (g_hero_state.state==124 || g_hero_state.state==120) camera_rates->h4e=1;
    if (!g_hero_state.i340 || offsets->ticks) {
        float a=offsets->fF0;
        if (a>2.0f) a=2.0f;
        offsets->weight=(g_camera_default_view_y-0.002f)*(a*0.5f)+0.002f;
        if (g_hero_state.i340) math_fast_float_d(&offsets->ticks);
        else offsets->ticks=15;
    }
    if (g_hero_state.moveState==30) {
        camera_moby->vars->offsets.distance=0.75f;
        ref_L00_004224D0_00(0.04f,0.2f);
    }
    if (g_current_map_index==1 && g_hero_state.state==48 && g_hero_state.position[2]>75.0f && g_hero_state.position[2]<105.0f) {
        cam_set_tuning_value(0.8726646900177002f);
        cam_set_input_flags();
    }
    if (g_hero_state.i24a0==13 && g_hero_state.h21a) {
        a=FastAddRotations(g_hero_state.f574,3.1415929794311523f);
        temp[0]=math_fast_sin_or_cos_a(a);
        temp[1]=math_fast_sin_or_cos_b(a);
        temp[2]=0;
        cam_set_strength_and_steer((char *)temp,0.20943953f,temp[2]);
        cam_set_lock_flag();
    }
    if (g_hero_state.moveState==17) {
        camera_moby->vars->offsets.distance=0.25f;
        follow_camera_set_height(0.5f,0.003f);
    }
    if (g_hero_state.moveState==5 && !g_hero_locked_flag) {
        CameraOffsets *specialVars=&camera_moby->vars->offsets; special=1;
        if (g_hero_state.b22b4==1 && override_mode==-1) {
            specialVars->distance=0.25f;
            follow_camera_set_height(1.5f,0.003f);
        } else {
            specialVars->distance=0.25f;
            follow_camera_set_height(2.5f,0.003f);
        }
    }
    if (g_hero_state.moveState==16) camera_moby->vars->offsets.distance=0.25f;
    if (g_hero_state.b22b4==1) {
        if (!state[0] && override_mode==-1) {
            CameraOffsets *followVars=&camera_moby->vars->offsets;
            follow_camera_set_distance(1,3.0f,0.003f);
            if (!special) { followVars->distance=1.0f;follow_camera_set_height(1.0f,0.003f); }
        }
        camera_moby->vars->rates.f3c=0.6f;
    }
    if (g_hero_state.b22b4==2) {
        if (state[4]<2) {
            cam_set_aim_offset_target(0,g_cam_follow_aim_distance,0.005f);
            follow_camera_set_distance(1,g_cam_follow_distance_target,0.003f);
            follow_camera_set_height(g_cam_follow_height_target,0.003f);
            if (g_scalar_transition_state.state<2) {
                CameraVars *base=camera_moby->vars;
                FollowParameters *follow=&base->follow;
                float *pos=camera_moby->position,*dir=g_hero_state.position,*aim=offsets->vector50;
                follow->distance=g_cam_follow_distance_target;
                follow->height=g_cam_follow_height_target;
                offsets->distance=g_cam_follow_aim_distance;
                cam_follow_update_orientation(1);
                {
                CameraRates *rates=&camera_moby->vars->rates;
                CameraVars *vars=camera_moby->vars;
                CameraParams *params=&vars->params;
                FastVecScale(temp,g_hero_state.direction,-follow->height);
                FastVecAdd(aim,dir,temp);
                FastVecSub(follow,pos,aim);
                qcopy(base->follow.copy,follow->vector);
                FastVecScale(temp,g_hero_state.direction,-offsets->distance);
                FastVecAdd(offsets->vector40,dir,temp);
                qcopy(offsets->vector90,offsets->vector40);
                qcopy(offsets->position,dir);
                qcopy(offsets->vector60,offsets->position);
                qcopy(vars,pos);
                qcopy((char *)vars+0x210,pos);
                rates->i30=0;params->f14=0.0f;
                params->distance=offsets->distance;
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
        cam_set_snap_flag();
        {
            CameraRates *rates=&camera_moby->vars->rates;
            rates->f3c=g_cam_follow_rate_a;
            rates->f44=g_cam_follow_rate_b;
        }
    }
    {
    CameraHooks *hooks=&g_scalar_transition_state.hooks;
    FollowCameraGlobal *camera;
    char *target;
    if (hooks->update) hooks->update();
    camera=(FollowCameraGlobal *)((char *)hooks-0x3a0);
    target=camera->target;
    if (target && state[4]<2) {
        int target_state=B(target,0x20);
        if (target_state==254) camera->target=0;
        else if (target_state==253) camera->target=0;
        else {
            if (math_fabs(g_pad_state.stickX)>=0.3f || math_fabs(g_pad_state.stickY)>=0.3f) camera->targetTicks=640;
            if (g_scalar_transition_state.targetTicks>400) {
                math_fast_float_d(&g_scalar_transition_state.targetTicks);
                if (g_scalar_transition_state.targetTicks<401) g_scalar_transition_state.targetTicks=0;
            } else {
                g_scalar_transition_state.targetTicks++;
                if (g_scalar_transition_state.targetTicks>400) g_scalar_transition_state.targetTicks=400;
                a=IntToFloat(g_scalar_transition_state.targetTicks);a/=IntToFloat(400);
                cam_set_strength_and_steer_target(g_scalar_transition_state.target+0x10,a*1.5707964897155762f,0.0f);
                cam_set_lock_flag();cam_set_speeds_if_nonzero(0.03f,0.2f);
            }
        }
    }
    }
    if (g_hero_state.p1450 && *(signed char *)(g_hero_state.p1450+0x20)>=0) {
        g_scalar_transition_state.targetTicks++;
        if (g_scalar_transition_state.targetTicks>400) g_scalar_transition_state.targetTicks=400;
        a=IntToFloat(g_scalar_transition_state.targetTicks);a/=IntToFloat(400);
        cam_set_strength_and_steer_target(g_hero_state.p1450+0x10,a*1.5707964897155762f,0.0f);
        cam_set_lock_flag();cam_set_speeds_if_nonzero(0.03f,0.2f);
    }
    if (!g_scalar_transition_state.target && !g_hero_state.p1450) g_scalar_transition_state.targetTicks=0;
    if (g_hero_state.state==129) {
        cam_set_lock_flag();cam_set_speeds_if_nonzero(1,1);
        ref_L00_004224D0_00(0.06f,0.2f);cam_set_snap_flag();
    }
    if (g_hero_state.state==123) {
        cam_set_speeds_if_nonzero(0.04f,0.2f);
        cam_set_strength_and_steer(g_hero_state.p2290+0xc0,0.7853982448577881f,0);
        follow_camera_set_distance(0,3,0.003f);cam_set_snap_flag();
    }
    if (state[4]<2 && g_hero_state.state!=129 &&
        (g_hero_state.state==126 || g_hero_state.state==130 || g_hero_state.h1454) && (g_pad_state.buttons&3)) {
        CameraVars *resetVars;
        set_follow_camera_orbit_clamp_mode(0);cam_set_lock_flag();cam_set_speeds_if_nonzero(0.04f,0.2f);
        resetVars=camera_moby->vars;resetVars->timer16=0;resetVars->timer12=0;resetVars->timer14=0;
    } else if (g_cam_follow_mode_flag) {
        CameraVars *timerVars=camera_moby->vars;a=0;
        for(i=0;i<4;i++) { temp[i]=FastDiffRots(g_camera_move_state.samples[i],g_camera_move_state.samples[i+1]);a+=temp[i]; }
        b=5.0f;a*=0.25f;b=a*b;if(b>1)b=1;b=1-b;
        if (b<g_cam_follow_timer_threshold) timerVars->timer12=32;
        if (timerVars->timer12) {
            if (FastDecTimer(&timerVars->timer12)) timerVars->timer14=45;
            cam_set_lock_flag();timerVars->timer16++;
            if (timerVars->timer16>30) timerVars->timer16=30;
            a=IntToFloat(timerVars->timer16);a/=IntToFloat(30);
            cam_set_speeds_if_nonzero((g_cam_follow_speed_max-0.015f)*a+0.015f,0.2f);
            g_follow_cam_lerp_factor=0;
        } else {
            if (timerVars->timer14) {
                FastDecTimer(&timerVars->timer14);
                a=IntToFloat(timerVars->timer14);a/=IntToFloat(45);
                a*=-0.85f;
                a+=0.85f;
                g_follow_cam_lerp_factor=a;
                timerVars->timer16=0;
            } else {
                timerVars->timer16=0;
                g_follow_cam_lerp_factor=0.85f;
            }
        }
    }
    state[4]=0;
    hit_count=coll_process_hit(g_hero_state.position,1,(int)g_hero_state.p2290,0,15.0f);
    if (hit_count>0) {
    int targetIndex;
    for(targetIndex=0;targetIndex<hit_count;targetIndex++) {
        char *target_vars=moby_get_private_value_0(g_area_hit_targets[targetIndex]);
        if (target_vars && (float)B(target_vars,0xd)!=0.0f) { state[4]=1;break; }
    }
    }
}
