#include "common.h"
#include "pal_units.h"
#include "game/hero.h"

#include "structs/hero.h"
extern float g_hero_speed_params[] MACRO_ADDR;

/* Sets the hero wanted speed from the stick, slowing it down in one special state. */
void hero_update_target_speed_pal(void)
{
    hero_resolve_stick_direction(0, 1.0f);
    if (0.0f < g_hero.target_speed) {
        g_hero.target_speed = g_hero_speed_params[4] * (g_hero.stick_magnitude * PAL_SPEED(PER_SEC(1)));
    }
    if (g_hero.state.current == HERO_STATE_WADE) {
        g_hero.target_speed = g_hero.target_speed * 0.8f;
        if (g_hero.target_speed < PAL_SPEED(PER_SEC(2.5f))) {
            g_hero.target_speed = PAL_SPEED(PER_SEC(2.5f));
        }
    }
}
