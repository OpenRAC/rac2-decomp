#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
extern u8 g_item_slot_to_record[];
extern char g_weapon_l00_table[];
extern int hero_slot_item_id(int);
typedef struct {
    u8 pad[0x28];
    int v;
} WeaponEntry;

/* Returns an id number for the hero's current weapon or form, or 0 when none applies. */
int hero_get_weapon_or_form_id(char *useWeapon)
{
    Hero *hero = &g_hero;

    if (hero->vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (useWeapon != 0 && hero->item_anim_held != 0 && hero->item_near_wall == 0) {
        int weaponSlot = hero_slot_item_id(0);
        return ((WeaponEntry *)(g_weapon_l00_table + g_item_slot_to_record[weaponSlot] * 224))->v;
    }
    useWeapon = &g_hero;
    if (*(int *)(useWeapon + 0x24CC) != 1)
        return *(u8 *)(useWeapon + 0x1492) ? 0x67 : 0;
    return 0x51;
}
