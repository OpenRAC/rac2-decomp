#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"

/* The bound of the object bank, read through $gp in the third test's delay slot. */
extern u32 g_moby_pool_end_l20 __attribute__((sda));

/* The same bound, read absolutely (the retail materialises it with lui/lw). */
extern u32 D_L20_001B2FA0_abs __attribute__((nosda));

/* The first object of the bank. */
extern u32 D_L20_001B2F9C_abs __attribute__((nosda));

/* Walks through every object in the level and turns off the ones from four particular classes. */
void yeedil_boss_disable_hazards(void) {
    u8 *base = (u8 *)D_L20_001B2F9C_abs;
    u32 bound;

    if (D_L20_001B2FA0_abs < (u32)base) {
        return;
    }
    if (((Moby *)base)->state == 0xFF) {
        return;
    }
    for (;;) {
        u16 id = (u16)((Moby *)base)->oclass;

        if ((u16)(id - 0x1233 /* moby classes 4659, 4660 */) >= 2 && (s16)id != 0x1231) {
            if ((s16)id != 0x1232 /* moby class 4658 */) {
                bound = g_moby_pool_end_l20;
                goto next;
            }
        }
        base[0x31] = 0;
        ((Moby *)base)->flags |= MOBY_HIDDEN;
        bound = D_L20_001B2FA0_abs;
    next:
        base += 0x100;
        if (bound < (u32)base) {
            return;
        }
        if (((Moby *)base)->state != 0xFF) {
            continue;
        }
        return;
    }
}
