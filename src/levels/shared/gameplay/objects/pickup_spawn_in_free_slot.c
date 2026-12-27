#include "common.h"
#include "structs/vector.h"

extern char *SpawnLinkedScaledObject(char *, VecQuad *, s32, float);
extern char *linked_scaled_object_spawn_spin_shrink(char *, VecQuad *, s32, float);
extern char *linked_scaled_object_spawn_spinning_effect(char *, VecQuad *, s32, float);

/* The level's spawned-object rows (three kinds of 60 words), their counts and the total. */
extern s32 g_pickup_slot_table[3][60];
extern s32 g_pickup_counts[3] MACRO_ADDR;
extern s32 g_pickup_spawn_budget MACRO_ADDR;
extern float g_pickup_linked_object_scale __attribute__((sda));
extern float g_pickup_spin_shrink_scale __attribute__((sda));
extern float g_pickup_spinning_effect_scale __attribute__((sda));

/* Spawns an object of kind TYPE at POS in the first free slot of its row, counts it, and gives
 * it the position as it was on entry. Returns the slot index, or -1 when the row is full.
 * The level 22/23 copy of part_spawn_effect_in_free_slot, with a five-way switch. */
/* Creates a pickup of the given kind at a position, in the first free place of its row. Returns the place number or -1 when the row is full. */
s32 pickup_spawn_in_free_slot(char *obj, VecQuad *pos, s32 type, s32 spawn_arg)
{
    float saved[4] __attribute__((aligned(16)));
    char *slot;
    s32 i;

    do {
        *(VecQuad *)saved = *pos;
    } while (0);
    for (i = 0; i < 50; i++) {
        if (g_pickup_slot_table[type][i] == 0)
            break;
        if (i == 49) {
            i = -1;
            break;
        }
    }
    if (i != -1) {
        switch (type) {
        case 0:
            g_pickup_slot_table[type][i] = (s32)SpawnLinkedScaledObject(obj, pos, spawn_arg, g_pickup_linked_object_scale);
            break;
        case 1:
            g_pickup_slot_table[type][i] = (s32)linked_scaled_object_spawn_spin_shrink(obj, pos, spawn_arg, g_pickup_spin_shrink_scale);
            break;
        case 3:
            g_pickup_slot_table[type][i] = (s32)linked_scaled_object_spawn_spin_shrink(obj, pos, spawn_arg, g_pickup_spin_shrink_scale);
            break;
        case 2:
        case 4:
            g_pickup_slot_table[type][i] = (s32)linked_scaled_object_spawn_spinning_effect(obj, pos, spawn_arg, g_pickup_spinning_effect_scale);
            break;
        }
        slot = (char *)g_pickup_slot_table[type][i];
        if (slot != 0) {
            g_pickup_spawn_budget++;
            g_pickup_counts[type]++;
            vec_copy(slot + 0x10, saved);
        }
    }
    return i;
}
