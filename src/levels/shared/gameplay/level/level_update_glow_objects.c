#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_game_l00_mode __attribute__((sda));

extern void SpawnHeroItemMobies(void);

extern void part_spawn_effect_from_record(char *);

extern void update_hero_item_mobys(char *);

extern void level_fade_glow_colors(void);

#ifndef RAC2_T_BASE_2A
#define RAC2_T_BASE_2A
#endif

#ifndef RAC2_T_REC_1BCAC0
#define RAC2_T_REC_1BCAC0
typedef struct {
    unsigned char pad0[0x44];
    short count;
    unsigned char pad1[0x18C - 0x46];
    void *list[1];
} RecordView;
#endif

extern RecordView g_tutorial_probe_context;

/* Set bit 0x800 on list objects of either supported kind, dispatch the level
   updates, then clear bit 0 on the six resident object slots. */
/* Marks level glow objects as drawn, runs the level updates, then clears the visible flag on the resident objects. */
void level_update_glow_objects(char *object)
{
    int i;
    Moby *listObject;
    unsigned short flags;

    if (g_game_l00_mode != 2 && g_game_l00_mode != 6)
        return;

    if (g_hero.items[2].moby == 0)
        SpawnHeroItemMobies();

    for (i = 0; i < g_tutorial_probe_context.count; i++) {
        listObject = g_tutorial_probe_context.list[i];
        if (listObject != 0 && (listObject->oclass == 0x50A /* moby class 1290 */ ||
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
        Hero *hero = &g_hero;

        listObject = hero->items[2].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = hero->items[1].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = hero->items[1].moby2;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = hero->items[4].moby;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = hero->items[4].moby2;
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
        listObject = *(void * *)((char *)(u8 *)hero + 0x1368);
        if (listObject != 0) {
            flags = listObject->flags;
            listObject->flags = flags & 0xFFFE;
        }
    }
}
