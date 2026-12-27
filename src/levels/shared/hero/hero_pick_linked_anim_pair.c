#include "names.h"
/* hero_pick_linked_anim_pair in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections). */
#include "common.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"

extern int hero_slot_item_id(int index);

typedef struct {
    short key;
    unsigned char a;
    unsigned char b;
} HeroPickLinkedEntry;

extern HeroPickLinkedEntry g_linked_anim_pair_table_b __attribute__((sda));
extern HeroPickLinkedEntry g_linked_anim_pair_table_a __attribute__((sda));
extern HeroPickLinkedEntry g_linked_anim_pair_table_c __attribute__((sda));


/* Looks up the animation pair for a sequence in the table for the current mode and picks one match at random. Returns 1 when one was found. */
int hero_pick_linked_anim_pair(int seq, int *outA, int *outB)
{
    int matches[20];
    HeroPickLinkedEntry *table;
    int count = 0;
    int idx;
    int key;

    key = math_return_argument_l00(seq);
    if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
        table = &g_linked_anim_pair_table_b;
    } else if (hero_slot_item_id(3) == ITEM_THRUSTER_PACK) {
        table = &g_linked_anim_pair_table_a;
    } else if ((hero_slot_item_id(3) ^ 4) != 0) {
        table = 0;
    } else {
        table = &g_linked_anim_pair_table_c;
    }
    if (table != 0) {
        for (idx = 0; table[idx].key != -1; idx++) {
            if (key == table[idx].key) {
                matches[count] = idx;
                count++;
            }
        }
    }
    idx = count - 1;
    if (count != 0) {
        int pick = math_random_int_range(0, idx);
        *outA = table[matches[pick]].a;
        *outB = table[matches[pick]].b;
        return 1;
    }
    *outA = 1;
    return 0;
}
