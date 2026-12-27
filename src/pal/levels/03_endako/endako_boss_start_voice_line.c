#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "game/moby.h"

/* Picks the free voice slot the entity asks for, unless the engine is busy
   or already holds that slot. */
void endako_boss_start_voice_line_pal(Moby *entity, s32 requested) {
    s32 slotIndex = requested;
    EndakoBossVars *vars = entity->pvars;
    u8 *slot;
    s32 *row;
    u32 slotWord;

    if (g_music_state.secondary.handle != 0) return;
    if (g_music_state.queued_secondary_track != -1) return;
    if (slotIndex == vars->slot_index) return;
    slot = (u8 *)vars + slotIndex;
    row = (s32 *)((u8 *)vars + slotIndex * 4);
    slotWord = *(u32 *)((u8 *)row + 0x3D0);
    g_music_state.queued_volume = 0;
    g_music_state.queued_secondary_track = (slotWord & 0x3FFF) + 0x7D0;
    *(u8 *)(slot + 0x410) = 1;
    vars->voice_delay = 0x1F4;
    vars->slot_index = slotIndex;
}
