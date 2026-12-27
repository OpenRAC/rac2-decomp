#include "common.h"
#include "game/math.h"
#include "pal_units.h"
#include "globals/particle_effect_slots_data.h"

extern ParticleEffectSlotsData g_glow_table_l00[];

/* Steps the sixteen slots: eases the angle down by five degrees a tick and drops a slot
   when its countdown reaches zero. 0.087266475f is 0x3DB2B8C4 as retail materialises it. */
void part_update_effect_slots_l00_pal(void) {
    ParticleEffectSlotsData *entry = g_glow_table_l00;
    int i = 15;

    do {
        if ((short)entry->frames > 0) {
            entry->angle = fast_subtract_rotations(entry->angle, PAL_SPEED(DEG(5)));
            if ((short)entry->frames >= 13)
                entry->alpha += 5;
            else
                entry->alpha -= 5;
            entry->frames--;
            if ((short)entry->frames <= 0)
                FastMemSet(entry, 0, 0x20);
        }
        i--;
        entry++;
    } while (i >= 0);
}
