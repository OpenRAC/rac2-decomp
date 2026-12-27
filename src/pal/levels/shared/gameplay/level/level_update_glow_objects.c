#include "common.h"
#include "globals/scene_playback_state.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/particles.h"
#include "game/hero.h"
#include "globals/tutorial_probe_context.h"

extern int g_current_game_mode_l00 __attribute__((sda));
extern void SpawnHeroItemMobies_pal(void);
extern void update_hero_item_mobys_pal(char *);
extern void level_fade_glow_colors_pal(void);
extern ScenePlaybackState g_scene_playback_state_l00;

/* Set bit 0x800 on list objects of either supported kind, dispatch the level
   updates, then clear bit 0 on the six resident object slots. */
void level_update_glow_objects_pal(char *object)
{
    int i;
    Moby *listObject;
    unsigned short v;

    if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && g_current_game_mode_l00 != GAME_MODE_SPACE)
        return;

    if (g_hero.items[2].moby == 0)
        SpawnHeroItemMobies_pal();

    for (i = 0; i < g_scene_playback_state_l00.count; i++) {
        listObject = (void *)g_scene_playback_state_l00.objects[i];
        if (listObject != 0 && (listObject->oclass == MOBY_CLASS_PILOTS_HELMET ||
                          listObject->oclass == MOBY_CLASS_PLAYER_SHIP)) {
            v = listObject->flags;
            listObject->flags = v | 0x800;
        }
    }

    part_spawn_effect_from_record(object);
    update_hero_item_mobys_pal(object);
    level_fade_glow_colors_pal();

    {
        Moby *listObject;

        listObject = g_hero.items[2].moby;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
        listObject = g_hero.items[1].moby;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
        listObject = g_hero.items[1].moby2;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
        listObject = g_hero.items[4].moby;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
        listObject = g_hero.items[4].moby2;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
        listObject = g_hero.items[4].moby3;
        if (listObject != 0) {
            v = listObject->flags;
            listObject->flags = v & 0xFFFE;
        }
    }
}

/* One-shot spawn: arms the state word, and when the slot is free asks the allocator for a
   0x50A object, writes its flags, the packed constant at +0x38 and the level's tag, then runs
   the two level entry points on the argument. */
void level_spawn_glow_object_pal(char *object) {
    Moby *glow_object;

    g_hero.items[2].item_id = ITEM_MEGACORP_HELMET;
    if ((int)g_hero.items[2].moby == 0) {
        glow_object = CreateMoby(MOBY_CLASS_PILOTS_HELMET);
        if (glow_object != 0) {
            glow_object->draw_dist = 0x20;
            glow_object->flags =
                glow_object->flags | MOBY_NO_UPDATE;
            glow_object->in_view = 1;
            glow_object->light = 0x20202000000000UL;
            glow_object->update = 0;
            if (glow_object->pclass->metal_part_count != 0)
                glow_object->metal_dist = 0x10;
            glow_object->flags =
                glow_object->flags | 0x800;
            g_hero.items[2].moby = glow_object;
            g_hero.items[2].state = HERO_ITEM_READY;
        }
    }
    part_spawn_effect_from_record(object);
    update_hero_item_mobys(object);
}
