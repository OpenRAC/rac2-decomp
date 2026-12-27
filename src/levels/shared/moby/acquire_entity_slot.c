#include "common.h"
#include "structs/moby.h"

/* The two slots the level's resident records live in, and the counter that
   says which of them is the current one. */
typedef struct AcquireEntitySlotSlot2 {
    void (*callback)(struct AcquireEntitySlotSlot2 *);
    int id;
    char pad[0xA430 - 8];
} AcquireEntitySlotSlot2;

extern AcquireEntitySlotSlot2 g_effect_record_table_2_l00[];
extern int g_double_buffer_index[] __attribute__((sda));

/* Finds or frees one of the two slots for this entity and returns its number; tells the caller if the slot was already its own. */
int AcquireEntitySlot(Moby *entity, void (*callback)(AcquireEntitySlotSlot2 *), int *out) {
    int tries, g, id, last;
    AcquireEntitySlotSlot2 *rec;

    for (tries = 0; tries < 2; tries++) {
        g = g_double_buffer_index[0];
        id = g_effect_record_table_2_l00[g].id;
        if (id == -1 || id == entity->oclass) {
            *out = id != -1;
            g_effect_record_table_2_l00[g].id = entity->oclass;
            g_effect_record_table_2_l00[g].callback = callback;
            g_double_buffer_index[0] = (g_double_buffer_index[0] + 1) % 2;
            return g;
        }
        g_double_buffer_index[0] = (g + 1) % 2;
    }
    rec = &g_effect_record_table_2_l00[g_double_buffer_index[0]];
    if (rec->callback != 0)
        rec->callback(rec);
    last = g_double_buffer_index[0];
    *out = 0;
    g_effect_record_table_2_l00[last].id = entity->oclass;
    g_effect_record_table_2_l00[last].callback = callback;
    g_double_buffer_index[0] = (g_double_buffer_index[0] + 1) % 2;
    return last;
}
