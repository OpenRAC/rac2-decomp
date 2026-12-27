#include "common.h"
#include "structs/level_chunks.h"
#include "enums/level.h"
#include "globals/map_coefficient_table2.h"

/* map_get_coefficients needs the small-data profile: it materialises the address of
   the pair of 16-byte records through $gp.  Its other globals stay absolute. */

extern int g_current_map_index;

extern LevelChunks g_level_chunks __attribute__((nosda));

extern int g_map_coefficient_table __attribute__((sda));

extern MapCoefficientTable2 g_map_coefficient_table_2[];

/* Returns the map scaling values for a level; on level 20 it picks one of two special sets. */
float *map_get_coefficients(int levelIndex)
{
    if (g_current_map_index == LEVEL_YEEDIL) {
        int value = g_level_chunks.current;

        return (int)((char *)&g_map_coefficient_table + (value % 2) * 16);
    }
    return (int)&g_map_coefficient_table_2[levelIndex];
}
