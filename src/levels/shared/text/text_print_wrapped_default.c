#include "common.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "game/gameplay.h"

extern unsigned int g_equipment_bits __attribute__((sda));
extern ShipItem g_ship_items_l05[];

extern int GetEffectTextureDescriptor(int);

typedef struct L05Glyph L05Glyph;
extern int FontPrintWrapped(int, int, int, int, unsigned long long, unsigned char *, int,
                             unsigned long long, L05Glyph *);

extern L05Glyph g_font_glyphs_medium_l05[];

/* Word-wrapped text in a box with a fresh texture and the shared font; returns the height used. */
int text_print_wrapped_default(int x, int y, int width, int height, unsigned long long color,
                      unsigned char *text, int count)
{
    int step = GetEffectTextureDescriptor(2);

    return FontPrintWrapped(x, y, width, height, color, text, count, step, g_font_glyphs_medium_l05);
}

extern int g_subtitle_state_l05[];

/* Stores the pair and steps the second half of the counter. */
/* Stores a pair of numbers in a shared block, adding one to the second. */
void level_store_pair_with_increment(int first, int second) {
    int *pair = g_subtitle_state_l05;
    pair[0x11] = second + 1;
    pair[0x10] = first;
}

/* Fills the slot table from the hero's equipment bits (the word SpawnEquipmentPieces reads).
 * The table holds 15 entries of 0x28 bytes; each bit group sets the +0x00 and +0x18
 * words of a few entries; bits 7-8, 10-11 and 14-15 are read as two-bit fields. */
void InitSlotFlagsFromEquipment(void)
{
    if (g_equipment_bits & 0x40) {
        g_ship_items_l05[SHIP_ITEM_LASER_2].is_owned = 1;
        g_ship_items_l05[SHIP_ITEM_LASER_2].is_active = 1;
        g_ship_items_l05[SHIP_ITEM_LASER].is_active = 0;
    } else {
        g_ship_items_l05[SHIP_ITEM_LASER].is_active = 1;
        g_ship_items_l05[SHIP_ITEM_LASER_2].is_active = 0;
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags;
        items[SHIP_ITEM_LASER].is_owned = 1;
        flags = g_equipment_bits;
        if (flags & 0x100) {
            items[SHIP_ITEM_MINE_2].is_owned = 1;
            items[SHIP_ITEM_MINE].is_owned = 1;
        } else if (flags & 0x80) {
            items[SHIP_ITEM_MINE_2].is_owned = 0;
            items[SHIP_ITEM_MINE].is_owned = 1;
        } else {
            items[SHIP_ITEM_MINE_2].is_owned = 0;
            items[SHIP_ITEM_MINE].is_owned = 0;
        }
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_equipment_bits;
        items[SHIP_ITEM_MINE].is_active = 0;
        items[SHIP_ITEM_MINE_2].is_active = 0;
        if (flags & 0x200) {
            items[SHIP_ITEM_MISSILE].is_active = 0;
            items[SHIP_ITEM_MISSILE_2].is_owned = 1;
            items[SHIP_ITEM_MISSILE_2].is_active = 1;
        } else {
            items[SHIP_ITEM_MISSILE_2].is_active = 0;
            items[SHIP_ITEM_MISSILE].is_active = 1;
        }
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags;
        items[SHIP_ITEM_MISSILE].is_owned = 1;
        flags = g_equipment_bits;
        if (flags & 0x800) {
            items[SHIP_ITEM_TORPEDO_2].is_owned = 1;
            items[SHIP_ITEM_TORPEDO].is_owned = 1;
        } else if (flags & 0x400) {
            items[SHIP_ITEM_TORPEDO_2].is_owned = 0;
            items[SHIP_ITEM_TORPEDO].is_owned = 1;
        } else {
            items[SHIP_ITEM_TORPEDO_2].is_owned = 0;
            items[SHIP_ITEM_TORPEDO].is_owned = 0;
        }
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_equipment_bits;
        items[SHIP_ITEM_TORPEDO].is_active = 0;
        items[SHIP_ITEM_TORPEDO_2].is_active = 0;
        if (flags & 0x1000) items[SHIP_ITEM_NUKE].is_owned = 1;
        else items[SHIP_ITEM_NUKE].is_owned = 0;
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_equipment_bits;
        items[SHIP_ITEM_NUKE].is_active = 0;
        if (flags & 0x2000) items[SHIP_ITEM_HYPERSPACE].is_owned = 1;
        else items[SHIP_ITEM_HYPERSPACE].is_owned = 0;
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_equipment_bits;
        items[SHIP_ITEM_HYPERSPACE].is_active = 0;
        if (flags & 0x8000) {
            items[SHIP_ITEM_SHIELD_2].is_active = 0;
            items[SHIP_ITEM_SHIELD_3].is_active = 1;
            items[SHIP_ITEM_SHIELD].is_active = 0;
            items[SHIP_ITEM_SHIELD_3].is_owned = 1;
            items[SHIP_ITEM_SHIELD_2].is_owned = 1;
        } else if (flags & 0x4000) {
            items[SHIP_ITEM_SHIELD_2].is_active = 1;
            items[SHIP_ITEM_SHIELD_2].is_owned = 1;
            items[SHIP_ITEM_SHIELD].is_active = 0;
            items[SHIP_ITEM_SHIELD_3].is_owned = 0;
            items[SHIP_ITEM_SHIELD_3].is_active = 0;
        } else {
            items[SHIP_ITEM_SHIELD].is_active = 1;
            items[SHIP_ITEM_SHIELD_3].is_active = 0;
            items[SHIP_ITEM_SHIELD_2].is_active = 0;
            items[SHIP_ITEM_SHIELD_3].is_owned = 0;
            items[SHIP_ITEM_SHIELD_2].is_owned = 0;
        }
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags;
        items[SHIP_ITEM_SHIELD].is_owned = 1;
        flags = g_equipment_bits;
        if (flags & 0x10) {
            items[SHIP_ITEM_BOOST].is_active = 0;
            items[SHIP_ITEM_BOOST_2].is_owned = 1;
            items[SHIP_ITEM_BOOST_2].is_active = 1;
        } else {
            items[SHIP_ITEM_BOOST].is_active = 1;
            items[SHIP_ITEM_BOOST_2].is_active = 0;
        }
    }
    g_ship_items_l05[SHIP_ITEM_BOOST].is_owned = 1;
}

