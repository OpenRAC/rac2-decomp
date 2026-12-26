#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "game/hero.h"
/* Same measured hero view used by hero_update_target_speed. */
extern float g_hero_speed_params[] MACRO_ADDR;
/* Calls a hero helper, then if a hero speed value is above zero, recomputes it from the hero timer. */
void hero_refresh_speed_from_timer(void)
{
    hero_resolve_stick_direction(0, 1.0f);
    if (0.0f < g_hero.target_speed)
        g_hero.target_speed = g_hero_speed_params[4] * (g_hero.stick_magnitude * PER_SEC(1));
}
