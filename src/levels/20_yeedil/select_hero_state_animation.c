#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "game/hero.h"

extern WeaponRow g_weapon_l20_table[];


/* Picks which animation the hero should use for its current state: standing, weapon pose, or a ride pose. */
s32 SelectHeroStateAnimation(s32 allow_weapon)
{
    u8 state = (char)g_hero.vehicle_mode;

    switch (state) {
    case HERO_AS_CLANK:
        return 0;
    case HERO_AS_RECEIVER_BOT:
        return 0xD;
    }
    if (allow_weapon != 0) {
        if (g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
            int idx = hero_slot_item_id(0);

            return (&g_weapon_l20_table[g_item_slot_to_record[idx]])->fire_anim;
        }
    }
    if (g_hero.health.hp != 1)
        return g_hero.on_ice_ground ? 0x67 : 0;
    return 0x51;
}