/* Finds an object's state and stores a value in it. */
void level_set_object_state_field(int objectId, int value) {
    FlightMotion *state = moby_get_motion_data(objectId, value);
    if (state != 0)
        state->marker_value = value;
}

extern int g_level_object_list[];

/* Returns the live object list. */
int *level_get_object_list(void) {
    return g_level_object_list;
}

extern int g_level_challenge_state_l05[];

/* Stores a value in the shared player state. */
void hero_set_state_value_a(int value) {
    g_level_challenge_state_l05[13] = value;
}

/* Stores a value in the shared player state. */
void hero_set_state_value_b(int value) {
    g_level_challenge_state_l05[15] = value;
}

/* Returns a value from the shared player state. */
int hero_get_state_value_b(void) {
    return g_level_challenge_state_l05[15];
}

/* Stores a value in the shared player state. */
void hero_set_state_value_c(int value) {
    g_level_challenge_state_l05[18] = value;
}

/* Returns a value from the shared player state. */
int hero_get_state_value_c(void) {
    return g_level_challenge_state_l05[18];
}

/* Clears a field in each of 128 records of the shared state. */
void level_clear_object_records(void) {
    char *base = (char *)g_level_challenge_state_l05 + 0xC0;
    int *entry = (int *)(base + 0x3FD0);
    int i = 0x7F;
    do {
        *entry = 0;
        entry -= 0x20;
        i--;
    } while (i >= 0);
}

extern ShipItem g_ship_items_alt[];

/* Takes a step off the stored value, never below zero. */
void slot_subtract_value_clamped(int index, int step)
{
    int slot = slot_find_active_in_chain(index);

    if (slot < 0)
        slot = ship_item_get_owned_level(index);
    g_ship_items_alt[slot].ammo -= step;
    if (g_ship_items_alt[slot].ammo <= 0)
        g_ship_items_alt[slot].ammo = 0;
}

/* Adds a step to the stored value, never above the stored limit. */
void slot_add_value_clamped(int index, int step)
{
    int slot = slot_find_active_in_chain(index);

    if (slot < 0)
        slot = ship_item_get_owned_level(index);
    g_ship_items_alt[slot].ammo += step;
    if (g_ship_items_alt[slot].max_ammo < g_ship_items_alt[slot].ammo)
        g_ship_items_alt[slot].ammo = g_ship_items_alt[slot].max_ammo;
}

/* Add an argument to the stored value and clamp it into [8, 15]. */
/* Adds to the stored value and keeps it between 8 and 15. */
void hero_add_clamped_stat(float amount)
{
    float *values = (float *)g_level_challenge_state_l05;
    float total = values[12] + amount;
    float limit = 15.0f;

    values[12] = total;
    if (total > limit) {
        values[12] = limit;
    } else {
        limit = 8.0f;
        if (total < limit)
            values[12] = limit;
    }
}

/* Returns the stored value that is kept between 8 and 15. */
float hero_get_clamped_stat(void) {
    return ((float *)g_level_challenge_state_l05)[12];
}

extern FlightMotion *moby_get_motion_data(char *);

extern void moby_release_motion_slot(char *);

/* Hand the object over, then clear its action state and step the shared counter. */
void moby_reset_action_state(Moby *moby)
{
    char *state = moby_get_motion_data(moby);

    if (state == 0)
        return;
    moby_release_motion_slot(moby);
    moby->draw_dist = 0;
    moby->flags = moby->flags | (MOBY_HIDDEN | MOBY_NO_UPDATE);
    moby->update_dist = 0;
    moby->collision = 0;
    *(int *)(state + 0x110) = 0;
    if (g_level_challenge_state_l05[4] != 0)
        g_level_challenge_state_l05[4] = g_level_challenge_state_l05[4] - 1;
}
