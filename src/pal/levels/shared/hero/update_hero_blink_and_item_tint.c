#include "common.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "game/gameplay.h"

extern void hero_copy_color_to_slot_objects(void);
extern void hero_empty_hook(int first, void *second);

/* Flashes the hero a dark and light blue tint for the first half second of certain states. Then, if an item is equipped and ready, updates its effect (PAL). */
void UpdateHeroBlinkAndItemTint_pal(void)
{
    int r, g, b;
    int active = 0;
    if (g_hero.state.current == HERO_STATE_ELECTRIC_DEATH || g_hero.state.current == HERO_STATE_DYING_UNDERWATER)
        active = g_hero.state_timer < 25;
    if (active) {
        get_moby_color(g_hero.moby, &r, &g, &b);

        if (g_hero.state_timer % 4 < 3) {
            r = 0;
            g = 0;
            b = 0;
        } else {
            r = 0x90;
            g = 0x90;
            b = 0xF0;
        }

        set_moby_color(g_hero.moby, r, g, b);
        hero_copy_color_to_slot_objects();
    }

    if (g_hero.items[0].item_id >= 0) {
        unsigned char index = g_item_slot_to_record[g_hero.items[0].item_id];
        char *record = (char *)&g_weapon_table_l00[index].is_weapon;

        if (*(u8 *)(record + 4) != 0) {
            Moby *state = g_hero.items[0].moby;

            if ((int)state != 0)
                hero_empty_hook((int)state, g_hero.moby);
        }
    }
}
