#include "common.h"
#include "structs/weapon_row.h"

extern int g_level_flag_a;

extern int g_level_flag_a_set;

extern int g_level_flag_a_clear;

/* Gets a stored flag value. */
int level_get_flag_a(void)
{
    return g_level_flag_a;
}

/* Turns a flag on. */
void level_set_flag_a_true(void)
{
    g_level_flag_a_set = 1;
}

/* Turns a flag off. */
void level_clear_flag_a(void)
{
    g_level_flag_a_clear = 0;
}


extern WeaponRow g_item_record_table_l00[];

/* One byte of the resident table, scaled by 0xE0 into the level's own table. */
char *level_get_table_entry_address(int index)
{
    return (int)&g_item_record_table_l00[g_item_slot_to_record[index]].is_weapon;
}
