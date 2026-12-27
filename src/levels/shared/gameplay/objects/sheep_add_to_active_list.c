#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
/* sheep_add_to_active_list in its own unit (default flags): it registers arg in the
   first free one of the 16 slots at 0x001B2C30 or, when sheep_is_active_list_full says
   the table is busy, evicts a random slot (both release hooks see it) and puts
   arg there. The plain indexed loop is what gives retail its second walking
   pointer and the copy in the beqz delay slot. */
extern int *g_sheep_active_list_l00[] MACRO_ADDR;
extern int sheep_is_active_list_full(void);
extern void moby_release_slot_by_id(int *v);

/* Adds a sheep to the list of 16 active sheep. If the list is full, a random old sheep is removed to make room. */
void sheep_add_to_active_list(int *arg)
{
    if (sheep_is_active_list_full() == 0) {
        int i;
        for (i = 0; i < 16; i++) {
            if (g_sheep_active_list_l00[i] == 0) {
                g_sheep_active_list_l00[i] = arg;
                return;
            }
        }
    } else {
        int **slot = &g_sheep_active_list_l00[math_random_int_below(16)];
        explosion_effect_update(*slot);
        moby_release_slot_by_id(*slot);
        *slot = arg;
    }
}
