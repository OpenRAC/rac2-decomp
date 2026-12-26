#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"


extern u32 func_31CFF8(void *a, void *b, u32 c);
extern u8 *g_moby_record_base __attribute__((sda));
extern u8 *g_entity_id_lists[];
extern s32 moby_handle_request_slot_state(s32);
extern u8 g_status_flag_b[0x40] __attribute__((sda));
extern s32 g_object_group_count[] __attribute__((sda));
typedef struct {
    u8 pad00[0x24];
    s32 key;
    s32 unk28;
    u8 pad2C[0x3C];
    s32 active;
} L03VoiceState;
extern MusicStreamState g_music_state;

/* Picks the free voice slot the entity asks for, unless the engine is busy
   or already holds that slot. */
void endako_boss_start_voice_line_pal(Moby *entity, s32 line) {
    MusicStreamState *st = &g_music_state;
    s32 line_index = line;
    EndakoBossVars *state = entity->pvars;
    u8 *slot;
    s32 *row;
    u32 voice_word;

    if (st->secondary.handle != 0) return;
    if (st->queued_secondary_track != -1) return;
    if (line_index == state->slot_index) return;
    slot = (u8 *)state + line_index;
    row = (s32 *)((u8 *)state + line_index * 4);
    voice_word = *(u32 *)((u8 *)row + 0x3D0);
    st->queued_volume = 0;
    st->queued_secondary_track = (voice_word & 0x3FFF) + 0x7D0;
    *(u8 *)(slot + 0x410) = 1;
    state->unk_408 = 0x1F4;
    state->slot_index = line_index;
}

