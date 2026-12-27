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
    Moby **objects;
    void *ship;
    s32 count;
    s32 i;

    if (g_mission_initialized_l15 == 0) {
        g_mission_initialized_l15 = 1;
        g_level_challenge_state_l15[0x2C / 4] = 0;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        objects = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (objects[i]->oclass == 0x957) {
                entry_spawn_list_objects_with_flag(objects[i], 1);
                moby_scatter_group_on_radius(objects[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
                moby_set_group_random_push(objects[i], g_spheres_l15[0][g_level_challenge_state_l15[0]].position, 64.0f);
            }
        }
        ship = SpawnFreeLevelObjectById(MOBY_CLASS_GORN_SHIP, 1);
        if (ship != 0) {
            ResetGroupToPathStart(ship);
            gorn_ship_start_falling(ship);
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
