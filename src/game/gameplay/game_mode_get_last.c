#include "common.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/math.h"

extern int g_game_mode_stack_depth __attribute__((sda));
extern int g_game_mode_stack[];

/* Returns the most recent entry of the mode stack, or -2 when it is empty. */
int game_mode_get_last(void) {
    int depth = g_game_mode_stack_depth;
    if (depth != 0)
        return g_game_mode_stack[depth - 1];
    return -2;
}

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
extern void RestoreMenuDisplayState(void);
extern void menu_end(void);
extern void mpeg_resume_after_movie(void);
extern void cutscene_end(void);
extern void scene_end_playback(void);
extern void shop_reset_menu_camera(void);
extern void moby_show_all(void);
extern void game_noop(void);
extern void credits_end(void);
extern void request_set_setting_a(int);
extern void menu_init_pause_state(int);
extern void menu_set_mode(int, int);
extern void mpeg_start_movie_from_toc(int);
extern void cutscene_start(int);
extern void scene_init_playback_state(void);
extern void scene_init_list(int);
extern void scene_reset_state_on_start(void);
extern void OpenVendorMenu(int);
extern void moby_hide_all(int, int);
extern void BeginPreviewTransition(void);
extern void credits_begin(void);

/* Applies a requested change of mode: g_requested_game_mode holds the requested mode (-2 when none) and
   g_current_game_mode the current one. The first switch runs the handler of the mode being left and the
   second the handler of the mode being entered; unless that one holds the change (hold), the
   request becomes the current mode and is cleared. */
/* Switches the game to a newly requested mode: shuts down the old mode, starts the new one and clears the request. */
void game_mode_apply_request(void)
{
    int oldMode = g_current_game_mode;
    int newMode;
    int hold;
    g_previous_game_mode = oldMode;
    if (g_requested_game_mode == GAME_MODE_NONE)
        return;
    if (g_requested_setting_b > 0) {
        g_requested_setting_b--;
        return;
    }
    if (g_request_enabled_flag == 0)
        return;
    switch (oldMode) {
    case 3:
            if (g_requested_game_mode != GAME_MODE_MESSAGE || g_requested_mode_arg_a == 8)
                RestoreMenuDisplayState();
            goto E1;
    case 4:
            menu_end();
            goto E1;
    case 1:
            mpeg_resume_after_movie();
            goto shared;
    case 2:
            cutscene_end();
        shared:
            g_fov_tangent = 0.62f;
            cam_set_value_target(0, 3, 1.1243411f, 0.005f, 0.2f, 0.0f);
            UpdateViewContext();
            goto E1;
    case 6:
            if (g_requested_mode_arg_a != 4)
                scene_end_playback();
            goto E1;
    case 5:
            shop_reset_menu_camera();
            goto E1;
    case 7:
            moby_show_all();
            goto E1;
    case 8:
            game_noop();
            goto E1;
    case 9:
            credits_end();
            goto E1;
    default:
            raise_kernel_trap();
    case 0:
        E1:
            request_set_setting_a(10);
            hold = 0;
            newMode = g_requested_game_mode;
            switch (newMode) {
            case 3:
                    if (g_previous_game_mode != GAME_MODE_MESSAGE || menu_get_mode() == 8)
                        menu_init_pause_state(g_requested_mode_arg_a);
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
                        ApproachValue(&g_mode_fade_scale, 1.2f, PER_SEC(6));
                        f = g_mode_fade_scale;
                        g_screen_fade = f;
                        if (1.0f < f)
                            g_screen_fade = 1.0f;
                        if (1.2f <= f) {
                            hold = 0;
                            g_mode_fade_scale = 1.0f;
                            cutscene_start(g_requested_mode_arg_a);
                        } else {
                            hold = 1;
                        }
                    } else {
                        cutscene_start(g_requested_mode_arg_a);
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
                            scene_reset_state_on_start();
                        g_mode_change_flag = 1;
                    }
                    goto E2;
            case 5:
                    OpenVendorMenu(g_requested_mode_arg_a);
                    goto E2;
            case 7:
                    {
                        int fallback = g_moby_hide_mode_a;
                        moby_hide_all(g_requested_mode_arg_a ? g_requested_mode_arg_a : fallback, g_requested_mode_arg_b);
                    }
                    goto E2;
            case 8:
                    BeginPreviewTransition();
                    goto E2;
            case 9:
                    credits_begin();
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
