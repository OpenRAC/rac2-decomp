#include "names.h"
/* Follow-camera state (object +0x70, +0x60): the 0x74 and per-state cases, with the offset from the target. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
typedef struct {
    float base[4];
    float a10[4];
    float a20[4];
    float a30[4];
    char pad40[0x20];
    float a60[4];
    char pad70[0x40];
    float rB0;
    char padB4[0x10];
    u8 st;
    char padC5;
    s16 tC6;
    float invC8;
    float rCC;
    float rD0;
    s16 tD4;
    u8 fD6;
    u8 fD7;
    s16 hD8;
    char padDA[0x12];
    s16 hEC;
    s16 hEE;
} Ctl;
extern int coll_test_point(void *, int, void *, float);
extern int FastDecTimer(void *);
extern void FastVecSub(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float FastVecLength(void *);
extern void hero_copy_vector_to_out(void *, void *);
extern int cam_resolve_position(void *, int);
extern float cam_compute_signed_angle_to_point(void *, float);
extern void cam_compute_offset(void *, int, float);
extern int g_hero_locked_flag MACRO_ADDR;
extern float g_cam_follow_distance_max __attribute__((sda));
extern float g_cam_follow_distance_min __attribute__((sda));
extern u16 g_camera_default_frame_count __attribute__((sda));
extern u16 g_weapon_anim_ctrl2_frames __attribute__((sda));
extern u16 g_weapon_aim_in_frames __attribute__((sda));
extern u16 g_weapon_anim_return_frames __attribute__((sda));
extern float g_weapon_aim15_level __attribute__((sda));
extern u16 g_weapon_anim_timer2_frames __attribute__((sda));
extern float g_cam_follow_lerp_factor __attribute__((sda));
extern char g_camera_move_state[];
/* Works out where the follow camera wants to be this frame, depending on its mode and what the
   hero is doing. The part along the up axis goes to `height_part`; the rest goes into the first
   vector of the camera's follow data. */
