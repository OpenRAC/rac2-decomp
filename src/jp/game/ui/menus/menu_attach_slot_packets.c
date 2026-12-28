#include "common.h"
#include "structs/ui_kr.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "structs/disc_table.h"
#include "structs/movie.h"
#include "game/system.h"
#include "game/text.h"
#include "structs/attach_slot_entry.h"

/* Links two menu slots to their picture data so they can be drawn. */
void menu_attach_slot_packets_jp(char *menu)
{
    char *slots_address = menu + 0xC00;
    Moby *slots = (Moby *)slots_address;

    stub_empty_16(slots_address, 0);
    MobyAnimAdvance(slots_address);
    if (slots->seq != 0xFF) {
        MobyClass *table = slots->pclass;
        MenuAttachSlotEntry *entry = table->seqs[slots->seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->frame], (long long)menu, table->joint_count);
        slots->cur_frame_data = menu;
    }
    if (slots->next_seq != 0xFF) {
        MobyClass *table = slots->pclass;
        MenuAttachSlotEntry *entry = table->seqs[slots->next_seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->next_frame], (long long)(menu + 0x600), table->joint_count);
        slots->next_frame_data = menu + 0x600;
    }
    refresh_moby_spatial_bounds(slots_address);
}

/* sendADPCM(_AudioDec *) */
extern s32 g_movie_audio_buffer __attribute__((section(".sdata")));
