#include "common.h"
#include "structs/cuboid.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/hero.h"
#include "moby_classes.h"
#include "structs/moby.h"

extern s32 g_mission_initialized_l15 __attribute__((sda));
extern s32 g_level_challenge_state_l15[];
extern Cuboid *g_spheres_l15[] __attribute__((sda));
extern s32 g_level_frame_count_l15[] __attribute__((sda));

extern int CountActiveLinkedListObjects(int);
extern void gorn_finish_challenge_stage_us2(void *, int);
extern void ResetGroupToPathStart(void *);
extern void gorn_ship_start_falling(void *);

typedef struct {
    u8 pad00[0x34];
    u16 flags;
} Marker;

extern Marker *g_gate_first_l15 __attribute__((sda));
extern Marker *g_gate_second_l15 __attribute__((sda));

/* Gorn challenge stage 2 setup and check (USA v2.00): on the first pass starts the scene and
   releases the path markers, then finishes the stage once the ships are gone and the count is 6. */
void scene_trigger_update_us2(void *moby) {
    Moby **list;
    void *obj;
    s32 n;
    s32 i;

    if (g_mission_initialized_l15 == 0) {
        g_mission_initialized_l15 = 1;
        g_level_challenge_state_l15[0x2C / 4] = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        list = level_get_object_list();
        n = level_get_saved_value();
        for (i = 0; i < n; i++) {
            if (list[i]->oclass == 0x957) {
                entry_spawn_list_objects_with_flag(list[i], 1);
                moby_scatter_group_on_radius(list[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
                moby_set_group_random_push(list[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
            }
        }
        obj = SpawnFreeLevelObjectById(MOBY_CLASS_GORN_SHIP, 1);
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
    if (CountActiveLinkedListObjects(level_find_object_by_class_id(MOBY_CLASS_GORN_SHIP)) == 0 && g_level_frame_count_l15[0] >= 6) {
        gorn_finish_challenge_stage_us2(moby, 2);
    }
}
