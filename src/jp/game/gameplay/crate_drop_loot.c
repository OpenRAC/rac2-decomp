#include "common.h"
#include "pvars/crate_drop_loot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

extern void SetDeathBits_jp(struct Moby *moby, int flags, int);
extern char *SpawnWeaponAmmoPickup_jp(float *position, int weapon, int amount, int extra);

extern int g_nanotech_cooldown __attribute__((sda));

/* Selects the object's drop kind, emits the requested count, and resets its
 * halfword at +0xB4 before handing it to the state helper. */
void crate_drop_loot_jp(Moby *self)
{
    CrateDropLootVars *data = self->pvars;
    int item = data->unk_0C6 == 0;
    int n, i;

    if (self->oclass == MOBY_CLASS_NANOTECH_CRATE || self->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE)
        item = 0;
    if (item) {
        if (g_nanotech_cooldown >= 21)
            i = 0;
        else if (g_nanotech_cooldown >= 11)
            i = 1;
        else
            i = 2;
        SetDeathBits_jp(self, 256, math_random_int_below(2) + i);
    } else {
        if (self->oclass != MOBY_CLASS_NANOTECH_CRATE && self->oclass != MOBY_CLASS_PURPLE_NANOTECH_CRATE) {
            {
                int kind = data->unk_0CB;
                if (kind != 4) {
                    if (kind < 5)
                        goto none;
                    if (kind != 8) {
                        if (kind == 9)
                            goto kind9;
                        goto none;
                    }
                    item = 14;
                    goto selected;
                }
                item = 15;
                goto selected;
            kind9:
                item = 17;
                goto selected;
            none:
                item = -1;
            selected:
                ;
            }
            n = PickAmmoDropItem(self, &item);
            if (n > 0) {
                i = n;
                do {
                    SpawnWeaponAmmoPickup_jp(self->position, item, -1, 0);
                    --i;
                } while (i);
            }
        }
        if (self->bolts)
            self->bolts = 0;
        SetDeathBits_jp(self, 256, 0);
    }
}
