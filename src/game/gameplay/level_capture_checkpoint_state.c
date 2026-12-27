#include "common.h"
#include "structs/level_chunks.h"
#include "structs/checkpoint.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "structs/music.h"

extern CheckpointState g_level_checkpoint;
extern MobyStates g_level_checkpoint_mobys;
extern MobyStates g_level_state_mobys;

/* Only the fields copied into the saved state are described here. */
typedef struct {
    char pad[0x38];
    int a, b;
} ObjectDF3F8;
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_saved_mission_flags[], g_moby_kill_counts[];
extern struct { char pad[0x64]; int word; unsigned char bytes[3]; } g_sound_state;
extern MusicStreamState g_music_state;
extern LevelChunks g_level_chunks;
extern unsigned char g_fog_color_red MACRO_ADDR, g_fog_color_green MACRO_ADDR, g_fog_color_blue MACRO_ADDR;
extern float g_fog_near MACRO_ADDR, g_fog_far MACRO_ADDR, g_fog_near_intensity MACRO_ADDR, g_fog_far_intensity MACRO_ADDR;

/* Takes a snapshot of the map progress, two positions and several game values so they can be restored later. */
void level_capture_checkpoint_state(void *vec_a, void *vec_b) {
    unsigned char *dst;
    unsigned char *src;
    int i;
    int level;
    int offset;
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT)
        return;
    mem_copy_aligned(&g_level_checkpoint_mobys, &g_level_state_mobys, 0x404);
    level = g_current_map_index;
    offset = level * 16 - 2;
    dst = g_level_checkpoint_mobys.gone;
    src = g_level_state_mobys.gone;
    for (i = 0; i < 0x7FF; i++, src++) {
        unsigned int value = *src;
        if ((unsigned char)value &&
            ((unsigned char)value == 1 ||
             (g_saved_mission_flags[(unsigned char)value + offset] & 0x80))) {
            unsigned char *p;
            *(unsigned char *)(i + (unsigned int)dst) = value;

            if (i & 1) {
                p = g_moby_kill_counts + ((i >> 1) + level * 1024);
                if (((*p >> 4) & 7) != 7)
                    *p += 16;
            } else {
                p = g_moby_kill_counts + ((i >> 1) + level * 1024);
                if ((*p & 7) != 7)
                    *p += 1;
            }
        }
    }
    g_level_checkpoint.valid = 1;
    qcopy_nc(g_level_checkpoint.hero_position, vec_a);
    qcopy_nc(g_level_checkpoint.hero_rot, vec_b);
    {
        ObjectDF3F8 *obj = g_hero.moby;
        g_level_checkpoint.hero_light[0] = obj->a;
        g_level_checkpoint.hero_light[1] = obj->b;
        g_level_checkpoint.vehicle_mode = g_hero.vehicle_mode;
        g_level_checkpoint.hero_moby = obj;
        g_level_checkpoint.condition_anim = g_hero.condition_anim;
        g_level_checkpoint.reverb_depth = g_sound_state.word;
        g_level_checkpoint.reverb[0] = g_sound_state.bytes[0];
        g_level_checkpoint.reverb[1] = g_sound_state.bytes[1];
        g_level_checkpoint.reverb[2] = g_sound_state.bytes[2];
        g_level_checkpoint.music_track = g_music_state.primary.track;
        g_level_checkpoint.map_mode = g_level_chunks.current;
        g_level_checkpoint.fog_color[0] = g_fog_color_red;
        g_level_checkpoint.fog_color[1] = g_fog_color_green;
        g_level_checkpoint.fog_color[2] = g_fog_color_blue;
        g_level_checkpoint.fog[0] = g_fog_near;
        g_level_checkpoint.fog[1] = g_fog_far;
        g_level_checkpoint.fog[2] = g_fog_near_intensity;
        g_level_checkpoint.fog[3] = g_fog_far_intensity;
    }
}
