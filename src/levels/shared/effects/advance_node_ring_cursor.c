#include "common.h"
#include "globals/effect_path_node_entry.h"
extern EffectPathNodeEntry g_effect_path_node_table[];
extern unsigned char g_trail_slot_head __attribute__((sda));
extern unsigned char g_trail_slot_tail __attribute__((sda));
/* Moves the trail ring's oldest-slot index forward to the next used node, stopping at the
   insertion index. Does nothing when the ring is empty. */
void AdvanceNodeRingCursor(void)
{
    if (g_trail_slot_tail != g_trail_slot_head) {
        g_trail_slot_tail++;
        while (g_effect_path_node_table[g_trail_slot_tail].used == 0 &&
               g_trail_slot_tail != g_trail_slot_head) {
            g_trail_slot_tail++;
        }
    }
}
