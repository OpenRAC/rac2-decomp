#include "common.h"
#include "structs/hero.h"


/* Movement constants (floats at 0x1A7DB0, +4 and +0x10 are read in retail); an sdata
   aggregate read at an offset, so the address is the assembler macro, never split. */
extern float g_hero_speed_params[] MACRO_ADDR;
extern void hero_resolve_stick_direction(int, float);


/* Sets the hero wanted speed from the stick, slowing it down in one special state. */
void hero_update_target_speed(void)
{
    hero_resolve_stick_direction(0, 1.0f);
    if (0.0f < g_hero.target_speed) {
        g_hero.target_speed = g_hero_speed_params[4] * (g_hero.stick_magnitude * 0.016666668f);
    }
    if (g_hero.state.current == HERO_STATE_WADE) {
        g_hero.target_speed = g_hero.target_speed * 0.8f;
        if (g_hero.target_speed < 0.041666668f) {
            g_hero.target_speed = 0.041666668f;
        }
    }
}
