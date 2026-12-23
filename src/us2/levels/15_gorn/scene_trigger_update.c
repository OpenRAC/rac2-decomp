#include "names.h"
/* func_US2_L15_004329F0, the USA v2.00 copy of func_L15_00430C80: the same C, where the
 * first-time setup also releases the two path markers still held from an earlier state. */
#include "include_asm.h"
#include "common.h"

typedef struct {
    u8 pad00[0xAA];
    s16 uid;
} MobyView;

extern s32 g_cutscene_l15_started_flag __attribute__((sda));
extern s32 g_gorn_challenge_vars[];
extern u8 *g_scene_object_base[] __attribute__((sda));
extern s32 g_gorn_challenge_count[] __attribute__((sda));

extern void music_Unpause(void);
extern s32 level_get_saved_value(void);
extern MobyView **level_get_object_list(void);
extern void *level_find_object_by_class_id(int arg);
extern void hero_set_state_value_a(int);
extern void entry_init_all_registered(void);
extern void entry_spawn_list_objects_with_flag(void *object, int handler);
extern void *SpawnFreeLevelObjectById(int, int);
extern void moby_scatter_group_on_radius(void *, void *, f32);
extern void moby_set_group_random_push(void *, void *, f32);
extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage_us2(void *, int);
extern void ResetGroupToPathStart(void *);
extern void gorn_ship_start_falling(void *);
extern void moby_mark_spawned(void *);

typedef struct {
    u8 pad00[0x34];
    u16 flags;
} Marker;

extern Marker *g_gorn_path_first_node __attribute__((sda));
extern Marker *g_gorn_path_next_node __attribute__((sda));

/* Gorn challenge stage 2 setup and check (USA v2.00): on the first pass starts the scene and
   releases the path markers, then finishes the stage once the ships are gone and the count is 6. */
void scene_trigger_update_us2(void *moby) {
    MobyView **objects;
    void *ship;
    s32 count;
    s32 i;

    if (g_cutscene_l15_started_flag == 0) {
        g_cutscene_l15_started_flag = 1;
        g_gorn_challenge_vars[0x2C / 4] = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (objects[i]->uid == 0x957) {
                entry_spawn_list_objects_with_flag(objects[i], 1);
                moby_scatter_group_on_radius(objects[i], g_scene_object_base[0] + g_gorn_challenge_vars[0] * 128 + 0x30, 64.0f);
                moby_set_group_random_push(objects[i], g_scene_object_base[0] + g_gorn_challenge_vars[0] * 128 + 0x30, 64.0f);
            }
        }
        ship = SpawnFreeLevelObjectById(0x1211, 1);
        if (ship != 0) {
            ResetGroupToPathStart(ship);
            gorn_ship_start_falling(ship);
        }
        if (g_gorn_path_first_node != 0 && g_gorn_path_first_node->flags != 0) {
            moby_mark_spawned(g_gorn_path_first_node);
            g_gorn_path_first_node = 0;
        }
        if (g_gorn_path_next_node != 0 && g_gorn_path_next_node->flags != 0) {
            moby_mark_spawned(g_gorn_path_next_node);
            g_gorn_path_next_node = 0;
        }
    }
    if (CountActiveLinkedListObjects(level_find_object_by_class_id(0x1211)) == 0 && g_gorn_challenge_count[0] >= 6) {
        gorn_finish_challenge_stage_us2(moby, 2);
    }
}
