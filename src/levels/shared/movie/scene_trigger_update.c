#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"

typedef struct {
    u8 pad00[0xAA];
    s16 uid;
} MobyView;

extern s32 g_cutscene_l15_started_flag __attribute__((sda));
extern s32 g_gorn_challenge_vars[];
extern u8 *g_scene_object_base[] __attribute__((sda));
extern s32 g_gorn_challenge_count[] __attribute__((sda));

extern void *SpawnFreeLevelObjectById(int, int);
extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage(void *, int);
extern void ResetGroupToPathStart(void *);
extern void gorn_ship_start_falling(void *);

/* On first call sets up the level's special objects, then starts the next scene once its condition is met. */
void scene_trigger_update(void *self) {
    MobyView **list;
    void *obj;
    s32 n;
    s32 i;

    if (g_cutscene_l15_started_flag == 0) {
        g_cutscene_l15_started_flag = 1;
        g_gorn_challenge_vars[0x2C / 4] = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        list = level_get_object_list();
        n = level_get_saved_value();
        for (i = 0; i < n; i++) {
            if (list[i]->uid == 0x957 /* moby class 2391 */) {
                entry_spawn_list_objects_with_flag(list[i], 1);
                moby_scatter_group_on_radius(list[i], g_scene_object_base[0] + g_gorn_challenge_vars[0] * 128 + 0x30, 64.0f);
                moby_set_group_random_push(list[i], g_scene_object_base[0] + g_gorn_challenge_vars[0] * 128 + 0x30, 64.0f);
            }
        }
        obj = SpawnFreeLevelObjectById(0x1211 /* moby class 4625 */, 1);
        if (obj != 0) {
            ResetGroupToPathStart(obj);
            gorn_ship_start_falling(obj);
        }
    }
    if (CountActiveLinkedListObjects(level_find_object_by_class_id(0x1211 /* moby class 4625 */)) == 0 && g_gorn_challenge_count[0] >= 6) {
        gorn_finish_challenge_stage(self, 2);
    }
}
