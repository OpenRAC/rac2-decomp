#include "common.h"
#include "game/gameplay.h"
#include "enums/level.h"

extern int g_current_map_index __attribute__((sda));

/* Goes from an orbit down to its planet: Dobbo or Damosel. */
void level_leave_orbit(void)
{
    int value = 0;
    switch (g_current_map_index) {
    case LEVEL_DOBBO_ORBIT: value = 9; break;
    case LEVEL_DAMOSEL_ORBIT: value = 18; break;
    }
    level_leave_for(value, 1);
}
