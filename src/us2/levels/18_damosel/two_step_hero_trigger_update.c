#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TwoVars {
    /* 0x00 */ u32 cuboid_index_00;
    /* 0x04 */ u32 cuboid_index_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 timer;
} TwoVars;

extern s32 FastDecTimer(s16 *timer);
extern s32 subtitle_request_voice_line_us2(s32 key, s32 selection);
extern s32 IsPointInCuboid(void *point, s32 index);
extern s32 snd_play_from_global_bank(s32 index, s32 value, void *object);
extern void value_set_entry_by_index_us2(s32 first, s32 second);
extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern u32 g_two_step_trigger_step[] __attribute__((sda));
extern s32 func_001163B0(void);
extern s32 FloatToInt(float);
extern u8 *g_orbiting_effect_type_table;

/* Watches the hero in two steps, first for one action and then for another, and then triggers an event with a sound (USA v2.00 copy). */
void two_step_hero_trigger_update_us2(Moby *entity) {
    TwoVars *state;
    u32 substate;
    u8 mode;

    state = entity->pvars;
    if (entity->state == 0) {
        entity->update_dist = 0xFF;
        state->timer = 0x28;
        state->unk_0C = 0;
        entity->state = 1;
    }
    if (g_two_step_trigger_flag != 0)
        goto after;
    if (g_map_overlay_flag[0] != 0) {
        if (FastDecTimer((s16 *)&state->timer) != 0)
            subtitle_request_voice_line_us2(0xA27, 0x7E);
    }
after:
    mode = entity->state;
    if (mode != 1)
        goto end;
    substate = state->unk_08;
    switch (substate) {
    case 0: {
        u8 *block = &g_hero.motion;
        if (IsPointInCuboid(block, state->cuboid_index_00) != 0) {
            if (*(u32 *)(block + 0x221C) == 15)
                state->unk_08 = mode;
        }
        break;
    }
    case 1: {
        Hero *block = &g_hero;
        if ((u32)block->state.current == 0x3E) {
            state->unk_08 = 0;
        } else if (IsPointInCuboid(block->motion.pos, state->cuboid_index_04) != 0) {
            if (g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] == 0) {
                g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] = substate;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index_us2(0x1233, -1);
                g_two_step_trigger_step[0] = substate;
            }
        }
        break;
    }
    }
end:
    return;
}

