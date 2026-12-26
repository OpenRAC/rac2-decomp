#include "common.h"
#include "game/gameplay.h"
#include "enums/level.h"

extern int g_current_map_index __attribute__((sda));

/* Picks a number based on the current level (9 or 18 for two levels, else 0) and passes it on. */
void level_set_dependent_value(void)
{
    int value = 0;
    switch (g_current_map_index) {
    case LEVEL_DOBBO_ORBIT: value = 9; break;
    case LEVEL_DAMOSEL_ORBIT: value = 18; break;
    }
    data_set_small_value_and_refresh(value, 1);
}
