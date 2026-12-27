#include "common.h"
#include "enums/item_id.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "game/hero.h"
/* hero_set_turn_rates_pal, the PAL copy of hero_set_turn_rates: the same C, where 0.022f becomes
   0.031680003f; 0.02f becomes 0.028800001f; 0.01f becomes 0.014400001f; 0.093084246f
   becomes 0.11170109f; 0.06399541f becomes 0.0767945f; 0.031997707f becomes
   0.03839725f; 0.27f becomes 0.38880002f; 0.035f becomes 0.050400004f; 0.19489513f
   becomes 0.23387417f; 0.017f becomes 0.024480002f; 0.18f becomes 0.2592f; 0.14544412f
   becomes 0.17453296f; 0.009f becomes 0.01296f; 0.15f becomes 0.21600002f; 0.078539826f
   becomes 0.094247796f. */

/* Picks how quickly the hero turns, based on how fast the hero moves and the current state, then applies it (PAL: 50 Hz rates). */
void hero_set_turn_rates_pal(void)
{
    float speed = g_hero.stick_magnitude;
    float first;
    float second;
    float third;
    if (speed == 1.0f) {
        first = PAL_ACCEL(0.022f);
    } else {
        first = speed * PAL_ACCEL(0.02f);
        if (first > PAL_ACCEL(0.022f))
            first = PAL_ACCEL(0.022f);
        if (first < PAL_ACCEL(0.01f))
            first = PAL_ACCEL(0.01f);
    }
    if (g_hero.stick_magnitude == 1.0f) {
        third = 0.11170109f;
    } else {
        third = speed * PAL_SPEED(DEG_PER_SEC(220));
        if (third > 0.11170109f)
            third = 0.11170109f;
        if (third < PAL_SPEED(DEG_PER_SEC(110)))
            third = PAL_SPEED(DEG_PER_SEC(110));
    }
    second = PAL_ACCEL(0.27f);
    if (g_hero.run_quick_turn) {
        first = PAL_ACCEL(0.035f);
        third = PAL_SPEED(PER_SEC(DEG(670)));
    }
    switch (hero_slot_item_id(0)) {
    case ITEM_SHEEPINATOR:
    case ITEM_PLASMA_COIL:
    case ITEM_LAVA_GUN:
    case ITEM_LANCER:
    case ITEM_THERMANATOR:
    case ITEM_TRACTOR_BEAM:
        if (g_hero.item_anim_active && !g_hero.run_quick_turn) {
            if (speed > 0.95f) {
                first = PAL_ACCEL(0.017f);
                second = PAL_ACCEL(0.18f);
                third = 0.17453296f;
            } else {
                first = speed * PAL_ACCEL(0.009f);
                second = PAL_ACCEL(0.15f);
                third = speed * PAL_SPEED(DEG_PER_SEC(270));
            }
        }
        break;
    default:
        break;
    }
    hero_steer_heading(0, first, second, third);
}
