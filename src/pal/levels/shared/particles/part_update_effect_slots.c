#include "common.h"
#include "pal_units.h"
#include "globals/particle_effect_slots_data.h"

extern ParticleEffectSlotsData g_particle_l00_effect_slots[];
extern float ref_L00_002ED808_00(float, float);
extern void ref_L00_002ED808_01(void *, int, int);

/* Steps the sixteen slots: eases the angle down by five degrees a tick and drops a slot
   when its countdown reaches zero. 0.087266475f is 0x3DB2B8C4 as retail materialises it. */
void part_l00_update_effect_slots_pal(void) {
    ParticleEffectSlotsData *e = g_particle_l00_effect_slots;
    int i = 15;

    do {
        if ((short)e->frames > 0) {
            e->angle = ref_L00_002ED808_00(e->angle, PAL_SPEED(DEG(5)));
            if ((short)e->frames >= 13)
                e->alpha += 5;
            else
                e->alpha -= 5;
            e->frames--;
            if ((short)e->frames <= 0)
                ref_L00_002ED808_01(e, 0, 0x20);
        }
        i--;
        e++;
    } while (i >= 0);
}
