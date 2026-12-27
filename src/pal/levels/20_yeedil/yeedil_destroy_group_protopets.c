#include "common.h"
#include "game/hero.h"

#include "structs/moby.h"
extern u16 *g_moby_group_lists_l20[];
extern Moby *g_moby_pool_start_l20[] __attribute__((sda));
extern int g_moby_group_count_l20 __attribute__((sda));
extern void SetDeathBits_pal(void *, int, int);

/* For every entity of the object's group (the id list g_moby_group_lists_l20[self[0x21]], ids masked
   with 0x7FFF, 0x100-byte records at g_moby_pool_start_l20) of class 0xB69 whose state byte is neither
   0xFE nor 0xFD, calls SetDeathBits_pal(e, 0, 1) and protopet_end_action(e, 0).
   Own -G8 unit: g_moby_group_count_l20 is read through $gp.  The list walk is the usual group macro;
   its doubled p test leaves the exit test at the bottom, so retail's `b test` entry and the
   %hi copy in its delay slot come out (see group_update_effect_mobys).  The entity bank is an `sda`
   array of unknown size, which gives retail's absolute lui/lw load in this -G8 unit. */
void yeedil_destroy_group_protopets_pal(Moby *self) {
    u16 *entry;
    Moby *member;

    if (self->group == MOBY_NO_GROUP)
        return;
    for (entry = g_moby_group_lists_l20[self->group];
         self->group != MOBY_NO_GROUP && self->group <= g_moby_group_count_l20 && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_group_lists_l20[self->group]);
         entry++) {
        member = &g_moby_pool_start_l20[0][*entry & 0x7FFF];
        if (member == 0)
            break;
        if (member->oclass == MOBY_CLASS_PROTOPET && member->state != MOBY_FREE && member->state != MOBY_DELETED) {
            SetDeathBits_pal(member, 0, 1);
            protopet_end_action(member, 0);
        }
    }
}
