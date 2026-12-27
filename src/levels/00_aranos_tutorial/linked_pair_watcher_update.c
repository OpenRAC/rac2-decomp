#include "common.h"
#include "units.h"
#include "pvars/aranos_linked_pair.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/audio.h"

extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern void part_spawn_masked_debris(char *, int, void *, float, float, float, float, unsigned char);

/* Waits until the two linked objects are gone, then plays a spark effect and removes itself. */
void linked_pair_watcher_update(Moby *obj) {
    AranosLinkedPairVars *child;
    Moby *table;
    unsigned int value;
    union { VecQuad q; float f[4]; } words;

    child = obj->pvars;
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (child->first_moby > 0 && child->second_moby > 0) {
            table = &g_moby_pool_start_l00[child->first_moby];
            if (table == 0 || (value = table->state) == 0xFE || value == 0xFD) {
                moby_set_state(obj, 2, -1);
            } else {
                table = &g_moby_pool_start_l00[child->second_moby];
                if (table == 0 || (value = table->state) == 0xFE || value == 0xFD) moby_set_state(obj, 2, -1);
            }
        }
        return;
    case 2:
        words.q = 0;
        words.f[1] = PER_SEC(6);
        part_spawn_masked_debris(obj, 1, &words, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        return;
    default:
        return;
    }
}
