#include "common.h"
#include "structs/hero.h"
/* Same measured hero view used by func_L00_002B3D10. */
extern float g_hero_speed_params[] MACRO_ADDR;
extern void hero_resolve_stick_direction(int, float);
/* Calls a hero helper, then if a hero speed value is above zero, recomputes it from the hero timer. */
void hero_refresh_speed_from_timer(void)
{
    hero_resolve_stick_direction(0, 1.0f);
    if (0.0f < g_hero.target_speed)
        g_hero.target_speed = g_hero_speed_params[4] * (g_hero.stick_magnitude * 0.016666668f);
}
