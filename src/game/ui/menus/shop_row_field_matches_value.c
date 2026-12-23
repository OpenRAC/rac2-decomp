#include "names.h"
/* func_002F7320: needs -frac2-keep-block-zero-copy (cse keeps `i = result`); see docs/build/compiler-notes.md. */
#include "common.h"

typedef struct {
    int key;
    int values[3];
} Row;

extern Row g_upgrade_unlock_map_table[];

/* Looks up a row by its key in a table of up to 56 rows and says if one of its three values equals the given value. Returns 1 for a match, else 0. */
int shop_row_field_matches_value(int value, int key, int field)
{
    int result = 0;
    int i = result;

    while (g_upgrade_unlock_map_table[i].key != 0 && i < 56 && key != g_upgrade_unlock_map_table[i].key)
        i++;
    if (g_upgrade_unlock_map_table[i].key != 0)
        result = value == g_upgrade_unlock_map_table[i].values[field];
    return result;
}
