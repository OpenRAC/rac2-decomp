#include "common.h"
/* actor_group_has_active_non_tourist: own unit for -frac2-gcse-unsplit-edges. With the critical edge left whole,
 * gcse PRE leaves the group-index reload in the bnel delay slot (table-entry path only), as
 * retail has it; with help_prompt_update.c's plain flags the same C is 160 bytes.
 */
#include "structs/moby.h"

/* The entity bank: `sda` makes its load one macro instruction, which the assembler expands to
   retail's lui/lw pair on one register. */
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern unsigned short *g_moby_group_lists_l14[];

/* 1 when an entity of the object's group (the 0x7FFF-masked id list g_moby_group_lists_l14[group],
   last id flagged by bit 15) is active (state byte +0x20 not negative) and its class (+0xAA)
   is not 0xF91, else 0.  Only group 0xFF with no list returns 0 before the walk: retail
   walks the list of any other group without testing it for null. */
int actor_group_has_active_non_tourist(Moby *self)
{
    unsigned short *p;
    Moby *base;
    unsigned char *e;

    if (self->group == MOBY_NO_GROUP && g_moby_group_lists_l14[self->group] == 0)
        return 0;
    p = g_moby_group_lists_l14[self->group];
    base = g_moby_pool_start_l14;
    for (;;) {
        e = (unsigned char *)&base->bsphere[((*p & 0x7FFF)) * 64];
        if ((signed char)e[0x20] >= 0 && *(short *)(e + 0xAA) != MOBY_CLASS_SPACE_TOURIST_2)
            return 1;
        if ((short)*p < 0)
            break;
        p++;
    }
    return 0;
}
