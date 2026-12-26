#include "common.h"
#include "pal_frames.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"

/* table_reset_working_values_pal, the PAL copy of table_reset_working_values: the same C, where two f14 values
   are scaled to 50 Hz. */

extern ShipItem g_ship_items_l05[];

void table_reset_working_values_pal(void)
{
    int i;

    for (i = 0; i < 15; i++)
        g_ship_items_l05[i].ammo = g_ship_items_l05[i].start_ammo;
    g_ship_items_l05[SHIP_ITEM_BOOST].ammo = PAL_FRAMES(g_ship_items_l05[SHIP_ITEM_BOOST].start_ammo);
    g_ship_items_l05[SHIP_ITEM_BOOST_2].ammo = PAL_FRAMES(g_ship_items_l05[SHIP_ITEM_BOOST_2].start_ammo);
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
}
