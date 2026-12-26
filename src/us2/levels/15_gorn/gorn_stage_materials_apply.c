#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
/* gorn_stage_materials_apply_us2, the v2.00 copy of ApplyGornStageMaterials: the same C, and on the first pass it also deletes g_gorn_path_first_node and g_gorn_path_next_node when their field 0x34 is set. */

extern void gorn_finish_challenge_stage(u8 *a0, s32 a1);


extern s32 g_cutscene_l15_started_flag __attribute__((sda));
extern u8 *g_gorn_path_first_node __attribute__((sda));
extern u8 *g_gorn_path_next_node __attribute__((sda));
typedef struct StageState {
    s32 initial;
    s32 pad04[3];
    s32 active;
    s32 pad14[6];
    s32 timer;
} StageState;
extern StageState g_gorn_challenge_vars;
extern s32 g_gorn_challenge_count;
extern u8 *g_scene_object_base;

/* Applies both material passes to matching objects once, then advances the stage. */
void gorn_stage_materials_apply_us2(u8 *moby) {
    s32 remaining;
    s32 count;
    u8 **objects;

    if (g_cutscene_l15_started_flag == 0) {
        g_gorn_challenge_vars.timer = 0;
        g_cutscene_l15_started_flag = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        if (count > 0) {
            remaining = count;
            do {
                if (*(s16 *)(*objects + 0xAA) == 0xF93) {
                    entry_spawn_list_objects_with_flag(*objects, 1);
                    moby_scatter_group_on_radius(*objects, (u8 *)g_scene_object_base + (g_gorn_challenge_vars.initial << 7) + 0x30, 64.0f);
                    moby_set_group_random_push(*objects, (u8 *)g_scene_object_base + (g_gorn_challenge_vars.initial << 7) + 0x30, 64.0f);
                }
                remaining--;
                objects++;
            } while (remaining);
        }
        if (g_gorn_path_first_node != 0 && *(unsigned short *)(g_gorn_path_first_node + 0x34) != 0) {
            DeleteMoby(g_gorn_path_first_node);
            g_gorn_path_first_node = 0;
        }
        if (g_gorn_path_next_node != 0 && *(unsigned short *)(g_gorn_path_next_node + 0x34) != 0) {
            DeleteMoby(g_gorn_path_next_node);
            g_gorn_path_next_node = 0;
        }
    }
    if (g_gorn_challenge_vars.active == 0 && g_gorn_challenge_count >= 6)
        gorn_finish_challenge_stage(moby, 1);
}
