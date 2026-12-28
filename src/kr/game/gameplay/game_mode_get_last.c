#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/movie.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/system.h"

extern void RestoreMenuDisplayState_kr(void);
extern void cutscene_end_kr(void);
extern void scene_end_playback_kr(void);
extern void shop_reset_menu_camera_kr(void);
extern void menu_init_pause_state_kr(int mode);
extern void cutscene_start_kr(int cutscene_id);
extern void scene_init_playback_state_kr(void);
extern void scene_init_list_kr(int level);
extern void scene_reset_state_on_start_kr(void);
extern void OpenVendorMenu_kr(struct Moby *moby);

extern int g_current_game_mode;
extern int g_previous_game_mode;
extern int g_requested_game_mode;
extern int g_game_mode_delay __attribute__((sda));
extern int g_requested_mode_arg_a __attribute__((sda));
extern int g_requested_mode_arg_b __attribute__((sda));
extern char *g_requested_mode_done_flag __attribute__((sda));
extern float g_mode_fade_scale;
extern float g_black_fade;
extern int g_mode_change_flag;
extern float g_fov_tangent __attribute__((nosda));
extern int g_scene_switch_moby;

/* Applies a requested change of mode: g_requested_game_mode holds the requested mode (-2 when none) and
   g_current_game_mode the current one. The first switch runs the handler of the mode being left and the
   second the handler of the mode being entered; unless that one holds the change (hold), the
   request becomes the current mode and is cleared. */
/* Switches the game to a newly requested mode: shuts down the old mode, starts the new one and clears the request. */
void game_mode_apply_request_kr(void)
{
    int oldMode = g_current_game_mode;
    int newMode;
    int hold;
    g_previous_game_mode = oldMode;
    if (g_requested_game_mode == GAME_MODE_NONE)
        return;
    if (g_game_mode_delay > 0) {
        g_game_mode_delay--;
        return;
    }
    if (g_hero.health.hp == 0)
        return;
    switch (oldMode) {
    case 3:
            if (g_requested_game_mode != GAME_MODE_MESSAGE || g_requested_mode_arg_a == 8)
                RestoreMenuDisplayState_kr();
            break;
    case 4:
            menu_end();
            break;
    case 1:
            mpeg_resume_after_movie();
            goto shared;
    case 2:
            cutscene_end_kr();
        shared:
            g_fov_tangent = 0.62f;
            cam_set_fov(0, CAM_FOV_SPRING, CAM_DEFAULT_FOV, 0.005f, 0.2f, 0.0f);
            UpdateViewContext();
            break;
    case 6:
            if (g_requested_mode_arg_a != 4)
                scene_end_playback_kr();
            break;
    case 5:
            shop_reset_menu_camera_kr();
            break;
    case 7:
            moby_show_all();
            break;
    case 8:
            game_noop();
            break;
    case 9:
            credits_end();
            break;
    case 0:
        break;
    default:
        raise_kernel_trap();
        break;
    }
    request_set_setting_a(10);
    hold = 0;
    newMode = g_requested_game_mode;
    switch (newMode) {
    case 3:
            if (g_previous_game_mode != GAME_MODE_MESSAGE || menu_get_mode() == 8)
                menu_init_pause_state_kr(g_requested_mode_arg_a);
    case 0:
            hold = 0;
            break;
    case 4:
            menu_set_mode(g_requested_mode_arg_a, g_requested_mode_arg_b);
            break;
    case 1:
            mpeg_start_movie_from_toc(g_requested_mode_arg_b);
            hold = 0;
            break;
    case 2:
            if ((unsigned)(g_current_game_mode - 1) >= 2) {
                float f;
                ApproachValue(&g_mode_fade_scale, 1.2f, PER_SEC(6));
                f = g_mode_fade_scale;
                g_black_fade = f;
                if (1.0f < f)
                    g_black_fade = 1.0f;
                if (1.2f <= f) {
                    hold = 0;
                    g_mode_fade_scale = 1.0f;
                    cutscene_start_kr(g_requested_mode_arg_a);
                } else {
                    hold = 1;
                }
            } else {
                cutscene_start_kr(g_requested_mode_arg_a);
            }
            break;
    case 6:
            if (g_requested_mode_arg_a == 5) {
                level_leave_for(g_requested_mode_arg_b, 1);
            } else if (g_requested_mode_arg_a == 6) {
                scene_init_playback_state_kr();
            } else {
                if (g_previous_game_mode == GAME_MODE_MENU)
                    scene_init_list_kr(g_requested_mode_arg_b);
                else
                    scene_reset_state_on_start_kr();
                g_mode_change_flag = 1;
            }
            break;
    case 5:
            OpenVendorMenu_kr(g_requested_mode_arg_a);
            break;
    case 7:
            {
                int fallback = g_scene_switch_moby;
                moby_hide_all(g_requested_mode_arg_a ? g_requested_mode_arg_a : fallback, g_requested_mode_arg_b);
            }
            break;
    case 8:
            BeginPreviewTransition();
            break;
    case 9:
            credits_begin();
            break;
    default:
            raise_kernel_trap();
            break;
    }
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
