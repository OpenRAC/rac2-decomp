#include "common.h"
#include "structs/moby.h"


extern char g_hero_state[];
extern int g_game_l00_mode __attribute__((sda));
extern void SpawnHeroItemMobies_pal(void);
extern void update_hero_item_mobys_pal(char *);
extern void level_fade_glow_colors_pal(void);
typedef struct {
    unsigned char pad0[0x1270];
    void *f1270;
    void *f1274;
    unsigned char pad1[0x12C0 - 0x1278];
    void *f12C0;
    unsigned char pad2[0x1360 - 0x12C4];
    void *f1360;
    void *f1364;
    void *f1368;
} Base_2A;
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
    void *node;
    unsigned short v;

    if (g_game_l00_mode != 2 && g_game_l00_mode != 6)
        return;

    if (((Base_2A *)g_hero_state)->f12C0 == 0)
        SpawnHeroItemMobies_pal();

    for (i = 0; i < g_tutorial_probe_context.count; i++) {
        node = g_tutorial_probe_context.list[i];
        if (node != 0 && (*(short *)((char *)node + 0xAA) == 0x50A ||
                          *(short *)((char *)node + 0xAA) == 0xD54)) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v | 0x800;
        }
    }

    part_spawn_effect_from_record(arg0);
    update_hero_item_mobys_pal(arg0);
    level_fade_glow_colors_pal();

    {
        void *node;
        Base_2A *state = (Base_2A *)g_hero_state;

        node = state->f12C0;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
        node = state->f1270;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
        node = state->f1274;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
        node = state->f1360;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
        node = state->f1364;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
        node = state->f1368;
        if (node != 0) {
            v = *(unsigned short *)((char *)node + 0x34);
            *(unsigned short *)((char *)node + 0x34) = v & 0xFFFE;
        }
    }
}


extern char D_00189E20_4D98[];
extern void part_spawn_effect_from_record(char *);
extern void update_hero_item_mobys(char *);

/* One-shot spawn: arms the state word, and when the slot is free asks the allocator for a
   0x50A object, writes its flags, the packed constant at +0x38 and the level's tag, then runs
   the two level entry points on the argument. */
void level_spawn_glow_object_pal(char *arg0) {
    char *base = D_00189E20_4D98;
    Moby *node;

    *(int *)(base + 0x12E8) = 0x2F;
    if (*(int *)(base + 0x12C0) == 0) {
        node = CreateMoby(0x50A);
        if (node != 0) {
            node->draw_dist = 0x20;
            node->flags =
                node->flags | 2;
            node->in_view = 1;
            node->light = 0x20202000000000UL;
            *(int *)&node->update = 0;
            if (*(unsigned char *)((int)node->pclass + 6) != 0)
                node->metal_dist = 0x10;
            node->flags =
                node->flags | 0x800;
            *(int *)(base + 0x12C0) = (int)node;
            *(int *)(base + 0x12E4) = 2;
        }
    }
    part_spawn_effect_from_record(arg0);
    update_hero_item_mobys(arg0);
}

