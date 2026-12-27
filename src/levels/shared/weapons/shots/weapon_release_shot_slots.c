#include "common.h"
#include "game/moby.h"
typedef struct WeaponReleaseShotObject {
    char pad0[8];
    int f8;
    int fC;
} WeaponReleaseShotObject;


/* Cleans up the 25 shot slots of the weapon when it is unloaded. */
void weapon_release_shot_slots(WeaponReleaseShotObject *weapon)
{
    char *base = (char *)weapon + 0x20;
    char *slots = base + weapon->f8;
    int *flags = (int *)(base + weapon->fC);
    int i;

    for (i = 0; i < 25; i++) {
        if (flags[i] != 0)
            moby_trail_end(slots + i * 0x150);
    }
}
