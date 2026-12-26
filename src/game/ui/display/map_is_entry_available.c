#include "common.h"
#include "structs/disc_table.h"
/* Functions of load_start_disc_entry_by_id.c that retail built without the first scheduling pass.

   Without it the two halves of the table's address stay ahead of the masked
   index when local-alloc ranks its quantities, so the index gets $v0 and the
   address $v1. */

extern DiscTable g_disc_table_bytes;

/* Whether the 28-entry slot table selected by flag 0x100 has a positive value at the low byte's index. */
int map_is_entry_available(int map_id)
{
    if ((map_id & 0x100) == 0) {
        map_id = g_disc_table_bytes.full_maps[map_id & 0xFF].size;
        return map_id > 0;
    }
    map_id = g_disc_table_bytes.maps[map_id & 0xFF].size;
    return map_id > 0;
}
