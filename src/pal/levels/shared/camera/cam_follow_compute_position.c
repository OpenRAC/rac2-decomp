#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/camera.h"
/* cam_follow_compute_position_pal, the PAL copy of cam_follow_compute_position: the same C, where the 15 and 16 frame limits
   become 12 and 13 and the timers are scaled by (D * 5 + 2) / 6. */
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
} CamFollowComputeControl;
extern void hero_copy_vector_to_out(void *, void *);
extern int g_spherical_world_l00 MACRO_ADDR;
extern float g_cam_follow_distance_max __attribute__((sda));
extern float g_cam_follow_distance_min __attribute__((sda));
extern int g_camera_default_frame_count __attribute__((sda));
extern u16 g_weapon_anim_ctrl2_frames __attribute__((sda));
extern int g_weapon_aim_in_frames __attribute__((sda));
extern u16 g_weapon_anim_return_frames __attribute__((sda));
extern float g_weapon_aim15_level __attribute__((sda));
extern int g_weapon_anim_timer2_frames __attribute__((sda));
extern float g_cam_follow_lerp_factor __attribute__((sda));
extern CameraSystem g_camera_l00;
/* Works out where the follow camera wants to be: blends the stored offsets, in a state-dependent way,
   into the hero-relative position (PAL: 50 Hz timings). */
