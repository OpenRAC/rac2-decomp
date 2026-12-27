#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "game/gameplay.h"

extern unsigned int g_ship_parts_shown __attribute__((sda));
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

/* Moves the subtitles by y for that many frames. */
void subtitle_set_offset(int first, int second) {
    int *pair = g_subtitle_state_l05;
    pair[0x11] = second + 1;
    pair[0x10] = first;
}

/* Sets which ship items the player owns and which version of each is in use, from the bits of
   g_ship_parts_shown. */
void ship_items_set_from_equipment(void)
{
    if (g_ship_parts_shown & 0x40) {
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
        flags = g_ship_parts_shown;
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
        int flags = g_ship_parts_shown;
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
        flags = g_ship_parts_shown;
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
        int flags = g_ship_parts_shown;
        items[SHIP_ITEM_TORPEDO].is_active = 0;
        items[SHIP_ITEM_TORPEDO_2].is_active = 0;
        if (flags & 0x1000) items[SHIP_ITEM_NUKE].is_owned = 1;
        else items[SHIP_ITEM_NUKE].is_owned = 0;
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_ship_parts_shown;
        items[SHIP_ITEM_NUKE].is_active = 0;
        if (flags & 0x2000) items[SHIP_ITEM_HYPERSPACE].is_owned = 1;
        else items[SHIP_ITEM_HYPERSPACE].is_owned = 0;
    }
    {
        ShipItem *items = g_ship_items_l05;
        int flags = g_ship_parts_shown;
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
        flags = g_ship_parts_shown;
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

/* Sets marker_value of an enemy ship. */
void enemy_ship_set_marker_value(struct Moby *objectId, int value) {
    FlightMotion *state = moby_get_flight_motion(objectId, value);
    if (state != 0)
        state->marker_value = value;
}

extern int g_space_enemy_kinds[];

/* The leaders of all kinds of enemies in this level. */
int *space_get_enemy_kinds(void) {
    return g_space_enemy_kinds;
}

extern SpaceMissionState g_space_mission_state_l05;

/* Says whether all enemies of the mission are gone. */
void space_set_no_enemies(int value) {
    g_space_mission_state_l05.no_enemies = value;
}

/* Says whether the mission is a race. */
void space_set_is_race(int value) {
    g_space_mission_state_l05.is_race = value;
}

/* Is the mission a race? */
int space_is_race(void) {
    return g_space_mission_state_l05.is_race;
}

/* Stops the ship, or lets it fly again. */
void space_set_ship_stopped(int value) {
    g_space_mission_state_l05.ship_stopped = value;
}

/* Is the ship held still? */
int space_is_ship_stopped(void) {
    return g_space_mission_state_l05.ship_stopped;
}

/* Takes away all shots of the enemies. */
void space_clear_enemy_shots(void) {
    char *base = (char *)&g_space_mission_state_l05 + 0xC0;
    int *entry = (int *)(base + 0x3FD0);
    int i = 0x7F;
    do {
        *entry = 0;
        entry -= 0x20;
        i--;
    } while (i >= 0);
}

extern ShipItem g_ship_items_alt[];

/* Takes ammo from the version of the item that is in use. */
void ship_item_use_ammo(int index, int step)
{
    int slot = ship_item_find_active_version(index);

    if (slot < 0)
        slot = ship_item_get_owned_level(index);
    g_ship_items_alt[slot].ammo -= step;
    if (g_ship_items_alt[slot].ammo <= 0)
        g_ship_items_alt[slot].ammo = 0;
}

/* Adds a step to the stored value, never above the stored limit. */
void ship_item_add_ammo(int index, int step)
{
    int slot = ship_item_find_active_version(index);

    if (slot < 0)
        slot = ship_item_get_owned_level(index);
    g_ship_items_alt[slot].ammo += step;
    if (g_ship_items_alt[slot].max_ammo < g_ship_items_alt[slot].ammo)
        g_ship_items_alt[slot].ammo = g_ship_items_alt[slot].max_ammo;
}

/* Add an argument to the stored value and clamp it into [8, 15]. */
/* Adds to the stored value and keeps it between 8 and 15. */
void space_add_ship_speed(float amount)
{
    SpaceMissionState *values = &g_space_mission_state_l05;
    float total = values->ship_speed + amount;
    float limit = 15.0f;

    values->ship_speed = total;
    if (total > limit) {
        values->ship_speed = limit;
    } else {
        limit = 8.0f;
        if (total < limit)
            values->ship_speed = limit;
    }
}

/* Returns the stored value that is kept between 8 and 15. */
float space_get_ship_speed(void) {
    return g_space_mission_state_l05.ship_speed;
}

extern FlightMotion *moby_get_flight_motion(char *);

extern void space_enemy_end_attack(char *);

/* Hand the object over, then clear its action state and step the shared counter. */
void space_enemy_reset(Moby *moby)
{
    char *state = moby_get_flight_motion(moby);

    if (state == 0)
        return;
    space_enemy_end_attack(moby);
    moby->draw_dist = 0;
    moby->flags = moby->flags | (MOBY_HIDDEN | MOBY_NO_UPDATE);
    moby->update_dist = 0;
    moby->collision = 0;
    *(int *)(state + 0x110) = 0;
    if (g_space_mission_state_l05.enemies != 0)
        g_space_mission_state_l05.enemies = g_space_mission_state_l05.enemies - 1;
}
