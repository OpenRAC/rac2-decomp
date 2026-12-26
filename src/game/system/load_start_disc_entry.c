#include "common.h"
#include "game/gameplay.h"
/* Carried from rac3-decomp (src/boot_elf/text/39AC98.c, func_0039AC98) with rac2's
   offsets; the source's volatile stores are plain here. Starts loading entry A0 of the
   table in g_copy_setup_data when the load slot (g_load_slot_index) is free: records the entry, A1 and
   A2 in the slot, and asks load_start_disc_read_with_callback for the entry's second part (with load_continue_stream
   as the callback) when it has one and A3 is 0, else for its first part (load_release_class_cache_slot).
   0 when the entry is empty or the slot busy. */


typedef struct {
    s32 f0;
    s32 sector;
    s32 sector_count;
    s32 second_sector;
    s32 second_sector_count;
} LoadEntry;

typedef struct {
    u8 pad[0x4B3C];
    s32 base;
    LoadEntry el[0x30];
} LoadTable;

typedef struct {
    u8 pad[0x34];
    s32 class_slots[3];
} LoadOwners;

extern LoadTable g_copy_setup_data;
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
    if (g_copy_setup_data.el[entry_index].sector_count != 0) {
        loading_entry = g_load_slot_index;
        if (loading_entry == -1) {
            g_load_slot_index = entry_index;
            g_load_slot_record[0] = owner;
            g_load_slot_record[1] = dest;
            if (owner >= 0) {
                g_load_slots.class_slots[owner] = loading_entry;
            }
            if (g_copy_setup_data.el[entry_index].second_sector_count != 0 && first_part_only == 0) {
                return load_start_disc_read_with_callback(dest, g_copy_setup_data.el[entry_index].second_sector + g_copy_setup_data.base, g_copy_setup_data.el[entry_index].second_sector_count, load_continue_stream, &g_load_slot_index);
            }
            return load_start_disc_read_with_callback(dest, g_copy_setup_data.el[entry_index].sector + g_copy_setup_data.base, g_copy_setup_data.el[entry_index].sector_count, load_release_class_cache_slot, &g_load_slot_index);
        }
        return 0;
    }
    return 0;
}
