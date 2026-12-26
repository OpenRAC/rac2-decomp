#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateJobaSubtitleTriggersVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 area_04;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ s32 area_0C;
    /* 0x10 */ s32 timer_10;
} UpdateJobaSubtitleTriggersVars;

extern void TriggerSubtitleInCuboid(s32, s32, s32, s32, s32);
extern s32 IsPointInCuboid(void *, s32);
extern s32 fast_dec_word_timer(void *);
extern s32 subtitle_request_voice_line(s32, s32);
extern u16 g_level_id_word NOT_SDA;
extern u16 g_level_flag_word NOT_SDA;
extern u16 g_arena_flag_word NOT_SDA;
extern s32 g_arena_progress_level __attribute__((sda));
/* g_inventoryOwned: 0x38 item ownership flags (public USA v2 symbol map). */
extern u8 g_inventory_have_flags[0x38] __attribute__((sda));
extern s32 g_arena_l11_active_flag[] __attribute__((sda));

/* Queues Joba subtitles when inventory and cuboid gates permit, with retry timers. */
void UpdateJobaSubtitleTriggers(Moby *object) {
    UpdateJobaSubtitleTriggersVars *state = object->pvars;

    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0xFF;
        state->timer_08 = 0x1A4;
        state->timer_10 = 0x12C;
    }
    if (object->state != 1) {
        return;
    }
    if (g_inventory_have_flags[0]) {
        TriggerSubtitleInCuboid(0x9FF, 0x56, 3, state->area_04, -1);
    }
    if (g_arena_l11_active_flag[0] != 0 && g_arena_progress_level >= 3) {
        g_level_id_word = 0xFFFF;
    }
    if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
        if (fast_dec_word_timer((u8 *)state + 0x8) != 0) {
            if (g_level_flag_word == 0) {
                subtitle_request_voice_line(0xA00, 0x57);
                state->timer_08 = 0x1A4;
            }
        }
    }
    if (g_inventory_have_flags[0x2E]) {
        TriggerSubtitleInCuboid(0xA03, 0x5A, 0, state->area_0C, -1);
    }
    if (g_inventory_have_flags[0xB]) {
        if (g_arena_flag_word == 0) {
            if (fast_dec_word_timer((u8 *)state + 0x10) != 0) {
                subtitle_request_voice_line(0xA3D, 0x94);
            }
        }
    }
}
