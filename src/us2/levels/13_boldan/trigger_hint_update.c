#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggerHintVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} TriggerHintVars;

extern u8 g_progress_statistics[];
extern u8 g_game_flag_table[];
extern u32 g_frame_counter[] __attribute__((sda));
extern u8 g_item_enabled_flags[] __attribute__((sda));
extern s32 g_scene_trigger_flag[] __attribute__((sda));
extern s32 g_hint_index;
extern s32 IsPointInCuboid(void *a0, s32 a1);
extern int snd_play_from_global_bank(s32 a0, s32 a1, s32 a2);
extern void value_set_entry_by_index_us2(s32 a0, s32 a1);
extern int subtitle_request_voice_line_us2(s32 a0, s32 a1);

/* Watches the player entering two trigger boxes and, on the second, unlocks a story event with a sound. Also plays a one-time hint when the player enters the main box. (USA v2.00) */
void trigger_hint_update_us2(Moby *self)
{
    TriggerHintVars *state = self->pvars;
    s16 phase;
    Hero *hero;
    u8 *timers;
    u8 *counters;

    if (self->state == 0) {
        self->update_dist = 0xFF;
        state->unk_0C = 0;
        self->state = 1;
    }
    if (self->state != 1)
        return;
    phase = state->unk_0E;
    switch (phase) {
    case 0:
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index_04) != 0 && g_hero.state.control_mode == HERO_MODE_GRIND)
            state->unk_0E = 1;
        break;
    case 1:
        hero = &g_hero;
        if (hero->state.current == HERO_STATE_GRIND_HURT) {
            state->unk_0E = 0;
        } else if (IsPointInCuboid(&hero->motion, state->cuboid_index_08) != 0 && g_item_enabled_flags[ITEM_HYDRO_PACK] == 0) {
            g_item_enabled_flags[ITEM_HYDRO_PACK] = 1;
            snd_play_from_global_bank(1, 0, 0);
            value_set_entry_by_index_us2(0x1233, -1);
            g_scene_trigger_flag[0] = 1;
        }
        break;
    }
    if (IsPointInCuboid(&g_hero.motion, *(s32 *)state) == 0)
        return;
    timers = g_progress_statistics;
    if (*(u16 *)(timers + 0x1BC) != 0 && !(g_frame_counter[0] - *(u32 *)(timers + 0x1C0) > 0x69780))
        return;
    counters = g_game_flag_table;
    if (counters[0x7E] < 2 && state->unk_0C == 0) {
        if (g_hint_index >= 0)
            subtitle_request_voice_line_us2(0x9E3, 0x3A);
        counters[0x7E] = counters[0x7E] + 1;
        state->unk_0C = 1;
    }
}

