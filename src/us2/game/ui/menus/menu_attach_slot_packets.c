#include "common.h"
#include "structs/ui_us2.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"


/* Qwen draft (branch qwen/autonomy, 56f9a59b), checked by tools/check.py */
void text_panel_update_mode(int);

/* Qwen draft (branch qwen/autonomy, 576906e6), checked by tools/check.py */
void text_panel_draw_scaled(int);


/* The retail caller passes an owner to both setup helpers; these bodies use resident state. */
/* The two "slot" sub-objects of a level object: each holds an index into the
   entry table, and the entry gives the packet the slot writes to. */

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


/* Links two menu slots to their picture data so they can be drawn. */
void menu_attach_slot_packets_us2(char *menu)
{
    char *slots_address = menu + 0xC00;
    Moby *slots = (Moby *)slots_address;

    stub_empty_16(slots_address, 0);
    MobyAnimAdvance(slots_address);
    if (slots->seq != 0xFF) {
        EntryTable *table = slots->pclass;
        Entry *entry = table->f48[slots->seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->frame], (long long)menu, table->f08);
        slots->cur_frame_data = menu;
    }
    if (slots->next_seq != 0xFF) {
        EntryTable *table = slots->pclass;
        Entry *entry = table->f48[slots->next_seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->next_frame], (long long)(menu + 0x600), table->f08);
        slots->next_frame_data = menu + 0x600;
    }
    refresh_moby_spatial_bounds(slots_address);
}

extern char *g_movie_player_state[] __attribute__((sda));


extern char *g_movie_player_state[] __attribute__((sda));


/* A19-sda-scalar-store-16 freshly exact-verified under family reservation */
