#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/animation.h"


/* Routes the object the state word names to the mode the helper reports: the helper's value
   and the caller's index are handed over with the caller's float as an int, otherwise the
   object's own flag picks the fixed mode 7. Same two gates as its sibling below. */
void hero_start_linked_object_anim_pal(int seq, int frame, float speed)
{
    int animId;

    if ((int)g_hero.linked_moby == 0)
        return;
    if (((int)g_hero.linked_anims) == 0)
        return;
    if (hero_lookup_anim_by_key(seq, &animId) != 0) {
        anim_start_blended(g_hero.linked_moby, animId, frame, (int)speed);
    } else if (g_hero.linked_moby->next_seq != 0) {
        anim_start_blended(g_hero.linked_moby, 0, 0, 6);
    }
}
