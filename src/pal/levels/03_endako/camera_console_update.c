#include "enums/text_id_pal.h"
#include "names.h"
/* camera_console_update_pal, the PAL copy of camera_console_update: the same C, where 0x27BE becomes
   0x1310; 0x27A8 becomes 0x12FA; hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; ui_clear_late_hook
   becomes ui_clear_late_hook_pal; entity_prepare_shot becomes entity_prepare_shot_pal; ui_set_late_hook
   becomes ui_set_late_hook_pal. */
#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/hero.h"
#include "structs/pad.h"
#include "pvars/endako_camera_console.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void camera_select_remote_view(char *, void *, void *);
extern void console_start_remote_view(char *);
extern void console_end_remote_view(char *);
extern void ui_clear_late_hook_pal(int);
extern int entity_prepare_shot_pal(void *);
extern int ui_set_late_hook_pal(void *, void *, int);
extern int menu_draw_two_line_panel(void);
extern Moby *g_moby_pool_start_l03 MACRO_ADDR;
extern Moby *g_moby_record_base_gp SDATA(D_L03_001B2A1C);
extern CameraSystem g_camera_l03;
extern char g_str_camera_console_entry[];
/* Updates a camera console: when the hero stands in front and presses the button, switches to the remote camera view, and back again. (PAL) */
void camera_console_update_pal(Moby *obj)
{
    char mat[0x40] __attribute__((aligned(16)));
    float local_pos[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float camera_pos[4] __attribute__((aligned(16)));
    float camera_rot[4] __attribute__((aligned(16)));
    EndakoCameraConsoleVars *vars = obj->pvars;
    switch (obj->state) {
    case 0:
        if (vars->linked_moby == -1) {
            DeleteMoby(obj);
            break;
        }
        vars->current = -1;
        obj->collision = 0;
        obj->flags |= MOBY_HIDDEN;
        obj->in_view = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
    case 2:
        if (vec_distance_xy(obj->position, g_hero.motion.pos) < 6.0f && g_hero.grounded_frames) {
            matrix_from_basis_rows(mat, obj->rot_rows);
            FastVecSub(local_pos, g_hero.motion.pos, obj->position);
            matrix_mul_vec3(local_pos, local_pos, mat);
            if (obj->state == 1 && moby_is_switched_on(obj))
                moby_set_state(obj, 2, -1);
            if (local_pos[0] < 4.0f && local_pos[0] > 0.0f && local_pos[1] < 2.5f && local_pos[1] > -2.5f) {
                if (obj->state == 1) {
                    TryClaimNotice(8, TEXT_CRANE_CONTROLS_OFFLINE, 1);
                    break;
                }
                TryClaimNotice(8, TEXT_ACTIVATE_THE_CRANE, 1);
                if (hero_is_allowed_for_mode(8) && (g_pad_state.pressed & PAD_TRIANGLE)) {
                    moby_set_state(obj, 3, -1);
                    *(VecQuad *)pos = 0;
                    pos[0] = 2.0f;
                    matrix_mul_vec3(pos, pos, obj->rot_rows);
                    FastVecAdd(pos, pos, obj->position);
                    vec_clear_128(rotation);
                    rotation[2] = FastAddRotations(obj->rot[2], 3.14159f);
                    hero_reset_position_and_direction_pal(pos, rotation, 0x31, 1);
                    g_hero.ship_moby = &g_moby_pool_start_l03[vars->linked_moby];
                    camera_select_remote_view(obj, camera_pos, camera_rot);
                    SetCamera5Pose(camera_pos, camera_rot, 1, 0, 0);
                    console_start_remote_view(&g_moby_pool_start_l03[vars->linked_moby]);
                }
            }
        }
        break;
    case 3:
        g_hero.invulnerable_frames = 5;
        if (g_pad_state.pressed & PAD_TRIANGLE) {
            cam_set_mode_state(0);
            hero_reset_position_and_direction_pal(g_hero.motion.pos, g_hero.motion.rot, 0, 1);
            g_hero.ship_moby = 0;
            console_end_remote_view(&g_moby_pool_start_l03[vars->linked_moby]);
            g_camera_l03.fov_goal = 64.42f;
            g_camera_l03.fov_changes = 1;
            g_camera_l03.fov_mode = 0;
            moby_set_state(obj, 2, -1);
            ui_clear_late_hook_pal(0);
        } else {
            camera_select_remote_view(obj, mat, mat + 0x10);
            cam_set_pose_position(mat);
            cam_set_pose_rotation(mat + 0x10);
            if (vars->shot_moby != -1
                && entity_prepare_shot_pal(&g_moby_record_base_gp[vars->shot_moby])) {
                if (vars->moby_to_flag != -1)
                    moby_switch(&g_moby_record_base_gp[vars->moby_to_flag], 1);
            }
            ui_set_late_hook_pal(g_str_camera_console_entry, menu_draw_two_line_panel, 0);
        }
        break;
    }
}
