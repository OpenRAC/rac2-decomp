/* camera_console_update_pal, the PAL copy of camera_console_update: the same C, where 0x27BE becomes
   0x1310; 0x27A8 becomes 0x12FA; hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; level_clear_table_entry
   becomes level_clear_table_entry_pal; entity_prepare_shot becomes entity_prepare_shot_pal; level_set_table_entry
   becomes level_set_table_entry_pal. */
#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/hero.h"

#include "pvars/endako_camera_console.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct {
    char pad0[0x80];
    float pos[4];      /* 0x80 */
    float rot[4];      /* 0x90 */
    char padA0[0x13C];
    short mode;        /* 0x1DC */
    char pad1DE[0x1652];
    int field1830;     /* 0x1830 */
} Hero6A28;

typedef struct {
    char pad[0x3D4];
    float f;           /* 0x3D4 */
    char pad2[0x10];
    char b0;           /* 0x3E8 */
    char b1;           /* 0x3E9 */
} AimState6A28;

extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void camera_select_remote_view(char *, void *, void *);
extern void console_start_remote_view(char *);
extern void console_end_remote_view(char *);
extern void level_clear_table_entry_pal(int);
extern int entity_prepare_shot_pal(void *);
extern int level_set_table_entry_pal(void *, void *, int);
extern int menu_draw_two_line_panel(void);

extern char *g_moby_record_base MACRO_ADDR;
extern char *D_L03_001B2A1C_GP SDATA(D_L03_001B2A1C);
extern int g_pad_held_flags NOT_SDA;
extern AimState6A28 g_hero_l03_state_alias;
extern char g_str_camera_console_entry[];

/* Updates a camera console: when the hero stands in front and presses the button, switches to the remote camera view, and back again. (PAL) */
void camera_console_update_pal(Moby *moby)
{
    char mat[0x40] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float cam1[4] __attribute__((aligned(16)));
    float cam2[4] __attribute__((aligned(16)));
    EndakoCameraConsoleVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        if (vars->linked_moby == -1) {
            DeleteMoby(moby);
            break;
        }
        vars->current = -1;
        moby->collision = 0;
        moby->flags |= MOBY_HIDDEN;
        moby->in_view = 0;
        moby_set_state(moby, 1, -1);
        break;

    case 1:
    case 2:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 6.0f && g_hero.grounded_frames) {
            matrix_from_basis_rows(mat, moby->rot_rows);
            FastVecSub(local, g_hero.motion.pos, moby->position);
            matrix_mul_vec3(local, local, mat);
            if (moby->state == 1 && flag_is_third_pending_set(moby))
                moby_set_state(moby, 2, -1);
            if (local[0] < 4.0f && local[0] > 0.0f && local[1] < 2.5f && local[1] > -2.5f) {
                if (moby->state == 1) {
                    TryClaimNotice(8, 0x1310, 1);
                    break;
                }
                TryClaimNotice(8, 0x12FA, 1);
                if (hero_is_allowed_for_mode(8) && (g_pad_held_flags & 0x10)) {
                    moby_set_state(moby, 3, -1);
                    *(VecQuad *)pos = 0;
                    pos[0] = 2.0f;
                    matrix_mul_vec3(pos, pos, moby->rot_rows);
                    FastVecAdd(pos, pos, moby->position);
                    vec_clear_128(rot);
                    rot[2] = FastAddRotations(moby->rot[2], 3.14159f);
                    hero_reset_position_and_direction_pal(pos, rot, 0x31, 1);
                    g_hero.ship_moby = g_moby_record_base + (vars->linked_moby << 8);
                    camera_select_remote_view(moby, cam1, cam2);
                    SetCamera5Pose(cam1, cam2, 1, 0, 0);
                    console_start_remote_view(g_moby_record_base + (vars->linked_moby << 8));
                }
            }
        }
        break;

    case 3:
        g_hero.invulnerable_frames = 5;
        if (g_pad_held_flags & 0x10) {
            cam_set_mode_state(0);
            hero_reset_position_and_direction_pal((g_hero.motion.pos), (g_hero.motion.rot), 0, 1);
            ((Hero6A28 *)&g_hero)->field1830 = 0;
            console_end_remote_view(g_moby_record_base + (vars->linked_moby << 8));
            g_hero_l03_state_alias.f = 64.42f;
            g_hero_l03_state_alias.b1 = 1;
            g_hero_l03_state_alias.b0 = 0;
            moby_set_state(moby, 2, -1);
            level_clear_table_entry_pal(0);
        } else {
            camera_select_remote_view(moby, mat, mat + 0x10);
            object_copy_vector_to_selected(mat);
            cam_set_state_rotation(mat + 0x10);
            if (vars->shot_moby != -1
                && entity_prepare_shot_pal(D_L03_001B2A1C_GP + (vars->shot_moby << 8))) {
                if (vars->moby_to_flag != -1)
                    moby_set_flag_bit(D_L03_001B2A1C_GP + (vars->moby_to_flag << 8), 1);
            }
            level_set_table_entry_pal(g_str_camera_console_entry, menu_draw_two_line_panel, 0);
        }
        break;
    }
}
