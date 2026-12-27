#include "common.h"
#include "game/moby.h"
#include "game/audio.h"

#include "pvars/aranos_linked_pair.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern void part_spawn_masked_debris_pal(char *, int, void *, unsigned char, float, float, float, float);

/* Waits for either of two linked mobys to be removed, then plays a sound and effect and marks itself spawned (PAL). */
void linked_pair_watcher_update_pal(Moby *obj) {
    AranosLinkedPairVars *child;
    Moby *table;
    unsigned int value;
    union { VecQuad q; float f[4]; } effect_params;

    child = obj->pvars;
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (child->first_moby > 0 && child->second_moby > 0) {
            table = &g_moby_pool_start_l00[child->first_moby];
            if (table == 0 || (value = table->state) == MOBY_FREE || value == 0xFD) {
                moby_set_state(obj, 2, -1);
            } else {
                table = &g_moby_pool_start_l00[child->second_moby];
                if (table == 0 || (value = table->state) == MOBY_FREE || value == 0xFD) moby_set_state(obj, 2, -1);
            }
        }
        return;
    case 2:
        effect_params.q = 0;
        effect_params.f[1] = 0.120000005f;
        part_spawn_masked_debris_pal(obj, 1, &effect_params, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        return;
    default:
        return;
    }
}
