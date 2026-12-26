#include "common.h"
#include "structs/hero.h"
#include "structs/ui_pal.h"


/* Replace the value at offset 0x04 and, when it changes while the bound debug byte is zero, retain the previous value and set the two counters to 180 and 300; original game role is unknown. */
void meter_set_max_health_pal(UiMeter *owner, int value)
{
    int previous = owner->max_health;
    if (previous != value && g_hero.vehicle_mode == HERO_AS_RATCHET) {
        owner->old_max_health = previous;
        owner->flash_timer = 150;
        owner->show_timer = 250;
    }
    owner->max_health = value;
}

