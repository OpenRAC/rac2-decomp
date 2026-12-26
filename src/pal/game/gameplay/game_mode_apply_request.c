#include "common.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/ui.h"

extern void *g_mode_leave_jump_table[];
extern void *g_mode_enter_jump_table[];
extern int g_current_game_mode;
extern int g_previous_game_mode;
extern int g_requested_game_mode;
extern int g_request_enabled_flag __attribute__((nosda));
extern int g_requested_setting_b __attribute__((sda));
extern int g_requested_mode_arg_a __attribute__((sda));
extern int g_requested_mode_arg_b __attribute__((sda));
extern char *g_requested_mode_done_flag __attribute__((sda));
extern float g_mode_fade_scale;
extern float g_screen_fade;
extern int g_mode_change_flag;
extern float g_fov_tangent __attribute__((nosda));
extern int g_moby_hide_mode_a;
extern void restore_menu_display_state_pal(void);
extern void menu_end(void);
extern void mpeg_resume_after_movie(void);
extern void cutscene_end_pal(void);
extern void scene_end_playback_pal(void);
extern void shop_reset_menu_camera_pal(void);
extern void moby_show_all(void);
extern void game_noop(void);
extern void credits_end_pal(void);
extern void request_set_setting_a_pal(int);
extern void menu_init_pause_state_pal(int);
extern void menu_set_mode(int, int);
extern void mpeg_start_movie_from_toc(int);
extern void cutscene_start_pal(int);
extern void scene_init_playback_state(void);
extern void scene_init_list(int);
extern void scene_reset_state_on_start_pal(void);
extern void OpenVendorMenu_pal(int);
extern void moby_hide_all(int, int);
extern void BeginPreviewTransition_pal(void);
extern void credits_begin_pal(void);

/* Applies a requested change of mode: g_requested_game_mode holds the requested mode (-2 when none) and
   g_current_game_mode the current one. The first switch runs the handler of the mode being left and the
   second the handler of the mode being entered; unless that one holds the change (hold), the
   request becomes the current mode and is cleared. */
void game_mode_apply_request_pal(void)
{
    int mode = g_current_game_mode;
    int sel;
    int hold;
    g_previous_game_mode = mode;
    if (g_requested_game_mode == GAME_MODE_NONE)
        return;
    if (g_requested_setting_b > 0) {
        g_requested_setting_b--;
        return;
    }
    if (g_request_enabled_flag == 0)
        return;
    switch (mode) {
    case 3:
            if (g_requested_game_mode != GAME_MODE_MESSAGE || g_requested_mode_arg_a == 8)
                restore_menu_display_state_pal();
            goto E1;
    case 4:
            menu_end();
            goto E1;
    case 1:
            mpeg_resume_after_movie();
            goto shared;
    case 2:
            cutscene_end_pal();
        shared:
            g_fov_tangent = 0.62f;
            cam_set_value_target(0, 3, 1.1243411f, 0.005f, 0.2f, 0.0f);
            UpdateViewContext();
            goto E1;
    case 6:
            if (g_requested_mode_arg_a != 4)
                scene_end_playback_pal();
            goto E1;
    case 5:
            shop_reset_menu_camera_pal();
            goto E1;
    case 7:
            moby_show_all();
            goto E1;
    case 8:
            game_noop();
            goto E1;
    case 9:
            credits_end_pal();
            goto E1;
    default:
            raise_kernel_trap();
    case 0:
        E1:
            request_set_setting_a_pal(10);
            hold = 0;
            sel = g_requested_game_mode;
            switch (sel) {
            case 3:
                    if (g_previous_game_mode != GAME_MODE_MESSAGE || menu_get_mode() == 8)
                        menu_init_pause_state_pal(g_requested_mode_arg_a);
            case 0:
                    hold = 0;
                    goto E2;
            case 4:
                    menu_set_mode(g_requested_mode_arg_a, g_requested_mode_arg_b);
                    goto E2;
            case 1:
                    mpeg_start_movie_from_toc(g_requested_mode_arg_b);
                    hold = 0;
                    goto E2;
            case 2:
                    if ((unsigned)(g_current_game_mode - 1) >= 2) {
                        float f;
                        ApproachValue(&g_mode_fade_scale, 1.4f, 0.120000005f);
                        f = g_mode_fade_scale;
                        g_screen_fade = f;
                        if (1.0f < f)
                            g_screen_fade = 1.0f;
                        if (1.4f <= f) {
                            hold = 0;
                            g_mode_fade_scale = 1.0f;
                            cutscene_start_pal(g_requested_mode_arg_a);
                        } else {
                            hold = 1;
                        }
                    } else {
                        cutscene_start_pal(g_requested_mode_arg_a);
                    }
                    goto E2;
            case 6:
                    if (g_requested_mode_arg_a == 5) {
                        data_set_small_value_and_refresh(g_requested_mode_arg_b, 1);
                    } else if (g_requested_mode_arg_a == 6) {
                        scene_init_playback_state();
                    } else {
                        if (g_previous_game_mode == GAME_MODE_MENU)
                            scene_init_list(g_requested_mode_arg_b);
                        else
                            scene_reset_state_on_start_pal();
                        g_mode_change_flag = 1;
                    }
                    goto E2;
            case 5:
                    OpenVendorMenu_pal(g_requested_mode_arg_a);
                    goto E2;
            case 7:
                    {
                        int fallback = g_moby_hide_mode_a;
                        moby_hide_all(g_requested_mode_arg_a ? g_requested_mode_arg_a : fallback, g_requested_mode_arg_b);
                    }
                    goto E2;
            case 8:
                    BeginPreviewTransition_pal();
                    goto E2;
            case 9:
                    credits_begin_pal();
                    goto E2;
            default:
                    raise_kernel_trap();
                E2:
                    if (hold == 0) {
                        int state;
                        if (g_requested_mode_done_flag != 0)
                            *g_requested_mode_done_flag = 1;
                        state = g_requested_game_mode;
                        g_requested_game_mode = GAME_MODE_NONE;
                        g_current_game_mode = state;
                        g_requested_mode_done_flag = 0;
                    }
            }
}
}

