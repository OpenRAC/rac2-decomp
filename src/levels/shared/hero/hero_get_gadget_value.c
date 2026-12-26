#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
extern u8 g_item_slot_to_record[];
extern char g_item_l03_record_table[];
extern int hero_slot_item_id(int);
typedef struct {
    u8 pad[0x28];
    int v;
} WeaponEntry;

/* func_L00_002A4E48 without the 0x1492 fallback: 0x51 or 0. */
/* Looks up a number tied to the hero's current gadget, or gives 0x51 in one special mode and 0 otherwise. */
int hero_get_gadget_value(char *object)
{
    Hero *hero = &g_hero;

    if (hero->vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (object != 0 && hero->item_anim_held != 0 && hero->item_near_wall == 0) {
        int idx = hero_slot_item_id(0);
        return ((WeaponEntry *)(g_item_l03_record_table + g_item_slot_to_record[idx] * 224))->v;
    }
    {
        Hero *heroBlock = &g_hero;
        if (heroBlock->health.hp != 1)
            return 0;
    }
    return 0x51;
}
