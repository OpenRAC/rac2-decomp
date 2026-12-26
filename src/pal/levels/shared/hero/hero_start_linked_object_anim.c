#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void anim_start_blended(void *, int, int, int);

/* Routes the object the state word names to the mode the helper reports: the helper's value
   and the caller's index are handed over with the caller's float as an int, otherwise the
   object's own flag picks the fixed mode 7. Same two gates as its sibling below. */
void hero_start_linked_object_anim_pal(int anim_key, int blend_arg, float speed)
{
    Hero *base = &g_hero;
    int anim_id;

    if ((int)base->linked_moby == 0)
        return;
    if (*(int *)((char *)(u8 *)base + 0x2498) == 0)
        return;
    if (hero_lookup_anim_by_key(anim_key, &anim_id) != 0) {
        anim_start_blended(base->linked_moby, anim_id, blend_arg, (int)speed);
    } else if (base->linked_moby->next_seq != 0) {
        anim_start_blended(base->linked_moby, 0, 0, 6);
    }
}

