#include "common.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"

extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));

/* Sets up the level's objects each load: shows some, runs setup on others, and prepares two special ones (PAL: 50 Hz timings, and the TV screens are also skipped in map 0x33). */
void boldan_init_level_objects_pal(void) {
    int i;

    anim_start_startup_animations();
    i = 0;
    if (i < g_scene_playback_state.count) {
        MobList *list;

        do {
            Moby *mob;

            list = &g_scene_playback_state;
            mob = list->mobs[i];

            if (mob != 0 && mob->oclass == 0xE29 /* moby class 3625 */)
                mob->flags |= 0x800;
            if (mob->oclass == 0xD54 /* moby class 3412 */)
                UpdateEquipmentPieces(mob);
            if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33 && (unsigned int)mob->pvars != 0)
                math_store_angle_update_result(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
            i++;
        } while (i < list->count);
    }
    if (g_current_map_index == LEVEL_BOLDAN) {
        switch (g_scene_playback_state.mode) {
        case 0:
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A0))->parts_left = 7;
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A4))->parts_left = 7;
            break;
        case 1:
            (*(Moby **)((char *)&g_scene_playback_state + 0x19C))->parts_left = 7;
            (*(Moby **)((char *)&g_scene_playback_state + 0x1A0))->parts_left = 7;
            break;
        }
    }
}
