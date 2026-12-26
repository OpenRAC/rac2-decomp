#include "common.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"

typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x3f];
    u32 *f48[8];
} EntryTable;
typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[2];
    u8 f13;
    u8 pad14[8];
    u32 f1c[8];
} Entry;
extern void func_PAL_002A0F68(char *);

/* Links two menu slots to their picture data so they can be drawn (PAL). */
void menu_attach_slot_packets_pal(char *menu)
{
    char *slot_base = menu + 0xC00;
    Moby *slot = (Moby *)slot_base;

    stub_empty_16(slot_base, 0);
    func_PAL_002A0F68(slot_base);
    if (slot->seq != 0xFF) {
        EntryTable *entry_table = slot->pclass;
        Entry *slot_entry = entry_table->f48[slot->seq];
        u32 *packet_dest = (u32 *)((char *)&slot_entry->f1c[slot_entry->f10] + slot_entry->f13 * 4);
        evaluate_moby_anim_pose(packet_dest, slot_entry->f1c[slot->frame], (long long)menu, entry_table->f08);
        slot->cur_frame_data = menu;
    }
    if (slot->next_seq != 0xFF) {
        EntryTable *entry_table = slot->pclass;
        Entry *slot_entry = entry_table->f48[slot->next_seq];
        u32 *packet_dest = (u32 *)((char *)&slot_entry->f1c[slot_entry->f10] + slot_entry->f13 * 4);
        evaluate_moby_anim_pose(packet_dest, slot_entry->f1c[slot->next_frame], (long long)(menu + 0x600), entry_table->f08);
        slot->next_frame_data = menu + 0x600;
    }
    refresh_moby_spatial_bounds(slot_base);
}
