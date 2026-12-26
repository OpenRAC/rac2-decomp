#include "common.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"

typedef struct {
    u8 pad[0x34];
    s32 class_slots[3];
} LoadOwners;

extern DiscTable g_disc_table;
extern LoadOwners g_load_slots;
extern s32 g_load_slot_index __attribute__((sda));
extern s32 g_load_slot_record[] __attribute__((sda));
extern s32 load_start_disc_read_with_callback();
extern void load_continue_stream();

/* Starts loading entry `entry_index` of the disc table into `dest` if no load is in progress,
   recording the entry, the class cache slot `owner` (negative for none) and the destination. An
   entry with a second part has that read first, with a callback that goes on to the rest, unless
   `first_part_only` is set. Returns the result of the disc read, or 0 when the entry is empty or
   a load is already running. */
s32 load_start_disc_entry(s32 entry_index, s32 owner, s32 dest, s32 first_part_only) {
    s32 loading_entry;
    if (g_disc_table.held_items[entry_index].model.size != 0) {
        loading_entry = g_load_slot_index;
        if (loading_entry == -1) {
            g_load_slot_index = entry_index;
            g_load_slot_record[0] = owner;
            g_load_slot_record[1] = dest;
            if (owner >= 0) {
                g_load_slots.class_slots[owner] = loading_entry;
            }
            if (g_disc_table.held_items[entry_index].sound.size != 0 && first_part_only == 0) {
                return load_start_disc_read_with_callback(dest, g_disc_table.held_items[entry_index].sound.sector + g_disc_table.held_base, g_disc_table.held_items[entry_index].sound.size, load_continue_stream, &g_load_slot_index);
            }
            return load_start_disc_read_with_callback(dest, g_disc_table.held_items[entry_index].model.sector + g_disc_table.held_base, g_disc_table.held_items[entry_index].model.size, load_release_class_cache_slot, &g_load_slot_index);
        }
        return 0;
    }
    return 0;
}
