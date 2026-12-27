#include "common.h"
#include "structs/moby.h"


extern Moby *g_turret_target_moby_l00 __attribute__((sda));

/* Tells which of four related objects is current (0 to 3), or -1 if none. */
int moby_get_current_variant_index(void)
{
    Moby *p = g_turret_target_moby_l00;

    if (p) {
        switch (p->oclass) {
        case MOBY_CLASS_SIBERIUS_SHIP: return 0;
        case MOBY_CLASS_SIBERIUS_SHIP_2: return 1;
        case MOBY_CLASS_SIBERIUS_SHIP_3: return 2;
        case MOBY_CLASS_SIBERIUS_SHIP_4: return 3;
        }
    }
    return -1;
}
