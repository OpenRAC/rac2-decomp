#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/moby.h"
#include "structs/music.h"
#include "structs/usage_stat.h"
/* hint_message_controller_update_pal, the PAL copy of hint_message_controller_update: the same C, with its timers at 50 Hz. */
typedef struct {
    s32 area[7];
    u8 messageActive;
    u8 initialFlag;
    s16 counter;
    s32 objectIndex;
    s32 unusedArea;
    s32 exitArea;
    s32 messageTimer;
    s32 weaponArea;
    s32 messageArg;
    u8 pad_38[4];
    s32 initialProgress;
    s32 repeatArea;
    s32 lateArea;
    s32 dialogueTimer;
    s32 dialogueIndex;
    s32 dialogueAreas[11];
    s32 specialArea;
    s32 missionArea;
    s32 dialogueActive;
    s32 dialogues[4];
    s32 specialDialogue;
    s32 lastDialogue;
    s32 completeArea0;
    s32 completeArea1;
    u8 pad_a8[4];
    s32 departureArea;
    s32 departed;
    s32 cameraIndex;
} OozlaHints;
typedef struct {
    u8 pad_00[72];
    u16 f48;
    u8 pad_4a[78];
    s32 f98;
    u16 f9c;
    u8 pad_9e[10];
    u16 fa8;
    u8 pad_aa[10];
    u16 fb4;
    u8 pad_b6[10];
    u16 fc0;
    u16 fc2;
    u32 fc4;
    u8 pad_c8[4];
    u16 fcc;
    u8 pad_ce[10];
    u16 fd8;
    u8 pad_da[10];
    u16 fe4;
    u8 pad_e6[2];
    u32 fe8;
    u8 pad_ec[460];
    u16 f2b8;
    u8 pad_2ba[6];
    s32 f2c0;
    u8 pad_2c4[36];
    u16 f2e8;
} OozlaSave;
typedef struct {
    u8 pad00[0x75];
    u8 flags75;
    u8 pad76[5];
    union {
        u8 value;
        struct { unsigned char bit0:1, bit1:1, rest:6; } bits;
    } flags7b;
    u8 pad7c[0x1f];
    u8 flag9b;
} HintFlags;
extern OozlaSave g_subtitle_history;
extern UsageStat g_progress_statistics[];
extern MusicStreamState g_subtitle_state_l01, g_music_state;
/* The game's flag bytes. They are read as D[k], a small symbol plus an offset, which the backend
   keeps as one two-instruction load, tied to its register and out of delay slots. */
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR, g_player_stats MACRO_ADDR;
extern HintFlags g_game_flag_table;
extern u8 *g_cuboids_l01 __attribute__((sda)), *g_moby_pool_start_l01 __attribute__((sda));
extern Moby *g_moby_list_head_l01 __attribute__((sda));
extern u32 g_frame_counter MACRO_ADDR;
extern void hero_reset_position_and_direction_pal(void *, void *, s32, s32);
extern void subtitle_begin_close(void);
extern void trigger_subtitle_in_cuboid_pal(s32, s32, s32, s32, s32);
extern s32 subtitle_request_voice_line_pal(s32, s32);
/* Each frame: tests the hero's position against the cuboids listed in the moby's pvars (IsPointInCuboid)
   and, from those and the saved counters, starts the numbered messages and scene dialogues. */
