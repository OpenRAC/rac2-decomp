#include "include_asm.h"


#include "common.h"
#include "pvars/charging_weapon.h"
#include "structs/moby.h"
extern void func_002E6EF8(void (*f)(char *), char *arg);

/* shared native body of family af5b3bc3a678ed5c */
/* Sets the starting values of a new object the first time it runs. (PAL: 50 Hz values) */
void moby_init_first_frame_pal(char *object)
{
    Moby *o = object;
    ChargingWeaponVars *vars = o->pvars;

    if (o->state)
        return;

    vars->timer_08 = 53;
    vars->timer_10 = 42;
    vars->cooldown = 0;
    vars->unk_0C = -1;
    vars->is_charging = 0;
    o->state = 1;
    vars->rumble = -1;

    o->scale = *(float *)((int)((u8 *)o->pclass) + 36) * 0.8f;
}

