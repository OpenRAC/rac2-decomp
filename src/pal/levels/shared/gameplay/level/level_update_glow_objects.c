#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"


extern int g_game_l00_mode __attribute__((sda));
extern void SpawnHeroItemMobies_pal(void);
extern void update_hero_item_mobys_pal(char *);
extern void level_fade_glow_colors_pal(void);
typedef struct {
    unsigned char pad0[0x44];
    short count;
    unsigned char pad1[0x18C - 0x46];
    void *list[1];
} RecordView;
extern RecordView g_tutorial_probe_context;

/* Set bit 0x800 on list objects of either supported kind, dispatch the level
   updates, then clear bit 0 on the six resident object slots. */
void level_update_glow_objects_pal(char *arg0)
{
    int i;
    Moby *node;
    unsigned short v;

    if (g_game_l00_mode != 2 && g_game_l00_mode != 6)
        return;

    if (g_hero.items[2].moby == 0)
        SpawnHeroItemMobies_pal();

    for (i = 0; i < g_tutorial_probe_context.count; i++) {
        node = g_tutorial_probe_context.list[i];
        if (node != 0 && (node->oclass == 0x50A ||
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
        Hero *state = &g_hero;

        node = state->items[2].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = state->items[1].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = state->items[1].moby2;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = state->items[4].moby;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = state->items[4].moby2;
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
        node = *(void * *)((char *)(u8 *)state + 0x1368);
        if (node != 0) {
            v = node->flags;
            node->flags = v & 0xFFFE;
        }
    }
}


extern void part_spawn_effect_from_record(char *);
extern void update_hero_item_mobys(char *);

/* One-shot spawn: arms the state word, and when the slot is free asks the allocator for a
   0x50A object, writes its flags, the packed constant at +0x38 and the level's tag, then runs
   the two level entry points on the argument. */
void level_spawn_glow_object_pal(char *arg0) {
    Hero *base = &g_hero;
    Moby *node;

    base->items[2].item_id = ITEM_MEGACORP_HELMET;
    if ((int)base->items[2].moby == 0) {
        node = CreateMoby(0x50A);
        if (node != 0) {
            node->draw_dist = 0x20;
            node->flags =
                node->flags | 2;
            node->in_view = 1;
            node->light = 0x20202000000000UL;
            *(int *)&node->update = 0;
            if (*(unsigned char *)((int)((u8 *)node->pclass) + 6) != 0)
                node->metal_dist = 0x10;
            node->flags =
                node->flags | 0x800;
            *(int *)&base->items[2].moby = (int)node;
            base->items[2].state = HERO_ITEM_READY;
        }
    }
    part_spawn_effect_from_record(arg0);
    update_hero_item_mobys(arg0);
}