typedef struct {
    char pad0[0x14];
    float f14, f18, f1C, f20, f24, f28, f2C, f30, f34;       
    unsigned flags38;                    
    char pad1[0x50 - 0x3C];
    float v50[4];                        
    float f60, f64;                      
    char pad3[0x80 - 0x68];
    int w80;                             
    char pad4[0x90 - 0x84];
    volatile float f90;  
    unsigned flags94;                    
    char pad5[0x9C - 0x98];
    int flags9C;                         
    float vel[4];                        
    float speed;                         
    float fB4;                           
    char pad7[0xC0 - 0xB8];
    short hC0, hC2;                      
    char pad8[0xCC - 0xC4];
    float fCC;                           
} Ctl;
extern float g_controller_velocity_limit __attribute__((sda));
extern float math_approach_target_with_direction_mode(void *, float, void *, int, float, float, float);

/* Turns the moby toward a heading, accelerates its velocity toward the target and applies gravity or ground clamping (PAL). */
void moby_update_controller_velocity_pal(Moby *self, Ctl *ctl, void *target, float target_heading)
{
    float local[4] __attribute__((aligned(16)));
    float local2[4] __attribute__((aligned(16)));
    float angle_diff, scale, dist, dot, len, len2, diff, ground_z;

    if (!(ctl->flags38 & 0x10))
        math_approach_target_with_direction_mode(&self->rot[2], target_heading, &ctl->fB4, 0, ctl->f14, ctl->f18, ctl->f1C);
    angle_diff = FastDiffRots(self->rot[2], target_heading);
    if (!(ctl->flags38 & 0x10) && ctl->f30 < angle_diff) {
        vec_clear_128(local);
        if (angle_diff - ctl->f30 > ctl->fB4 * 25.0f)
            ctl->flags9C |= 2;
    } else {
        ctl->flags9C &= ~2;
        dist = vec_distance_xy(self->position, target);
        ctl->fCC = dist;
        if (dist <= ctl->f34) {
            vec_clear_128(local);
        } else {
            scale = square_root(2.0f * (dist - ctl->f34) * ctl->f24);
            if (ctl->f28 < scale)
                scale = ctl->f28;
            angle_diff = target_heading;
            if (ctl->w80 != 0) {
                target_heading = FastAddRotations(fast_arc_tan(ctl->f60 - self->position[0], ctl->f64 - self->position[1]), 3.14159f);
                angle_diff = fast_subtract_rotations(angle_diff, target_heading);
                if (g_controller_velocity_limit < angle_diff)
                    angle_diff = g_controller_velocity_limit;
                else if (angle_diff < -g_controller_velocity_limit)
                    angle_diff = -g_controller_velocity_limit;
                angle_diff = FastAddRotations(angle_diff, target_heading);
            }
            local[0] = FastCos(angle_diff) * scale;
            local[1] = FastSin(angle_diff) * scale;
            local[2] = 0;
        }
    }
    FastVecSub(local2, local, ctl->vel);
    local2[2] = 0;
    dot = FastVecDot(local, ctl->vel);
    if (0.0f < dot)
        vec_clamp_length(local2, ctl->f20);
    else
        vec_clamp_length(local2, ctl->f24);
    FastVecAdd(ctl->vel, ctl->vel, local2);
    len = vec_length_xy(ctl->vel);
    ctl->speed = len;
    if (ctl->flags38 & 4)
        return;
    ground_z = ctl->f90;
    if (ground_z < self->position[2]) {
        if (ctl->hC2 < 2) {
            if (self->position[2] - ground_z < 0.15f) {
                len2 = vec_length_xy(ctl->v50);
                if (DEG(5) < fast_arc_tan(ctl->v50[2], len2)) {
                    if (-FastVecDot(ctl->vel, ctl->v50) < ctl->vel[2])
                        ctl->vel[2] = -FastVecDot(ctl->vel, ctl->v50);
                }
            }
        }
        ctl->vel[2] = ctl->vel[2] - ctl->f2C;
        if (ctl->hC0 == 0)
            ctl->flags94 |= 0x20;
    } else {
        diff = ground_z - self->position[2];
        if (diff < ctl->vel[2])
            ctl->vel[2] = diff;
        else if (ctl->vel[2] < 0.0f)
            ctl->vel[2] = 0.0f;
        math_approach_target_with_braking(&ctl->vel[2], ctl->f90 - self->position[2], 0.016f, 0.016f, 1.0f);
    }
}
