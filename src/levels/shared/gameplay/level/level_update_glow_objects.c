#include "common.h"
#include "globals/scene_playback_state.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"
#include "game/hero.h"
#include "globals/tutorial_probe_context.h"

extern int g_current_game_mode_l00 __attribute__((sda));

extern void SpawnHeroItemMobies(void);

extern void level_fade_glow_colors(void);

extern ScenePlaybackState g_scene_playback_state_l00;

/* Set bit 0x800 on list objects of either supported kind, dispatch the level
   updates, then clear bit 0 on the six resident object slots. */
/* Marks level glow objects as drawn, runs the level updates, then clears the visible flag on the resident objects. */
void level_update_glow_objects(char *object)
{
    int i;
    Moby *listObject;
    unsigned short flags;

    if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && g_current_game_mode_l00 != GAME_MODE_SPACE)
        return;

    if (g_hero.items[2].moby == 0)
        SpawnHeroItemMobies();

    for (i = 0; i < g_scene_playback_state_l00.count; i++) {
        listObject = (void *)g_scene_playback_state_l00.objects[i];
        if (listObject != 0 && (listObject->oclass == MOBY_CLASS_PILOTS_HELMET ||
                          listObject->oclass == 0xD54 /* moby class 3412 */)) {
            flags = listObject->flags;
            listObject->flags = flags | 0x800;
        }
    }

    part_spawn_effect_from_record(object);
    update_hero_item_mobys(object);
    level_fade_glow_colors();

    {
        Moby *listObject;

        listObject = g_hero.items[2].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = g_hero.items[1].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = g_hero.items[1].moby2;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = g_hero.items[4].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = g_hero.items[4].moby2;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = g_hero.items[4].moby3;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
    }
}
