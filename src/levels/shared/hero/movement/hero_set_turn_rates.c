#include "common.h"
#include "enums/item_id.h"
#include "units.h"
#include "structs/hero.h"
#include "game/hero.h"

/* Picks how quickly the hero turns, based on how fast the hero moves and the current state, then applies it. */
void hero_set_turn_rates(void)
{
    float speed = g_hero.stick_magnitude;
    float first;
    float second;
    float third;
    if (speed == 1.0f) {
        first = 0.022f;
    } else {
        first = speed * 0.02f;
        if (first > 0.022f)
            first = 0.022f;
        if (first < 0.01f)
            first = 0.01f;
    }
    if (g_hero.stick_magnitude == 1.0f) {
        third = PER_SEC(DEG(320));
    } else {
        third = speed * DEG_PER_SEC(220);
        if (third > PER_SEC(DEG(320)))
            third = PER_SEC(DEG(320));
        if (third < DEG_PER_SEC(110))
            third = DEG_PER_SEC(110);
    }
    second = 0.27f;
    if (g_hero.run_quick_turn) {
        first = 0.035f;
        third = PER_SEC(DEG(670));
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
                first = 0.017f;
                second = 0.18f;
                third = DEG_PER_SEC(500);
            } else {
                first = speed * 0.009f;
                second = 0.15f;
                third = speed * DEG_PER_SEC(270);
            }
        }
        break;
    default:
        break;
    }
    hero_steer_heading(0, first, second, third);
}
