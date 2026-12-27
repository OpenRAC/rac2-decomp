#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/system.h"
#include "game/weapons.h"
#include "structs/moby.h"
extern unsigned int g_fade_timer;
extern int g_fade_level[] __attribute__((sda));

extern int g_turret_target_moby_l00 __attribute__((sda));
extern unsigned char g_object_slot_table_l00[];
extern int g_owner_key_table[][4];
extern int g_effect_slot_table_l00[][8];
extern int g_known_id_list[];
extern int g_moby_pool_entries[];
extern void *g_object_table_ptrs[] __attribute__((sda));

/* Clears the level's object tables, runs each part's setup function and creates the first object. */
void level_init_object_tables(void)
{
    unsigned char *record;
    int i;
    int empty;
    union { int q __attribute__((mode(TI))); float f[4]; } spawn_position;
    Moby *new_object;
    g_turret_target_moby_l00 = 0;
    record = g_object_slot_table_l00;
    do {
        record[1] = 0;
        *(int *)(record + 0x40) = 0;
        record += 0x50;
    } while ((int)record < (int)(g_object_slot_table_l00 + 0x1400));
    for (i = 31; i >= 0; i--) g_owner_key_table[i][1] = 0;
    for (i = 127; i >= 0; i--) g_effect_slot_table_l00[i][7] = 0;
    empty = -1;
    for (i = 63; i >= 0; i--) g_known_id_list[i] = empty;
    g_known_id_list[64] = 0;
    g_moby_pool_entries[256] = 0;
    effect_clear_slot_tables();
    trail_effect_clear_pointer();
    part_clear_spark_records();
    effect_clear_four_word_table();
    blast_clear_saved_pointer();
    synthenoid_clear_slots();
    blast_clear_moby();
    lightning_burst_clear_active_flag();
    state_reset_records();
    state_reset_words();
    InitHealthDrainSlots();
    shot_init_tables();
    spawn_position.q = 0;
    spawn_position.f[0] = 5.0f;
    spawn_position.f[3] = 1.0f;
    spawn_position.f[1] = 5.0f;
    spawn_position.f[2] = 5.0f;
    new_object = moby_place_fixed_id_object(&spawn_position);
    g_object_table_ptrs[0] = new_object;
    new_object->collision = 0;
    new_object->flags |= MOBY_NO_UPDATE;
    g_fade_level[0] = 0;
    g_fade_timer = 0;
    CollectClass135FObjects();
}
