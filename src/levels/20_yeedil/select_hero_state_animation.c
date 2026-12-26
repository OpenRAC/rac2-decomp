#include "common.h"
#include "structs/hero.h"

extern u8 g_item_slot_to_record[];
extern char g_item_l20_record_table[];
extern s32 hero_slot_item_id(s32 index);

typedef struct {
    u8 pad[0x28];
    s32 animation;
} AnimationEntry;

/* Picks which animation the hero should use for its current state: standing, weapon pose, or a ride pose. */
s32 SelectHeroStateAnimation(s32 allow_weapon)
{
    char *hero;
    u8 state = (char)g_hero.vehicle_mode;

    switch (state) {
    case HERO_AS_CLANK:
        return 0;
    case 4:
        return 0xD;
    }
    if (allow_weapon != 0) {
        char *hero = &g_hero;
        if (*(u8 *)(hero + 0x22BA) != 0 && *(s16 *)(hero + 0x24EC) == 0) {
            int idx = hero_slot_item_id(0);

            return ((AnimationEntry *)(g_item_l20_record_table + g_item_slot_to_record[idx] * 224))->animation;
        }
    }
    hero = &g_hero;
    if (*(int *)(hero + 0x24CC) != 1)
        return *(u8 *)(hero + 0x1492) ? 0x67 : 0;
    return 0x51;
}

