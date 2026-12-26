/* Source-shape reference: OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/hero_idle_and_animation.c. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
/* Blinks the hero tint, then updates an active equipped-item effect. */


extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern void get_moby_color(void *owner, int *a1, int *a2, int *a3);
extern void set_moby_color(void *owner, int a1, int a2, int a3);
extern void hero_copy_color_to_slot_objects(void);
extern void hero_empty_hook(int first, void *second);

/* Flashes the hero a dark and light blue tint for the first half second of certain states. Then, if an item is equipped and ready, updates its effect. */
void UpdateHeroBlinkAndItemTint(void)
{
    int red, green, blue;
    int active = 0;
    if (g_hero.state.current == HERO_STATE_ELECTRIC_DEATH || g_hero.state.current == HERO_STATE_DYING_UNDERWATER)
        active = g_hero.state_timer < 30;
    if (active) {
        get_moby_color(g_hero.moby, &red, &green, &blue);

        if (g_hero.state_timer % 4 < 3) {
            red = 0;
            green = 0;
            blue = 0;
        } else {
            red = 0x90;
            green = 0x90;
            blue = 0xF0;
        }

        set_moby_color(g_hero.moby, red, green, blue);
        hero_copy_color_to_slot_objects();
    }

    if (g_hero.items[0].item_id >= 0) {
        unsigned char index = g_item_slot_to_record[g_hero.items[0].item_id];
        char *record = (char *)&g_weapon_l00_table[index].is_weapon;

        if (*(u8 *)(record + 4) != 0) {
            int state = (int)g_hero.items[0].moby;

            if (state != 0)
                hero_empty_hook(state, g_hero.moby);
        }
    }
}
