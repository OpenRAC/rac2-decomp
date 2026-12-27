#include "common.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/gameplay.h"
/* Puts an item in the slot that it belongs to (hand, feet, head or back), and loads its class when needed.
 * Returns 1 when it worked. */
int hero_equip_item(int index)
{
    WeaponRow *rows = (WeaponRow *)&g_weapon_table[0].is_weapon;
    unsigned char *key = &g_item_slot_to_record[index];
    int result = 0;
    int state = rows[*key].slot;
    if (state == 0) {
        if (load_is_class_cached(rows[*key].moby_class[0]) || !g_music_state.read_state) {
            g_hero.pending_item[0] = index;
            if (!load_is_class_cached(rows[*key].moby_class[0])) LoadClassIntoFreeCacheSlot(rows[*key].moby_class[0]);
            result = 1;
        }
    } else if (state == 3) { g_hero.pending_item[3] = index; result = 1; }
    else if (state == 2) { g_hero.pending_item[2] = index; result = 1; }
    else if (state == 1) { g_hero.pending_item[1] = index; result = 1; }
    return result;
}
