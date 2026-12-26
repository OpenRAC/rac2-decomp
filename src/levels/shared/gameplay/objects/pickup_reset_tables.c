#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PickupResetVars {
    /* 0x00 */ u8 pad_00[0x32A];
    /* 0x32A */ s16 start_entry_32A;
    /* 0x32C */ u8 pad_32C[0x2];
    /* 0x32E */ s16 start_entry_32E;
} PickupResetVars;

extern s32 g_pickup_spawn_budget __attribute__((sda));
extern s32 g_pickup_counts[3] __attribute__((sda));
extern s32 g_pickup_slot_table[3][60];
extern s32 g_pickup_entry_table[4];
extern s32 *g_space_ship_pickup_slots __attribute__((sda));

/* Clears the counts and rows of spawned pickups and sets the starting limits from the ship. */
void pickup_reset_tables(Moby *moby) {
    PickupResetVars *pvars = moby->pvars;
    s32 i, j;
    s32 *ship_entries;
    s32 start_entry_2, start_entry_3;

    g_pickup_spawn_budget = 0;
    for (i = 0; i < 3; i++) {
        s32 *slots;

        g_pickup_counts[i] = 0;
        slots = g_pickup_slot_table[i];
        for (j = 0x31; j >= 0; j--)
            slots[j] = 0;
    }
    ship_entries = g_space_ship_pickup_slots;
    start_entry_3 = pvars->start_entry_32E;
    g_pickup_entry_table[3] = start_entry_3;
    ship_entries[3] = start_entry_3;
    start_entry_2 = pvars->start_entry_32A;
    g_pickup_entry_table[2] = start_entry_2;
    ship_entries[2] = start_entry_2;
    g_pickup_entry_table[0] = 0;
    ship_entries[0] = 0;
    g_pickup_entry_table[1] = 0;
    ship_entries[1] = 0;
}
