#include "common.h"
#include "structs/space_mission.h"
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
extern SpaceMissionState g_space_mission_state_l15;
extern Cuboid *g_spheres_l15[] __attribute__((sda));
extern s32 g_level_frame_count_l15[] __attribute__((sda));

extern void space_spawn_enemy_group_pal(void *object, int handler);
extern void *space_spawn_enemy_pal(int, int);
extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage_pal(void *, int);
extern void ResetGroupToPathStart_pal(void *);
extern void gorn_path_mover_wait_init_pal(void *);

/* Gorn scene trigger: sets the stage up once, spawns its objects, and finishes the stage when none are left. */
void scene_trigger_update_pal(void *self) {
    Moby **list;
    void *obj;
    s32 n;
    s32 i;

    if (g_mission_initialized_l15 == 0) {
        g_mission_initialized_l15 = 1;
        g_space_mission_state_l15.cease_fire = 0;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        list = space_get_enemy_kinds();
        n = cam_is_look_skipped();
        for (i = 0; i < n; i++) {
            if (list[i]->oclass == MOBY_CLASS_SPACE_ENEMY) {
                space_spawn_enemy_group_pal(list[i], 1);
                moby_scatter_group_on_radius(list[i], g_spheres_l15[0][g_space_mission_state_l15.arena_sphere].position, 64.0f);
                moby_set_group_random_push(list[i], g_spheres_l15[0][g_space_mission_state_l15.arena_sphere].position, 64.0f);
            }
        }
        obj = space_spawn_enemy_pal(MOBY_CLASS_GORN_SHIP, 1);
        if (obj != 0) {
            ResetGroupToPathStart_pal(obj);
            gorn_path_mover_wait_init_pal(obj);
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
    if (CountActiveLinkedListObjects(space_find_enemy_kind(MOBY_CLASS_GORN_SHIP)) == 0 && g_level_frame_count_l15[0] >= 6) {
        gorn_finish_challenge_stage_pal(self, 2);
    }
}
