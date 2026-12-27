#include "common.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "moby_classes.h"
#include "structs/moby.h"

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern char *g_gate_first_l15 __attribute__((sda));
extern char *g_gate_second_l15 __attribute__((sda));
extern s32 g_level_challenge_state_l15[];
extern Cuboid *g_spheres_l15[] __attribute__((sda));
extern s32 g_level_frame_count_l15[] __attribute__((sda));

extern void entry_spawn_list_objects_with_flag_pal(void *object, int handler);
extern void *SpawnFreeLevelObjectById_pal(int, int);
extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage_pal(void *, int);
extern void gorn_ships_reset_pal(void *);
extern void gorn_path_mover_wait_init_pal(void *);

/* Gorn scene trigger: sets the stage up once, spawns its objects, and finishes the stage when none are left. */
void scene_trigger_update_pal(void *self) {
    Moby **list;
    void *spawned;
    s32 object_count;
    s32 i;

    if (g_mission_initialized_l15 == 0) {
        g_mission_initialized_l15 = 1;
        g_level_challenge_state_l15[0x2C / 4] = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        list = level_get_object_list();
        object_count = level_get_saved_value();
        for (i = 0; i < object_count; i++) {
            if (list[i]->oclass == 0x957) {
                entry_spawn_list_objects_with_flag_pal(list[i], 1);
                moby_scatter_group_on_radius(list[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
                moby_set_group_random_push(list[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
            }
        }
        spawned = SpawnFreeLevelObjectById_pal(0x1211, 1);
        if (spawned != 0) {
            gorn_ships_reset_pal(spawned);
            gorn_path_mover_wait_init_pal(spawned);
        }
        if (g_gate_first_l15 != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (CountActiveLinkedListObjects(level_find_object_by_class_id(MOBY_CLASS_GORN_SHIP)) == 0 && g_level_frame_count_l15[0] >= 6) {
        gorn_finish_challenge_stage_pal(self, 2);
    }
}
