#include "common.h"
#include "enums/game_mode.h"
#include "game/save.h"

extern float g_fade_level_sda;

/* Resident fade state, addressed through $gp: the value the setter moves, and its flag. */
extern int g_fade_timer;

/* The same state word where it is NOT small data: the retail materialises its address. */
extern float g_fade_level;


extern short g_upgraded_item;
extern short g_upgrade_next_row;

/* Returns the current fade value. */
float fade_get_value(void)
{
    return g_fade_level_sda;
}

/* sets the fade value to its default (0) or its raised value (otherwise) and clears the flag */
void fade_set_level(int raised)
{
    float level = 40.0f;
    if (raised) {
        level = 100.0f;
        g_fade_level = level;
    } else {
        g_fade_level_sda = level;
    }
    g_fade_timer = 0;
}

/* the reset side: clears the absolute word and the flag */
void fade_reset_level(void)
{
    g_fade_level = 0;
    g_fade_timer = 0;
}

/* Starts the weapon upgrade scene for this item and the row that it turns into. */
void weapon_upgrade_begin(int x, int y)
{
    g_upgraded_item = x;
    g_upgrade_next_row = y;
    game_mode_begin(GAME_MODE_WEAPON_UPGRADE, GAME_MODE_STAYS, 0, 0, 0);
}
