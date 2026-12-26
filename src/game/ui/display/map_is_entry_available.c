#include "common.h"
/* Functions of load_start_disc_entry_by_id.c that retail built without the first scheduling pass.

   Without it the two halves of the table's address stay ahead of the masked
   index when local-alloc ranks its quantities, so the index gets $v0 and the
   address $v1. */

extern char g_copy_setup_data_bytes[];

typedef struct {
    int unk0;
    int unk4;
} TableSlot;

typedef struct {
    char reserved[0x14F0];
    TableSlot set[28];
    TableSlot clear[28];
} TableBlock;

/* Whether the 28-entry slot table selected by flag 0x100 has a positive value at the low byte's index. */
int map_is_entry_available(int map_id)
{
    if ((map_id & 0x100) == 0) {
        map_id = ((TableBlock *)g_copy_setup_data_bytes)->clear[map_id & 0xFF].unk4;
        return map_id > 0;
    }
    map_id = ((TableBlock *)g_copy_setup_data_bytes)->set[map_id & 0xFF].unk4;
    return map_id > 0;
}
