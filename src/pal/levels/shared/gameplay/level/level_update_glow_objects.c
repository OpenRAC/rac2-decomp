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
void level_update_glow_objects_pal(char *arg0)
{
    int i;
    Moby *node;
    unsigned short v;

    if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && g_current_game_mode_l00 != GAME_MODE_SPACE)
        return;

    if (g_hero.items[2].moby == 0)
        SpawnHeroItemMobies_pal();

    for (i = 0; i < g_scene_playback_state_l00.count; i++) {
        node = (void *)g_scene_playback_state_l00.objects[i];
        if (node != 0 && (node->oclass == MOBY_CLASS_PILOTS_HELMET ||
                          node->oclass == 0xD54)) {
            v = node->flags;
            node->flags = v | 0x800;
        }
    }

    part_spawn_effect_from_record(arg0);
    update_hero_item_mobys_pal(arg0);
    level_fade_glow_colors_pal();

    {
        Moby *node;

        node = g_hero.items[2].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = g_hero.items[1].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = g_hero.items[1].moby2;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = g_hero.items[4].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = g_hero.items[4].moby2;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = g_hero.items[4].moby3;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
    }
}

/* One-shot spawn: arms the state word, and when the slot is free asks the allocator for a
   0x50A object, writes its flags, the packed constant at +0x38 and the level's tag, then runs
   the two level entry points on the argument. */
void level_spawn_glow_object_pal(char *arg0) {
    Moby *node;

    g_hero.items[2].item_id = ITEM_MEGACORP_HELMET;
    if ((int)g_hero.items[2].moby == 0) {
        node = CreateMoby(MOBY_CLASS_PILOTS_HELMET);
        if (node != 0) {
            node->draw_dist = 0x20;
            node->flags =
                node->flags | 2;
            node->in_view = 1;
            node->light = 0x20202000000000UL;
            node->update = 0;
            if (node->pclass->metal_part_count != 0)
                node->metal_dist = 0x10;
            node->flags =
                node->flags | 0x800;
            g_hero.items[2].moby = node;
            g_hero.items[2].state = HERO_ITEM_READY;
        }
    }
    part_spawn_effect_from_record(arg0);
    update_hero_item_mobys(arg0);
}
