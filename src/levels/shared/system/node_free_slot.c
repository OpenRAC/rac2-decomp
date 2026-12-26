#include "common.h"
#include "globals/effect_path_node_entry.h"
extern EffectPathNodeEntry g_effect_path_node_table[];
extern u8 g_trail_slot_head __attribute__((sda));
extern u8 g_trail_slot_tail __attribute__((sda));

extern void AdvanceNodeRingCursor();

/* Frees trail node `idx`: every used node that linked to it has that link turned into a link to
   itself (meaning none). If it was the oldest node, the tail index moves on. */
void node_free_slot(int idx)
{
    u8 slot = idx;
    u8 cursor;
    int i;

    g_effect_path_node_table[slot].used = 0;
    for (cursor = g_trail_slot_tail; cursor != g_trail_slot_head; cursor++) {
        if (g_effect_path_node_table[cursor].used != 0) {
            for (i = 0; i < 8; i++) {
                if (g_effect_path_node_table[cursor].links[i] == slot)
                    g_effect_path_node_table[cursor].links[i] = cursor;
            }
        }
    }
    if (slot == g_trail_slot_tail)
        AdvanceNodeRingCursor();
}