void cam_follow_compute_position_pal(Camera *camera, void *height_part)
{
    float hero_position[4], scratch[4];
    CamFollowComputeControl *ctl = (CamFollowComputeControl *)(camera->state_buf + 0x60);
    CameraFollow *cam = g_camera_l00.follow.pos;
    char *up_axis;
    char *work;
    int keep_height;
    float d;
    if (g_hero.magnet_mode != 0 || g_spherical_world_l00 != 0 || (ctl->hEE != 0 && g_hero.air_frames != 0)) {
        ctl->hEC = 0xC;
        ctl->fD6 = 1;
        ctl->hEE = 1;
        FastVecScale(ctl->a10, cam->up_target, FastVecDot(ctl, cam->up_target));
        qcopy(ctl->a20, ctl->a10);
        if ((u32)(ctl->st - 5) < 3 || ctl->st == 3)
            cam_compute_offset(ctl->a30, 1, g_weapon_aim15_level * 0.5f);
    } else {
        short st = ctl->hEE;
        if (st == 1) {
            float r;
            FastVecScale(ctl->a10, cam->up_target, FastVecDot(ctl, cam->up_target));
            qcopy(ctl->a20, ctl->a10);
            if ((u32)(ctl->st - 5) < 3 || ctl->st == 3)
                cam_compute_offset(ctl->a30, 1, g_weapon_aim15_level * 0.5f);
            r = IntToFloat(ctl->hD8);
            r = r / IntToFloat(0xC);
            ctl->hD8 = FloatToInt(IntToFloat(ctl->hEC) * r);
            ctl->hEE = 2;
        } else {
            if (st >= 2) {
                FastVecScale(ctl->a10, cam->up_target, FastVecDot(ctl, cam->up_target));
                qcopy(ctl->a20, ctl->a10);
                if ((u32)(ctl->st - 5) < 3 || ctl->st == 3)
                    cam_compute_offset(ctl->a30, 1, g_weapon_aim15_level * 0.5f);
                ctl->hEE = ctl->hEE + 1;
                if (ctl->hEE >= 0xD)
                    ctl->hEE = 0;
            }
        }
    }
    up_axis = cam->up_target;
    hero_copy_vector_to_out(camera, hero_position);
    if (g_hero.state.current == HERO_STATE_FATAL_FALL) {
        FastVecScale(height_part, up_axis, FastVecDot(ctl, up_axis));
        FastVecSub(ctl, ctl, height_part);
        FastVecScale(height_part, up_axis, FastVecDot(up_axis, ctl->a60));
        qcopy(ctl->a10, height_part);
        if (ctl->st != 0xB) {
            ctl->st = 0xB;
            {
                FollowCameraState *o;
                int frames;
                qcopy(camera->type_data, camera);
                o = camera->state_buf;
                frames = PAL_FRAMES(g_camera_default_frame_count);
                { FollowCameraView *m = &o->view;
                m->blend_frames = frames;
                m->blend_rate = 1.0f / IntToFloat((s16)frames); }
            }
        }
    } else {
        switch (ctl->st) {
        case 2:
            if (g_hero.state.current == HERO_STATE_WALL_JUMP
                || (g_hero.past_jump_apex != 0 && g_hero.ground_distance > 0.2f)) {
                u16 frames;
                if (g_hero.state.current != HERO_STATE_WALL_JUMP) {
                    d = cam_compute_signed_angle_to_point(camera, ctl->rB0);
                    if (!(d < g_cam_follow_distance_min) && !(g_cam_follow_distance_max < d))
                        goto next;
                }
                ctl->st = 1;
                frames = g_weapon_anim_ctrl2_frames;
                ctl->tC6 = frames;
                ctl->invC8 = 1.0f / IntToFloat((s16)frames);
            }
        next:
            keep_height = 0;
            if (g_hero.frames_off_ground != 0 && (g_hero.past_jump_apex == 0 || g_hero.past_apex_frames >= 0x10)) {
                keep_height = 1;
            } else {
                if (cam_resolve_position(scratch, 1) != 1)
                    keep_height = 1;
                else if (FastVecDot(scratch, up_axis) < FastVecLength(ctl->a10))
                    keep_height = 1;
            }
            work = (char *)scratch;
            if (keep_height) {
                qcopy(height_part, ctl->a10);
                FastVecScale(work, up_axis, FastVecDot(hero_position, up_axis));
                FastVecSub(ctl, hero_position, work);
            } else {
                cam_resolve_position(work, 1);
                FastVecScale(height_part, up_axis, FastVecDot(work, up_axis));
                FastVecSub(ctl, work, height_part);
            }
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            {
                lerp_vector(ctl->a10, ctl->a30, ctl->a20, (float)ctl->tD4 * ctl->rCC);
                if (ctl->fD7 == 0 && coll_test_point(camera->pos, 0x12, 0, 0.2f) != 0) {
                    qcopy(ctl->a30, ctl->a10);
                    ctl->fD7 = 1;
                }
                qcopy(height_part, ctl->a10);
                d = FastVecDot(hero_position, up_axis);
                work = (char *)scratch;
                FastVecScale(work, up_axis, d);
                FastVecSub(ctl, hero_position, work);
                if (FastDecTimer(&ctl->tD4) != 0) {
                    if (ctl->st == 9) {
                        ctl->st = 0xA;
                        ctl->tD4 = PAL_FRAMES(g_weapon_anim_timer2_frames);
                        qcopy(ctl->a20, ctl->a10);
                        FastVecScale(work, up_axis, ctl->rD0);
                        FastVecSub(ctl->a30, ctl->a20, work);
                    } else if (ctl->st == 6) {
                        ctl->st = 7;
                        ctl->tD4 = PAL_FRAMES(g_weapon_aim_in_frames);
                        qcopy(ctl->a30, ctl->a20);
                        qcopy(ctl->a20, ctl->a10);
                    } else {
                        u16 frames;
                        ctl->st = 4;
                        frames = g_weapon_anim_return_frames;
                        ctl->tC6 = frames;
                        ctl->invC8 = 1.0f / IntToFloat((s16)frames);
                    }
                }
            }
            break;
        case 8:
            qcopy(height_part, ctl->a10);
            d = FastVecDot(hero_position, up_axis);
            work = (char *)scratch;
            FastVecScale(work, up_axis, d);
            FastVecSub(ctl, hero_position, work);
            break;
        case 9:
        case 10:
            FastVecScale(height_part, up_axis, FastVecDot(hero_position, up_axis));
            FastVecSub(ctl, hero_position, height_part);
            lerp_vector(height_part, height_part, ctl->a20, g_cam_follow_lerp_factor);
            break;
        default:
            FastVecScale(height_part, up_axis, FastVecDot(hero_position, up_axis));
            FastVecSub(ctl, hero_position, height_part);
            break;
        }
    }
}
