#include "common.h"
#include "globals/gate_first.h"
#include "structs/space_mission.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "moby_classes.h"
#include "structs/moby.h"

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l15;
extern Cuboid *g_spheres_l15[] __attribute__((sda));
extern s32 g_level_frame_count_l15[] __attribute__((sda));

extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage_us2(void *, int);
extern void ResetGroupToPathStart(void *);
extern void gorn_ship_start_falling(void *);


extern GateFirst *g_gate_first_l15 __attribute__((sda));
extern GateFirst *g_gate_second_l15 __attribute__((sda));

/* Gorn challenge stage 2 setup and check (USA v2.00): on the first pass starts the scene and
   releases the path markers, then finishes the stage once the ships are gone and the count is 6. */
void scene_trigger_update_us2(void *moby) {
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
        n = level_get_saved_value();
        for (i = 0; i < n; i++) {
            if (list[i]->oclass == MOBY_CLASS_SPACE_ENEMY) {
                space_spawn_enemy_group(list[i], 1);
                moby_scatter_group_on_radius(list[i], g_spheres_l15[0][g_space_mission_state_l15.arena_sphere].position, 64.0f);
                moby_set_group_random_push(list[i], g_spheres_l15[0][g_space_mission_state_l15.arena_sphere].position, 64.0f);
            }
        }
        obj = space_spawn_enemy(MOBY_CLASS_GORN_SHIP, 1);
        if (obj != 0) {
            ResetGroupToPathStart(obj);
            gorn_ship_start_falling(obj);
        }
        if (g_gate_first_l15 != 0 && g_gate_first_l15->flags != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0 && g_gate_second_l15->flags != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (CountActiveLinkedListObjects(space_find_enemy_kind(MOBY_CLASS_GORN_SHIP)) == 0 && g_level_frame_count_l15[0] >= 6) {
        gorn_finish_challenge_stage_us2(moby, 2);
    }
}
