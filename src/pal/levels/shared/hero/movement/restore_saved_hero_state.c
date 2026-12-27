#include "names.h"
#include "game/moby.h"
#include "structs/checkpoint.h"
/* RestoreSavedHeroState_pal, the PAL copy of RestoreSavedHeroState: the same C, where rename level_load_chunk becomes level_load_chunk_pal; rename SetHeroMode becomes SetHeroMode_pal. */
#include "common.h"
#include "structs/music.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "structs/level_chunks.h"

extern CheckpointState g_level_checkpoint_l00;
extern unsigned char g_level_state_l00[0xC70];
extern LevelChunks g_level_chunks_l00;
extern unsigned char g_fog_color_red_l00[] __attribute__((sda));
extern unsigned char g_fog_color_green_l00[] __attribute__((sda));
extern unsigned char g_fog_color_blue_l00[] __attribute__((sda));
extern float g_fog_near_l00[] __attribute__((sda));
extern float g_fog_far_l00[] __attribute__((sda));
extern float g_fog_near_intensity_l00[] __attribute__((sda));
extern float g_fog_far_intensity_l00;
extern Moby *g_moby_pool_start_l00[] __attribute__((sda));
extern Moby *g_moby_pool_end_l00[] __attribute__((sda));
extern void level_load_chunk_pal(int, int);
extern void SetHeroMode_pal(int, int, void *);

void RestoreSavedHeroState_pal(void) {
    Moby *entity;
    int kind;
    int i;
    g_hero.last_area_mission = 15;
    if (g_level_checkpoint_l00.valid == 0) {
        FastMemSet(g_level_state_l00, 0, 0xC70);
        return;
    }
    mem_copy_aligned(g_level_state_l00, &g_level_checkpoint_l00, 0xC70);
    qcopy(g_hero.motion.pos, &g_level_checkpoint_l00.hero_position);
    qcopy(g_hero.motion.rot, &g_level_checkpoint_l00.hero_rot);
    *(int *)&g_hero.moby->light = g_level_checkpoint_l00.hero_light[0];
    *(int *)((char *)g_hero.moby + 0x3C) = g_level_checkpoint_l00.hero_light[1];
    g_sound_state.reverb_depth = g_level_checkpoint_l00.reverb_depth;
    g_sound_state.reverb_type = g_level_checkpoint_l00.reverb[0];
    g_sound_state.reverb_delay = g_level_checkpoint_l00.reverb[1];
    g_sound_state.reverb_feedback = g_level_checkpoint_l00.reverb[2];
    g_sound_state.reverb_commands |= (REVERB_NEW_TYPE | REVERB_NEW_DELAY | REVERB_AUTO);
    g_music_state.primary.track = g_level_checkpoint_l00.music_track;
    if (((int *)&g_level_chunks_l00)[0] != g_level_checkpoint_l00.map_mode)
        level_load_chunk_pal(g_level_checkpoint_l00.map_mode, g_level_checkpoint_l00.music_track);
    g_fog_color_red_l00[0] = g_level_checkpoint_l00.fog_color[0];
    g_fog_color_green_l00[0] = g_level_checkpoint_l00.fog_color[1];
    g_fog_color_blue_l00[0] = g_level_checkpoint_l00.fog_color[2];
    g_fog_near_l00[0] = g_level_checkpoint_l00.fog[0];
    g_fog_far_l00[0] = g_level_checkpoint_l00.fog[1];
    g_fog_near_intensity_l00[0] = g_level_checkpoint_l00.fog[2];
    g_fog_far_intensity_l00 = g_level_checkpoint_l00.fog[3];
    if (g_level_checkpoint_l00.vehicle_mode != HERO_AS_RATCHET && g_level_checkpoint_l00.vehicle_mode != HERO_AS_HOLOGUISE) {
        kind = 0;
        switch (g_level_checkpoint_l00.vehicle_mode) {
        case HERO_AS_CLANK:
            kind = 0x57; /* Clank */
            break;
        case HERO_AS_GIANT_CLANK:
            kind = 0x1A3;
            break;
        default:
            raise_kernel_trap();
        }
        for (i = 0; (entity = &g_moby_pool_start_l00[0][i]) < g_moby_pool_end_l00[0]; i++) {
            if (entity->oclass == kind) {
                SetHeroMode_pal(g_level_checkpoint_l00.vehicle_mode, g_level_checkpoint_l00.condition_anim, entity);
                break;
            }
        }
    }
done:
    refresh_moby_spatial_bounds(g_hero.moby);
    euler_rotation_basis(g_hero.moby->rot_rows, g_hero.motion.rot);
    cam_reset_default();
    level_apply_data_blocks();
}
