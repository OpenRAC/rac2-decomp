#include "names.h"
#include "game/moby.h"
#include "globals/controller_level_state.h"
/* RestoreSavedHeroState_pal, the PAL copy of RestoreSavedHeroState: the same C, where rename load_scene_chunk becomes load_scene_chunk_pal; rename SetHeroMode becomes SetHeroMode_pal. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"

extern unsigned short g_current_music_id[];
extern ControllerLevelState g_controller_level_state;
extern unsigned char g_level_work_area[0xC70];
extern int g_tutorial_points[];
extern unsigned char g_fog_color_r[] __attribute__((sda));
extern unsigned char g_fog_color_g[] __attribute__((sda));
extern unsigned char g_fog_color_b[] __attribute__((sda));
extern float g_fog_near[] __attribute__((sda));
extern float g_fog_far[] __attribute__((sda));
extern float g_fog_near_intensity[] __attribute__((sda));
extern float g_fog_far_intensity;
extern unsigned char *g_moby_array_base[] __attribute__((sda));
extern unsigned char *g_moby_array_end_sentinel[] __attribute__((sda));
extern void load_scene_chunk_pal(int, int);
extern void SetHeroMode_pal(int, int, void *);
extern void level_apply_data_blocks(void);

void RestoreSavedHeroState_pal(void) {
    Moby *entity;
    int kind;
    int i;
    g_hero.last_area_mission = 15;
    if (g_controller_level_state.active == 0) {
        FastMemSet(g_level_work_area, 0, 0xC70);
        return;
    }
    mem_copy_aligned(g_level_work_area, &g_controller_level_state, 0xC70);
    qcopy((VecQuad *)g_hero.motion.pos, &g_controller_level_state.position);
    qcopy((VecQuad *)g_hero.motion.rot, &g_controller_level_state.rotation);
    *(int *)&g_hero.moby->light = g_controller_level_state.unk_030;
    *(int *)((char *)g_hero.moby + 0x3C) = g_controller_level_state.unk_034;
    g_sound_state.reverb_depth = g_controller_level_state.unk_038;
    g_sound_state.reverb_type = g_controller_level_state.field3_c;
    g_sound_state.reverb_delay = g_controller_level_state.field3_d;
    g_sound_state.reverb_feedback = g_controller_level_state.field3_e;
    g_sound_state.reverb_commands |= (REVERB_NEW_TYPE | REVERB_NEW_DELAY | REVERB_AUTO);
    g_current_music_id[0] = g_controller_level_state.unk_C64;
    if (g_tutorial_points[0] != g_controller_level_state.unk_C68)
        load_scene_chunk_pal(g_controller_level_state.unk_C68, *(int *)&g_controller_level_state.unk_C64);
    g_fog_color_r[0] = g_controller_level_state.field3_f;
    g_fog_color_g[0] = g_controller_level_state.unk_040;
    g_fog_color_b[0] = g_controller_level_state.unk_041;
    g_fog_near[0] = g_controller_level_state.unk_044;
    g_fog_far[0] = g_controller_level_state.unk_048;
    g_fog_near_intensity[0] = g_controller_level_state.field4_c;
    g_fog_far_intensity = g_controller_level_state.unk_050;
    if (g_controller_level_state.unk_054 != 0 && g_controller_level_state.unk_054 != 3) {
        kind = 0;
        switch (g_controller_level_state.unk_054) {
        case 1:
            kind = 0x57;
            break;
        case 2:
            kind = 0x1A3;
            break;
        default:
            raise_kernel_trap();
        }
        for (i = 0; (entity = g_moby_array_base[0] + (i << 8)) < g_moby_array_end_sentinel[0]; i++) {
            if (entity->oclass == kind) {
                SetHeroMode_pal(g_controller_level_state.unk_054, g_controller_level_state.field5_c, entity);
                break;
            }
        }
    }
done:
    refresh_moby_spatial_bounds(g_hero.moby);
    euler_rotation_basis(g_hero.moby->rot_rows, (VecQuad *)g_hero.motion.rot);
    cam_reset_default();
    level_apply_data_blocks();
}
