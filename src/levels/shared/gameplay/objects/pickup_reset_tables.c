#include "common.h"
#include "structs/space_ship_ammo.h"
#include "structs/moby.h"
#include "pvars/space_ship.h"

extern s32 g_pickup_spawn_budget __attribute__((sda));
extern s32 g_pickup_counts[3] __attribute__((sda));
extern s32 g_pickup_slot_table[3][60];
extern SpaceShipAmmo g_giant_clank_ammo;
extern SpaceShipAmmo *g_space_ship_ammo __attribute__((sda));

/* Clears the counts and rows of spawned pickups and sets the starting limits from the ship. */
void pickup_reset_tables(Moby *moby) {
    SpaceShipVars *pvars = moby->pvars;
    s32 i, j;
    SpaceShipAmmo *ship_ammo;
    s32 ammo, second_ammo;

    g_pickup_spawn_budget = 0;
    for (i = 0; i < 3; i++) {
        s32 *slots;

        g_pickup_counts[i] = 0;
        slots = g_pickup_slot_table[i];
        for (j = 0x31; j >= 0; j--)
            slots[j] = 0;
    }
    ship_ammo = g_space_ship_ammo;
    second_ammo = pvars->second_ammo_max;
    g_giant_clank_ammo.second_ammo = second_ammo;
    ship_ammo->second_ammo = second_ammo;
    ammo = pvars->ammo_max;
    g_giant_clank_ammo.ammo = ammo;
    ship_ammo->ammo = ammo;
    g_giant_clank_ammo.boost_frames = 0;
    ship_ammo->boost_frames = 0;
    g_giant_clank_ammo.second_boost_frames = 0;
    ship_ammo->second_boost_frames = 0;
}