void hint_message_controller_update_pal(Moby *obj) {
    OozlaHints *hints = obj->pvars;
    Moby *other;
    s32 temp, i, found;

    if (!obj->state) {
        obj->update_dist = 255;
        obj->state = 1;
        hints->messageTimer = 17;
        hints->messageActive = 0;
        hints->counter = 0;
        hints->initialProgress = g_subtitle_history.fc0 | g_item_owned_flags[ITEM_DYNAMO];
        hints->dialogueIndex = 0;
        hints->departed = 0;
        hints->lastDialogue = -1;
        hints->dialogueTimer = 50;
        if (!math_random_int_below(1)) {
            temp = hints->dialogues[1];
            hints->dialogues[1] = hints->dialogues[3];
            hints->dialogues[3] = temp;
        }
        if (g_item_owned_flags[ITEM_DYNAMO])
            hints->initialFlag = 1;
        else
            hints->initialFlag = 0;
        if (g_item_owned_flags[ITEM_TRACTOR_BEAM] && !g_game_flag_table.flag9b && hints->cameraIndex != -1) {
            u8 *camera = g_cuboids_l01 + (hints->cameraIndex << 7);
            hero_reset_position_and_direction_pal(camera + 0x30, camera + 0x70, 0, 1);
            state_set_flag_one();
        }
    }
    if (hints->objectIndex != -1) {
        Moby *door = (Moby *)(g_moby_pool_start_l01 + (hints->objectIndex << 8));
        if (door) {
            Moby *child = *(Moby **)((u8 *)door->pvars + 0xc);
            if (!g_item_owned_flags[ITEM_GRAVITY_BOOTS]) {
                door->collision = 0;
                door->flags |= 0x43;
                if (child) {
                    child->collision = 0;
                    child->flags |= 0x43;
                }
            } else {
                door->flags &= 0xffbc;
                door->collision = door->pclass->collision;
                if (child) {
                    child->flags &= 0xffbc;
                    child->collision = child->pclass->collision;
                }
            }
        }
    }
    if ((!g_progress_statistics[9].count || (u32)(PAL_FRAMES(g_frame_counter) - g_progress_statistics[9].last_time) > 90000) &&
        ((g_subtitle_history.f98 & (1 << g_current_map_index)) < 1U))
        subtitle_request_voice_line_pal(0x9b5, 12);
    if (!g_subtitle_history.f9c && IsPointInCuboid(g_hero.motion.pos, hints->area[0]) && !g_progress_statistics[1].count)
        subtitle_request_voice_line_pal(0x9b6, 13);
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[1]) && !g_subtitle_history.fa8)
        subtitle_request_voice_line_pal(0x9b7, 14);
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[2])) {
        if (hints->messageActive)
            subtitle_begin_close();
        hints->messageActive = 0;
    }
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[4]))
        g_subtitle_history.fc0 = 0xffff;
    if (g_item_owned_flags[ITEM_DYNAMO] && IsPointInCuboid(g_hero.motion.pos, hints->repeatArea) && !g_subtitle_history.fc0) {
        if (g_subtitle_history.fc4 + g_subtitle_history.fc2 >= PAL_FRAMES(g_frame_counter) - 2) {
            g_subtitle_history.fc2++;
            if (g_subtitle_history.fc2 >= 150) {
                subtitle_request_voice_line_pal(0x9b9, 16);
                g_subtitle_history.fc2 = 0;
            }
        } else {
            if (g_subtitle_history.fc4 < PAL_FRAMES(g_frame_counter))
                g_subtitle_history.fc4 = PAL_FRAMES(g_frame_counter);
            g_subtitle_history.fc2 = 0;
        }
    }
    if (g_item_owned_flags[ITEM_TRACTOR_BEAM] && IsPointInCuboid(g_hero.motion.pos, hints->lateArea) &&
        (u32)(PAL_FRAMES(g_frame_counter) - g_subtitle_history.fe8) > 3000)
        subtitle_request_voice_line_pal(0x9bc, 19);
    if (IsPointInCuboid(g_hero.motion.pos, hints->completeArea0) ||
        IsPointInCuboid(g_hero.motion.pos, hints->completeArea1)) {
        g_game_flag_table.flag9b = 1;
        g_subtitle_history.fe4 = 0xffff;
    }
    if (!g_subtitle_history.fb4 && IsPointInCuboid(g_hero.motion.pos, hints->area[3]) && g_progress_statistics[33].count < 100)
        subtitle_request_voice_line_pal(0x9b8, 15);
    if (!g_subtitle_history.fcc && IsPointInCuboid(g_hero.motion.pos, hints->area[5]) && g_progress_statistics[34].count < 3)
        subtitle_request_voice_line_pal(0x9ba, 17);
    if (!g_subtitle_history.fd8 && IsPointInCuboid(g_hero.motion.pos, hints->area[6]) && !g_progress_statistics[0].count)
        subtitle_request_voice_line_pal(0x9bb, 18);
    if (g_hero.state.current == HERO_STATE_DYING && IsPointInCuboid(g_hero.motion.pos, hints->weaponArea) &&
        !g_subtitle_history.f2b8 && !g_game_flag_table.flags7b.bits.bit1)
        g_progress_statistics[37].count = 0;
    if (IsPointInCuboid(g_hero.motion.pos, hints->weaponArea) &&
        (!g_progress_statistics[37].count || (u32)(PAL_FRAMES(g_frame_counter) - g_progress_statistics[37].last_time) > 60000) &&
        g_hero.state.current != HERO_STATE_STAND_STILL && g_hero.state.current != HERO_STATE_DYING &&
        ((g_game_flag_table.flags7b.value ^ 1) & 1) && fast_dec_word_timer(&hints->messageTimer) &&
        g_subtitle_history.f2c0 >= 0)
        subtitle_request_voice_line_pal(0x9e3, 0x3a);
    if (IsPointInCuboid(g_hero.motion.pos, hints->weaponArea) && g_hero.locked_on_frames)
        g_game_flag_table.flags7b.bits.bit1 = 1;
    if (IsPointInCuboid(g_hero.motion.pos, hints->exitArea))
        g_game_flag_table.flags7b.bits.bit0 = 1;
    if (!IsPointInCuboid(g_hero.motion.pos, hints->departureArea))
        hints->departed = 1;
    if (!g_map_visited_flags[2] && hints->departed)
        trigger_subtitle_in_cuboid_pal(0x9e4, 0x3b, 1, hints->messageArg, -1);
    if (!g_subtitle_history.f48) {
        for (other = g_moby_list_head_l01; other; other = other->next) {
            if (other->oclass == MOBY_CLASS_NANOTECH_BALL && fast_vec_dist(other->position, g_hero.motion.pos) < 10.0f &&
                !g_subtitle_state_l01.unk_00 && g_subtitle_state_l01.queued_secondary_track == -1 && !g_subtitle_history.f48 &&
                !moby_is_state_one(other)) {
                if (g_hero.health.hp < g_player_stats)
                    subtitle_request_voice_line_pal(0x9af, 6);
                else if (fast_vec_dist(other->position, g_hero.motion.pos) < 1.0f && !g_subtitle_history.f2e8)
                    subtitle_request_voice_line_pal(0x9e7, 0x3e);
            }
        }
    }
    if (level_get_table_entry_short(3) == 2 && level_get_table_entry_short(1) != 2 && !(g_game_flag_table.flags75 & 2) &&
        IsPointInCuboid(g_hero.motion.pos, hints->missionArea)) {
        g_game_flag_table.flags75 |= 2;
        hud_queue_hint_message(0xa3c, 0x93);
    }
    for (i = 0; i < 11; i++) {
        if (IsPointInCuboid(g_hero.motion.pos, hints->dialogueAreas[i]))
            break;
    }
    found = i < 11;
    if (IsPointInCuboid(g_hero.motion.pos, hints->specialArea)) {
        if (hints->lastDialogue != 4 && !g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1) {
            s32 key = hints->specialDialogue;
            g_music_state.queued_volume = 0;
            g_music_state.queued_secondary_track = (key & 0x3fff) + 2000;
            hints->lastDialogue = 4;
            hints->dialogueTimer = 1500;
            hints->dialogueActive = 1;
        }
    } else if (found && !g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1 && g_hero.state.current != HERO_STATE_STAND_STILL &&
               fast_dec_word_timer(&hints->dialogueTimer)) {
        s32 key = hints->dialogues[hints->dialogueIndex];
        g_music_state.queued_volume = 0;
        g_music_state.queued_secondary_track = (key & 0x3fff) + 2000;
        hints->lastDialogue = hints->dialogues[hints->dialogueIndex];
        hints->dialogueIndex = (hints->dialogueIndex + 1) & 3;
        hints->dialogueTimer = 1500;
        hints->dialogueActive = 1;
    }
    if (hints->dialogueActive == 1 && g_music_state.secondary.state == 3 && g_music_state.secondary.track < 6000) {
        snd_resume_music_stream();
        hints->dialogueActive = 0;
    }
}
