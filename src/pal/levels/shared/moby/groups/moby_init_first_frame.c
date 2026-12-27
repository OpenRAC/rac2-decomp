#include "common.h"

#include "pvars/charging_weapon.h"
#include "structs/moby.h"

/* Sets the starting values of a new object the first time it runs. (PAL: 50 Hz values) */
void moby_init_first_frame_pal(char *object)
{
    Moby *o = object;
    ChargingWeaponVars *q = o->pvars;

    if (o->state)
        return;

    q->timer_08 = 53;
    q->timer_10 = 42;
    q->cooldown = 0;
    q->unk_0C = -1;
    q->is_charging = 0;
    o->state = 1;
    q->rumble = -1;

    o->scale = o->pclass->scale * 0.8f;
}
