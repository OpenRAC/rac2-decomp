#include "common.h"
#include "globals/effect_params_entry.h"
#include "game/gameplay.h"
#include "globals/health_drain_slots.h"


extern HealthDrainSlots g_health_l00_drain_slots[30];
extern EffectParamsEntry g_effect_params_table_l00[];
extern unsigned char *g_health_drain_moby __attribute__((sda));
extern char g_effect_data_block_a[8] __attribute__((sda));
extern char g_effect_data_block_b[8] __attribute__((sda));
extern char g_effect_data_block_c[8] __attribute__((sda));
extern char *g_reset_ptr_a;
extern char *g_reset_ptr_b;
extern char *g_reset_ptr_c;
extern short g_reset_short_param;
extern int g_reset_int_param;
extern float g_reset_decay_factor;

/* Empties the effect slots, calls health_drain_slots_create and installs the two banks of per-kind tuning,
   the kinds grouped alike in both banks. entry's initializer is overwritten before it is read. */
void InitHealthDrainSlots(void)
{
    int i;
    EffectParamsEntry *entry = g_effect_params_table_l00;
    EffectParamsEntry *table;

    for (i = 0; i < 30; i++)
        g_health_l00_drain_slots[i].object = 0;
    g_health_drain_moby = 0;
    health_drain_slots_create(0);
    g_reset_short_param = 3;
    g_reset_int_param = 30;
    g_reset_decay_factor = 0.96f;
    g_reset_ptr_a = g_effect_data_block_a;
    g_reset_ptr_b = g_effect_data_block_b;
    g_reset_ptr_c = g_effect_data_block_c;
    entry = g_effect_params_table_l00;
    for (i = 0; i < 119; i++) {
        entry->scale = 0.0f;
        entry->ticks = 0;
        entry[119].scale = 0.0f;
        entry[119].ticks = 0;
        entry++;
    }
    table = g_effect_params_table_l00;
    table[0x2A].scale = 1.0f; table[0x2A].ticks = 5;
    table[0x47].scale = 1.0f; table[0x47].ticks = 5;
    table[0x16].scale = 1.0f; table[0x16].ticks = 3;
    table[0x41].scale = 1.0f; table[0x41].ticks = 3;
    table[0x1A].scale = 1.0f; table[0x1A].ticks = 3;
    table[0x44].scale = 1.0f; table[0x44].ticks = 3;
    table[0x1D].scale = 2.0f; table[0x1D].ticks = 4;
    table[0x3F].scale = 2.0f; table[0x3F].ticks = 4;
    table[0x25].scale = 2.0f; table[0x25].ticks = 4;
    table[0x4C].scale = 2.0f; table[0x4C].ticks = 4;
    table[0x1B].scale = 2.0f; table[0x1B].ticks = 4;
    table[0x45].scale = 2.0f; table[0x45].ticks = 4;
    table[0x1C].scale = 2.0f; table[0x1C].ticks = 4;
    table[0x3E].scale = 2.0f; table[0x3E].ticks = 4;
    table[0x20].scale = 2.0f; table[0x20].ticks = 4;
    table[0x4E].scale = 2.0f; table[0x4E].ticks = 4;
    table[0x19].scale = 2.0f; table[0x19].ticks = 4;
    table[0x46].scale = 2.0f; table[0x46].ticks = 4;
    table[0x2A + 119].scale = 9.0f; table[0x2A + 119].ticks = 8;
    table[0x47 + 119].scale = 9.0f; table[0x47 + 119].ticks = 8;
    table[0x16 + 119].scale = 3.0f; table[0x16 + 119].ticks = 4;
    table[0x41 + 119].scale = 3.0f; table[0x41 + 119].ticks = 4;
    table[0x1A + 119].scale = 3.0f; table[0x1A + 119].ticks = 4;
    table[0x44 + 119].scale = 3.0f; table[0x44 + 119].ticks = 4;
    table[0x1D + 119].scale = 3.0f; table[0x1D + 119].ticks = 6;
    table[0x3F + 119].scale = 3.0f; table[0x3F + 119].ticks = 6;
    table[0x25 + 119].scale = 3.0f; table[0x25 + 119].ticks = 6;
    table[0x4C + 119].scale = 3.0f; table[0x4C + 119].ticks = 6;
    table[0x1B + 119].scale = 2.0f; table[0x1B + 119].ticks = 5;
    table[0x45 + 119].scale = 2.0f; table[0x45 + 119].ticks = 5;
    table[0x1C + 119].scale = 5.0f; table[0x1C + 119].ticks = 4;
    table[0x3E + 119].scale = 5.0f; table[0x3E + 119].ticks = 4;
    table[0x20 + 119].scale = 5.0f; table[0x20 + 119].ticks = 4;
    table[0x4E + 119].scale = 5.0f; table[0x4E + 119].ticks = 4;
    table[0x19 + 119].scale = 3.0f; table[0x19 + 119].ticks = 4;
    table[0x46 + 119].scale = 3.0f; table[0x46 + 119].ticks = 4;
}
