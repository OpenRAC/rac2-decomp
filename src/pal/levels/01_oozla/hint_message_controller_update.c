#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/progress_flag.h"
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
#include "pvars/hint_message_controller.h"
/* hint_message_controller_update_pal, the PAL copy of hint_message_controller_update: the same C, with its timers at 50 Hz. */
extern UsageStat g_subtitle_history[];
extern UsageStat g_progress_statistics[];
extern MusicStreamState g_subtitle_state_l01, g_music_state;
/* The game's flag bytes. They are read as D[k], a small symbol plus an offset, which the backend
   keeps as one two-instruction load, tied to its register and out of delay slots. */
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern s32 g_current_map_index MACRO_ADDR, g_player_stats MACRO_ADDR;
extern u8 g_game_flag_table[];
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
    HintMessageControllerVars *hints = obj->pvars;
    Moby *other;
    s32 temp, i, found;

    if (!obj->state) {
        obj->update_dist = 255;
        obj->state = 1;
        hints->message_timer = 17;
        hints->message_active = 0;
        hints->counter = 0;
        hints->initial_progress = g_subtitle_history[16].count | g_item_owned_flags[ITEM_DYNAMO];
        hints->dialogue_index = 0;
        hints->departed = 0;
        hints->last_dialogue = -1;
        hints->dialogue_timer = 50;
        if (!math_random_int_below(1)) {
            temp = hints->dialogues[1];
            hints->dialogues[1] = hints->dialogues[3];
            hints->dialogues[3] = temp;
        }
        if (g_item_owned_flags[ITEM_DYNAMO])
            hints->initial_flag = 1;
        else
            hints->initial_flag = 0;
        if (g_item_owned_flags[ITEM_TRACTOR_BEAM] && !g_game_flag_table[PROGRESS_TRACTOR_BEAM_USED] && hints->camera_index != -1) {
            u8 *camera = g_cuboids_l01 + (hints->camera_index << 7);
            hero_reset_position_and_direction_pal(camera + 0x30, camera + 0x70, 0, 1);
            state_set_flag_one();
        }
    }
    if (hints->object_index != -1) {
        Moby *door = (Moby *)(g_moby_pool_start_l01 + (hints->object_index << 8));
        if (door) {
            Moby *child = *(Moby **)((u8 *)door->pvars + 0xc);
            if (!g_item_owned_flags[ITEM_GRAVITY_BOOTS]) {
                door->collision = 0;
                door->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                if (child) {
                    child->collision = 0;
                    child->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                }
            } else {
                door->flags &= ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM);
                door->collision = door->pclass->collision;
                if (child) {
                    child->flags &= ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM);
                    child->collision = child->pclass->collision;
                }
            }
        }
    }
    if ((!g_progress_statistics[9].count || (u32)(PAL_FRAMES(g_frame_counter) - g_progress_statistics[9].last_time) > 90000) &&
        ((g_subtitle_history[12].level_mask & (1 << g_current_map_index)) < 1U))
        subtitle_request_voice_line_pal(0x9b5, 12);
    if (!g_subtitle_history[13].count && IsPointInCuboid(g_hero.motion.pos, hints->area[0]) && !g_progress_statistics[1].count)
        subtitle_request_voice_line_pal(0x9b6, 13);
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[1]) && !g_subtitle_history[14].count)
        subtitle_request_voice_line_pal(0x9b7, 14);
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[2])) {
        if (hints->message_active)
            subtitle_begin_close();
        hints->message_active = 0;
    }
    if (IsPointInCuboid(g_hero.motion.pos, hints->area[4]))
        g_subtitle_history[16].count = 0xffff;
    if (g_item_owned_flags[ITEM_DYNAMO] && IsPointInCuboid(g_hero.motion.pos, hints->repeat_area) && !g_subtitle_history[16].count) {
        if (g_subtitle_history[16].last_time + g_subtitle_history[16].hold_frames >= PAL_FRAMES(g_frame_counter) - 2) {
            g_subtitle_history[16].hold_frames++;
            if (g_subtitle_history[16].hold_frames >= 150) {
                subtitle_request_voice_line_pal(0x9b9, 16);
                g_subtitle_history[16].hold_frames = 0;
            }
        } else {
            if (g_subtitle_history[16].last_time < PAL_FRAMES(g_frame_counter))
                g_subtitle_history[16].last_time = PAL_FRAMES(g_frame_counter);
            g_subtitle_history[16].hold_frames = 0;
        }
    }
    if (g_item_owned_flags[ITEM_TRACTOR_BEAM] && IsPointInCuboid(g_hero.motion.pos, hints->late_area) &&
        (u32)(PAL_FRAMES(g_frame_counter) - g_subtitle_history[19].last_time) > 3000)
        subtitle_request_voice_line_pal(0x9bc, 19);
    if (IsPointInCuboid(g_hero.motion.pos, hints->complete_area0) ||
        IsPointInCuboid(g_hero.motion.pos, hints->complete_area1)) {
        g_game_flag_table[PROGRESS_TRACTOR_BEAM_USED] = 1;
        g_subtitle_history[19].count = 0xffff;
    }
    if (!g_subtitle_history[15].count && IsPointInCuboid(g_hero.motion.pos, hints->area[3]) && g_progress_statistics[33].count < 100)
        subtitle_request_voice_line_pal(0x9b8, 15);
    if (!g_subtitle_history[17].count && IsPointInCuboid(g_hero.motion.pos, hints->area[5]) && g_progress_statistics[34].count < 3)
        subtitle_request_voice_line_pal(0x9ba, 17);
    if (!g_subtitle_history[18].count && IsPointInCuboid(g_hero.motion.pos, hints->area[6]) && !g_progress_statistics[0].count)
        subtitle_request_voice_line_pal(0x9bb, 18);
    if (g_hero.state.current == HERO_STATE_DYING && IsPointInCuboid(g_hero.motion.pos, hints->weapon_area) &&
        !g_subtitle_history[58].count && !(g_game_flag_table[PROGRESS_LOCK_ON_HINTS_OOZLA] & 2))
        g_progress_statistics[37].count = 0;
    if (IsPointInCuboid(g_hero.motion.pos, hints->weapon_area) &&
        (!g_progress_statistics[37].count || (u32)(PAL_FRAMES(g_frame_counter) - g_progress_statistics[37].last_time) > 60000) &&
        g_hero.state.current != HERO_STATE_STAND_STILL && g_hero.state.current != HERO_STATE_DYING &&
        ((g_game_flag_table[PROGRESS_LOCK_ON_HINTS_OOZLA] ^ 1) & 1) && fast_dec_word_timer(&hints->message_timer) &&
        (s32)g_subtitle_history[58].level_mask >= 0)
        subtitle_request_voice_line_pal(0x9e3, 0x3a);
    if (IsPointInCuboid(g_hero.motion.pos, hints->weapon_area) && g_hero.locked_on_frames)
        g_game_flag_table[PROGRESS_LOCK_ON_HINTS_OOZLA] |= 2;
    if (IsPointInCuboid(g_hero.motion.pos, hints->exit_area))
        g_game_flag_table[PROGRESS_LOCK_ON_HINTS_OOZLA] |= 1;
    if (!IsPointInCuboid(g_hero.motion.pos, hints->departure_area))
        hints->departed = 1;
    if (!g_map_visited_flags[2] && hints->departed)
        trigger_subtitle_in_cuboid_pal(0x9e4, 0x3b, 1, hints->message_arg, -1);
    if (!g_subtitle_history[6].count) {
        for (other = g_moby_list_head_l01; other; other = other->next) {
            if (other->oclass == MOBY_CLASS_NANOTECH_BALL && fast_vec_dist(other->position, g_hero.motion.pos) < 10.0f &&
                !g_subtitle_state_l01.unk_00 && g_subtitle_state_l01.queued_secondary_track == -1 && !g_subtitle_history[6].count &&
                !moby_is_state_one(other)) {
                if (g_hero.health.hp < g_player_stats)
                    subtitle_request_voice_line_pal(0x9af, 6);
                else if (fast_vec_dist(other->position, g_hero.motion.pos) < 1.0f && !g_subtitle_history[62].count)
                    subtitle_request_voice_line_pal(0x9e7, 0x3e);
            }
        }
    }
    if (level_get_table_entry_short(3) == 2 && level_get_table_entry_short(1) != 2 && !(g_game_flag_table[PROGRESS_LEVEL_HINTS_B] & 2) &&
        IsPointInCuboid(g_hero.motion.pos, hints->mission_area)) {
        g_game_flag_table[PROGRESS_LEVEL_HINTS_B] |= 2;
        hud_queue_hint_message(TEXT_MISSION_LIST_HELP, 0x93);
    }
    for (i = 0; i < 11; i++) {
        if (IsPointInCuboid(g_hero.motion.pos, hints->dialogue_areas[i]))
            break;
    }
    found = i < 11;
    if (IsPointInCuboid(g_hero.motion.pos, hints->special_area)) {
        if (hints->last_dialogue != 4 && !g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1) {
            s32 key = hints->special_dialogue;
            g_music_state.queued_volume = 0;
            g_music_state.queued_secondary_track = (key & 0x3fff) + 2000;
            hints->last_dialogue = 4;
            hints->dialogue_timer = 1500;
            hints->dialogue_active = 1;
        }
    } else if (found && !g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1 && g_hero.state.current != HERO_STATE_STAND_STILL &&
               fast_dec_word_timer(&hints->dialogue_timer)) {
        s32 key = hints->dialogues[hints->dialogue_index];
        g_music_state.queued_volume = 0;
        g_music_state.queued_secondary_track = (key & 0x3fff) + 2000;
        hints->last_dialogue = hints->dialogues[hints->dialogue_index];
        hints->dialogue_index = (hints->dialogue_index + 1) & 3;
        hints->dialogue_timer = 1500;
        hints->dialogue_active = 1;
    }
    if (hints->dialogue_active == 1 && g_music_state.secondary.state == 3 && g_music_state.secondary.track < 6000) {
        snd_resume_music_stream();
        hints->dialogue_active = 0;
    }
}
