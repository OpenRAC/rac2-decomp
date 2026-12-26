#include "names.h"
#include "game/moby.h"
#include "structs/checkpoint.h"
/* RestoreSavedHeroState_pal, the PAL copy of RestoreSavedHeroState: the same C, where rename load_scene_chunk becomes load_scene_chunk_pal; rename SetHeroMode becomes SetHeroMode_pal. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "globals/tutorial_points.h"

extern unsigned short g_current_music_id[];
extern CheckpointState g_level_l00_checkpoint;
extern unsigned char g_level_l00_state[0xC70];
extern TutorialPoints g_tutorial_points;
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
    if (g_level_l00_checkpoint.valid == 0) {
        FastMemSet(g_level_l00_state, 0, 0xC70);
        return;
    }
    mem_copy_aligned(g_level_l00_state, &g_level_l00_checkpoint, 0xC70);
    qcopy((VecQuad *)g_hero.motion.pos, &g_level_l00_checkpoint.hero_position);
    qcopy((VecQuad *)g_hero.motion.rot, &g_level_l00_checkpoint.hero_rot);
    *(int *)&g_hero.moby->light = g_level_l00_checkpoint.hero_light[0];
    *(int *)((char *)g_hero.moby + 0x3C) = g_level_l00_checkpoint.hero_light[1];
    g_sound_state.reverb_depth = g_level_l00_checkpoint.reverb_depth;
    g_sound_state.reverb_type = g_level_l00_checkpoint.reverb[0];
    g_sound_state.reverb_delay = g_level_l00_checkpoint.reverb[1];
    g_sound_state.reverb_feedback = g_level_l00_checkpoint.reverb[2];
    g_sound_state.reverb_commands |= (REVERB_NEW_TYPE | REVERB_NEW_DELAY | REVERB_AUTO);
    g_current_music_id[0] = g_level_l00_checkpoint.music_track;
    if (((int *)&g_tutorial_points)[0] != g_level_l00_checkpoint.map_mode)
        load_scene_chunk_pal(g_level_l00_checkpoint.map_mode, g_level_l00_checkpoint.music_track);
    g_fog_color_r[0] = g_level_l00_checkpoint.fog_color[0];
    g_fog_color_g[0] = g_level_l00_checkpoint.fog_color[1];
    g_fog_color_b[0] = g_level_l00_checkpoint.fog_color[2];
    g_fog_near[0] = g_level_l00_checkpoint.fog[0];
    g_fog_far[0] = g_level_l00_checkpoint.fog[1];
    g_fog_near_intensity[0] = g_level_l00_checkpoint.fog[2];
    g_fog_far_intensity = g_level_l00_checkpoint.fog[3];
    if (g_level_l00_checkpoint.vehicle_mode != HERO_AS_RATCHET && g_level_l00_checkpoint.vehicle_mode != HERO_AS_HOLOGUISE) {
        kind = 0;
        switch (g_level_l00_checkpoint.vehicle_mode) {
        case HERO_AS_CLANK:
            kind = 0x57;
            break;
        case HERO_AS_GIANT_CLANK:
            kind = 0x1A3;
            break;
        default:
            raise_kernel_trap();
        }
        for (i = 0; (entity = g_moby_array_base[0] + (i << 8)) < g_moby_array_end_sentinel[0]; i++) {
            if (entity->oclass == kind) {
                SetHeroMode_pal(g_level_l00_checkpoint.vehicle_mode, g_level_l00_checkpoint.condition_anim, entity);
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