void cam_follow_compute_position(Camera *camera, void *height_part)
{
    float hero_position[4], scratch[4];
    Ctl *follow = (Ctl *)(((char *)camera->state_buf) + 0x60);
    CameraFollow *view = g_camera_move_state;
    char *up_axis;
    char *work;
    int keep_height;
    float d;
    if (g_hero.magnet_mode != 0 || g_hero_locked_flag != 0 || (follow->hEE != 0 && g_hero.air_frames != 0)) {
        follow->hEC = 0xF;
        follow->fD6 = 1;
        follow->hEE = 1;
        FastVecScale(follow->a10, view->up_target, FastVecDot(follow, view->up_target));
        qcopy(follow->a20, follow->a10);
        if ((u32)(follow->st - 5) < 3 || follow->st == 3)
            cam_compute_offset(follow->a30, 1, g_weapon_aim15_level * 0.5f);
    } else {
        short st = follow->hEE;
        if (st == 1) {
            float r;
            FastVecScale(follow->a10, view->up_target, FastVecDot(follow, view->up_target));
            qcopy(follow->a20, follow->a10);
            if ((u32)(follow->st - 5) < 3 || follow->st == 3)
                cam_compute_offset(follow->a30, 1, g_weapon_aim15_level * 0.5f);
            r = IntToFloat(follow->hD8);
            r = r / IntToFloat(0xF);
            follow->hD8 = FloatToInt(IntToFloat(follow->hEC) * r);
            follow->hEE = 2;
        } else {
            if (st >= 2) {
                FastVecScale(follow->a10, view->up_target, FastVecDot(follow, view->up_target));
                qcopy(follow->a20, follow->a10);
                if ((u32)(follow->st - 5) < 3 || follow->st == 3)
                    cam_compute_offset(follow->a30, 1, g_weapon_aim15_level * 0.5f);
                follow->hEE = follow->hEE + 1;
                if (follow->hEE >= 0x10)
                    follow->hEE = 0;
            }
        }
    }
    up_axis = view->up_target;
    hero_copy_vector_to_out(camera, hero_position);
    if (g_hero.state.current == HERO_STATE_FATAL_FALL) {
        FastVecScale(height_part, up_axis, FastVecDot(follow, up_axis));
        FastVecSub(follow, follow, height_part);
        FastVecScale(height_part, up_axis, FastVecDot(up_axis, follow->a60));
        qcopy(follow->a10, height_part);
        if (follow->st != 0xB) {
            follow->st = 0xB;
            {
                FollowCameraState *o;
                u16 frames;
                qcopy(camera->type_data, camera);
                frames = g_camera_default_frame_count;
                o = camera->state_buf;
                { FollowCameraView *m = &o->view;
                *(s16 *)m = frames;
                m->blend_rate = 1.0f / IntToFloat((s16)frames); }
            }
        }
    } else {
        switch (follow->st) {
        case 2:
            if (g_hero.state.current == HERO_STATE_WALL_JUMP
                || (g_hero.past_jump_apex != 0 && g_hero.ground_distance > 0.2f)) {
                u16 frames;
                if (g_hero.state.current != HERO_STATE_WALL_JUMP) {
                    d = cam_compute_signed_angle_to_point(camera, follow->rB0);
                    if (!(d < g_cam_follow_distance_min) && !(g_cam_follow_distance_max < d))
                        goto next;
                }
                follow->st = 1;
                frames = g_weapon_anim_ctrl2_frames;
                follow->tC6 = frames;
                follow->invC8 = 1.0f / IntToFloat((s16)frames);
            }
        next:
            keep_height = 0;
            if (g_hero.frames_off_ground != 0 && (g_hero.past_jump_apex == 0 || g_hero.past_apex_frames >= 0x10)) {
                keep_height = 1;
            } else {
                if (cam_resolve_position(scratch, 1) != 1 || FastVecDot(scratch, up_axis) < FastVecLength(follow->a10))
                    keep_height = 1;
            }
            work = (char *)scratch;
            if (keep_height) {
                qcopy(height_part, follow->a10);
                FastVecScale(work, up_axis, FastVecDot(hero_position, up_axis));
                FastVecSub(follow, hero_position, work);
            } else {
                cam_resolve_position(work, 1);
                FastVecScale(height_part, up_axis, FastVecDot(work, up_axis));
                FastVecSub(follow, work, height_part);
            }
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            {
                lerp_vector(follow->a10, follow->a30, follow->a20, (float)follow->tD4 * follow->rCC);
                if (follow->fD7 == 0 && coll_test_point(camera->pos, 0x12, 0, 0.2f) != 0) {
                    qcopy(follow->a30, follow->a10);
                    follow->fD7 = 1;
                }
                qcopy(height_part, follow->a10);
                d = FastVecDot(hero_position, up_axis);
                work = (char *)scratch;
                FastVecScale(work, up_axis, d);
                FastVecSub(follow, hero_position, work);
                if (FastDecTimer(&follow->tD4) != 0) {
                    if (follow->st == 9) {
                        follow->st = 0xA;
                        follow->tD4 = g_weapon_anim_timer2_frames;
                        qcopy(follow->a20, follow->a10);
                        FastVecScale(work, up_axis, follow->rD0);
                        FastVecSub(follow->a30, follow->a20, work);
                    } else if (follow->st == 6) {
                        follow->st = 7;
                        follow->tD4 = g_weapon_aim_in_frames;
                        qcopy(follow->a30, follow->a20);
                        qcopy(follow->a20, follow->a10);
                    } else {
                        u16 frames;
                        follow->st = 4;
                        frames = g_weapon_anim_return_frames;
                        follow->tC6 = frames;
                        follow->invC8 = 1.0f / IntToFloat((s16)frames);
                    }
                }
            }
            break;
        case 8:
            qcopy(height_part, follow->a10);
            d = FastVecDot(hero_position, up_axis);
            work = (char *)scratch;
            FastVecScale(work, up_axis, d);
            FastVecSub(follow, hero_position, work);
            break;
        case 9:
        case 10:
            FastVecScale(height_part, up_axis, FastVecDot(hero_position, up_axis));
            FastVecSub(follow, hero_position, height_part);
            lerp_vector(height_part, height_part, follow->a20, g_cam_follow_lerp_factor);
            break;
        default:
            FastVecScale(height_part, up_axis, FastVecDot(hero_position, up_axis));
            FastVecSub(follow, hero_position, height_part);
            break;
        }
    }
}
