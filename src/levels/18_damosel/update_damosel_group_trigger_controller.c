#include "common.h"
#include "structs/moby.h"
#include "pvars/damosel_group_trigger.h"
#include "structs/hero.h"

extern u16 *g_condition_target_lists[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern s32 g_max_l18_group_index[] __attribute__((sda));
extern s32 g_state_random_range __attribute__((sda));
extern s32 g_reset_sequence_stage __attribute__((sda));
extern u8 g_hero_l18_reset_position[] SDATA(D_L18_001B0500);
extern u8 g_hero_l18_reset_direction[] SDATA(D_L18_001B0510);
extern s32 g_frame_l18_counter[] __attribute__((sda));
extern s32 g_door_trigger_flags[] __attribute__((sda));
extern s32 g_game_l18_mode_state[] __attribute__((sda));
extern s32 g_two_step_trigger_step[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_game_flag_table[];
extern u8 g_request_l18_queue[];
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_trigger_event_flags[] __attribute__((sda));

extern int math_random_int_below(int);
extern void owner_set_word(void *, void *);
extern void protopet_reset_group_members(void *);
extern void state_set_flag_one(void);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern int IsPointInCuboid(void *, int);
extern int req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern void game_set_slowdown_factor(void);
extern int game_is_either_mode_two(void);
extern void snd_start_mode_sound(int);
extern void help_unlock_entry(int);
extern int moby_handle_request_slot_state(int);
extern void value_set_entry_by_index(int, int);
extern void level_capture_checkpoint_state(void *, void *);
extern int MemcardSave(int, int);
extern int FastDecTimer(s16 *);
extern int SelectGroupMembersAndTarget(void *, int);
extern void protopet_wake_group_members(void *);
extern void script_queue_keyed_request(int, int);
extern void L18_DisableModeGroups(void *, int);
extern void moby_set_color_effect(void *, int);
extern void part_update_timed_sequence(void *);
extern void part_start_timed_sequence(void *);
extern void DrawSegmentedBeams(void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void protopet_clear_link_minus_one(void *);
extern void protopet_clear_link_zero(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_mark_table_entry_flagged(int);
extern void hero_detach_from_object(int);
extern void moby_set_flag_bit(void *, int);
extern int snd_play_from_global_bank(int, int, void *);


/* Returns the address of the flag for one of the four enemy groups, in the halfword array at
   state+0xA0. */
static __inline__ s16 *StreamFlag(DamoselGroupTriggerVars *state, int index)
{
    int byte_offset = index << 1;
    s16 *flags = (s16 *)(state->group_flags);
    return (s16 *)((u8 *)flags + byte_offset);
}

/* Returns the address of one word in a word array that starts `array_offset` bytes into the
   state. */
static __inline__ s32 *StateSlot(u8 *state, int index, int array_offset)
{
    int byte_offset = index << 2;
    s32 *words = (s32 *)(state + array_offset);
    return (s32 *)((u8 *)words + byte_offset);
}

/* Reads one group number from a word array that starts `array_offset` bytes into the state. */
static __inline__ int StreamGroup(u8 *state, int index, int array_offset)
{
    int byte_offset = index << 2;
    int *group_ids = (int *)(state + array_offset);
    return *(int *)((u8 *)group_ids + byte_offset);
}

/* The group id and D_001A7A7B are read again where the logic needs them: GCSE
 * reduces the rereads to one load and a copy. D_L18_001B2568 and D_001A7A7B are
 * written as a base plus offset, which keeps those stores out of delay slots.
 */
/* Runs the level's main sequence: it tracks four groups of enemies, steps through
   its stages as triggers fire, and opens and closes the linked doors and gates. */
void UpdateDamoselGroupTriggerController(Moby *object)
{
    DamoselGroupTriggerVars *state = object->pvars;
    int mode;
    int i;

    if (!object->state) {
        int i;
        u16 *entry;
        u8 *entity;
        (object->draw_dist) = 0;
        object->update_dist = 255;
        for (i = 0; i < 4; i++) {
            *StreamFlag(state, i) = 0;
            for (entry = g_condition_target_lists[StreamGroup(state, i, 0)];
                 (StreamGroup(state, i, 0) & 255) != 255 &&
                 StreamGroup(state, i, 0) <= g_max_l18_group_index[0] && entry &&
                 ((s16)entry[-1] >= 0 || entry == g_condition_target_lists[StreamGroup(state, i, 0)]);
                 entry++) {
                entity = g_moby_l18_table[0] + ((*entry & 0x7FFF) << 8);
                if (!entity) break;
                owner_set_word(entity, object);
            }
        }
        (state->is_started) = 1;
        object->state = 1;
        (state->mode) = -1;
        (state->random_delay) = math_random_int_below(g_state_random_range);
        (state->chosen) = -1;
        (state->is_active) = 0;
        protopet_reset_group_members(object);
        if ((state->first_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((state->second_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((g_moby_group_flags[(state->done_mission) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(state->group_flag) + g_current_map_index[0] * 16] & 0x80)) {
            state_set_flag_one();
            hero_reset_position_and_direction((g_moby_l18_table[0] + ((state->placed_moby) << 8)) + 0x10, (g_moby_l18_table[0] + ((state->placed_moby) << 8)) + 0xF0, 0, 1);
        }
        if (g_game_flag_table[0x9F]) {
            state_set_flag_one();
            hero_reset_position_and_direction(g_hero_l18_reset_position, g_hero_l18_reset_direction, 0, 1);
            g_game_flag_table[0x9F] = 0;
            g_reset_sequence_stage = 1;
        }
        if (IsPointInCuboid(&g_hero.motion, (state->cuboid_index_84)))
            (state->mode) = 5;
    } else {
        if (g_frame_l18_counter[0] < 10 && g_reset_sequence_stage == 1) {
            if (req_push_queue(g_request_l18_queue, 0x95)) {
                req_launch_queued(g_request_l18_queue);
                game_set_slowdown_factor();
                g_reset_sequence_stage = 2;
            }
        } else if (g_reset_sequence_stage == 2) {
            if (game_is_either_mode_two()) {
                g_door_trigger_flags[1] = 1;
                if (g_game_l18_mode_state[0] == 2) {
                    object->in_view = 0;
                    (object->flags) |= 1;
                }
            } else {
                g_door_trigger_flags[1] = 0;
                snd_start_mode_sound(0);
                g_reset_sequence_stage = 0;
                if (!g_map_overlay_flag[0] && g_game_flag_table[0xA1]) {
                    help_unlock_entry(5);
                    moby_handle_request_slot_state(5);
                    value_set_entry_by_index(0x129F, -1);
                }
                level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
                MemcardSave(0, -1);
            }
        }
        if (g_hero.state.current != HERO_STATE_STAND_STILL) {
            for (i = 0; i < 4; i++) {
                if (!*StreamFlag(state, i)) {
                    if (IsPointInCuboid(&g_hero.motion, *StateSlot(state, i, 0x30)))
                        *StreamFlag(state, i) = 1;
                } else if (*StreamFlag(state, i) > 0) {
                    if (FastDecTimer((s16 *)&state->random_delay) &&
                        SelectGroupMembersAndTarget(object, i))
                        (state->random_delay) = math_random_int_below(g_state_random_range);
                }
            }
        }
        if (IsPointInCuboid(&g_hero.motion, *StateSlot(state, (state->mode) + 1, 0x40))) {
            (state->mode)++;
            if ((state->mode) == 6) {
                protopet_wake_group_members(object);
                script_queue_keyed_request((state->request_key), -1);
            } else {
                if (!(state->mode))
                    script_queue_keyed_request((state->reach), -1);
                L18_DisableModeGroups(object, (state->mode));
            }
        }
        if ((state->mode) == 5 && IsPointInCuboid(&g_hero.motion, (state->cuboid_index_44))) {
            protopet_wake_group_members(object);
            (state->mode) = 1;
            L18_DisableModeGroups(object, 1);
        }
        mode = 0;
        switch (state->mode) {
        case 2:
            mode = 2;
            break;
        case 0: case 1: case 3: case 4:
            mode = 1;
            break;
        }
        moby_set_color_effect(object, mode);
        if (state->is_active) {
            part_update_timed_sequence(object);
        } else {
            int i;
            for (i = 0; i < 4; i++) {
                if (*StateSlot(state, i, 0x90) != -1 &&
                    ((u32)i >= 8 || (((g_game_flag_table[0x94] >> i) ^ 1) & 1)) &&
                    IsPointInCuboid(&g_hero.motion, *StateSlot(state, i, 0x90))) {
                    *StateSlot(state, i, 0x90) = -1;
                    (state->chosen) = i;
                    part_start_timed_sequence(object);
                    if ((u32)i < 8) g_game_flag_table[0x94] |= 1 << i;
                }
            }
        }
    }
    gfx_add_draw_callback_third(DrawSegmentedBeams, object);
    if ((g_moby_group_flags[(state->start_mission) + g_current_map_index[0] * 16] & 0x80) || ((g_moby_group_flags[(state->mission) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(state->done_mission) + g_current_map_index[0] * 16] & 0x80))) {
        if ((state->second_actor) != -1 && (state->third_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            if (((*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) & 1) && (((*(u16 *)((((u8 *)(((state->third_actor) << 8) + (s32)base))) + 0x34)) ^ 1) & 1)) {
                (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
                (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
                (*(s32 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((state->second_actor) << 8) + (s32)base)) + 0x24)) + 0x10));
                if ((state->third_actor) != -1) (*(u16 *)((((u8 *)(((state->third_actor) << 8) + (s32)base))) + 0x34)) |= 2;
                {
                    u8 *nextBase = g_moby_l18_table[0];
                    (*(u16 *)(((u8 *)(((state->third_actor) << 8) + (s32)nextBase)) + 0x34)) |= 1;
                    (*(s32 *)(((u8 *)(((state->third_actor) << 8) + (s32)nextBase)) + 0x98)) = 0;
                }
            }
        }
    }
    if ((g_moby_group_flags[(state->done_mission) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(state->group_flag) + g_current_map_index[0] * 16] & 0x80)) {
        u8 *base = g_moby_l18_table[0];
        if ((state->second_actor) != -1) {
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x98)) = 0;
            protopet_clear_link_minus_one(base + ((state->protopet) << 8));
            protopet_clear_link_minus_one((g_moby_l18_table[0] + ((state->linked_moby) << 8)));
        }
    }
    if (!(g_moby_group_flags[(state->group_flag) + g_current_map_index[0] * 16] & 0x80) && flag_is_third_pending_set(object)) {
        object->command = 1;
        object->pending_flags &= 0xFB;
        moby_mark_table_entry_flagged((state->group_flag));
        hero_detach_from_object(0);
        if ((state->first_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
            (*(s32 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((state->first_actor) << 8) + (s32)base)) + 0x24)) + 0x10));
        }
        if ((state->moby_to_switch_on) != -1) {
            if ((state->first_flagged) != -1) moby_set_flag_bit((g_moby_l18_table[0] + ((state->first_flagged) << 8)), 1);
            if ((state->second_flagged) != -1) moby_set_flag_bit((g_moby_l18_table[0] + ((state->first_flagged) << 8)), 1);
            ((u8 *)(((state->moby_to_switch_on) << 8) + (s32)g_moby_l18_table[0]))[0xBC] = 1;
        }
    }
    if (object->command && (g_moby_group_flags[(state->start_mission) + g_current_map_index[0] * 16] & 0x80)) {
        object->command = 0;
        if ((state->second_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
            (*(u16 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
            (*(s32 *)((((u8 *)(((state->second_actor) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((state->second_actor) << 8) + (s32)base)) + 0x24)) + 0x10));
        }
        if ((state->first_actor) != -1) {
            u8 *base = g_moby_l18_table[0];
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((state->first_actor) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((state->first_flagged) != -1) moby_set_flag_bit((g_moby_l18_table[0] + ((state->first_flagged) << 8)), 1);
        if ((state->second_flagged) != -1) moby_set_flag_bit((g_moby_l18_table[0] + ((state->first_flagged) << 8)), 1);
        protopet_clear_link_zero((g_moby_l18_table[0] + ((state->protopet) << 8)));
        protopet_clear_link_zero((g_moby_l18_table[0] + ((state->linked_moby) << 8)));
    }
    {
        if (!g_trigger_event_flags[3]) {
            int ready;
            u16 *entry;
            Moby *entity;
            ready = 1;
            for (entry = g_condition_target_lists[(state->condition_list)];
            ((state->condition_list) & 255) != 255 && (state->condition_list) <= g_max_l18_group_index[0] && entry &&
            ((entry && (s16)entry[-1] >= 0) || entry == g_condition_target_lists[(state->condition_list)]); entry++) {
                entity = g_moby_l18_table[0] + ((*entry & 0x7FFF) << 8);
                if (!entity) break;
                if (entity->state != 0xFE) {
                    if (entity->state != 0xFD) {
                        if (!((entity->flags) & 1)) continue;
                    }
                }
                ready = 0;
                break;
            }
            if (ready) {
                int allReady = 1;
                u16 *entry;
                Moby *entity;
                for (i = 0; i < 4 && allReady; i++) {
                    for (entry = g_condition_target_lists[StreamGroup(state, i, 0xF0)];
                    (StreamGroup(state, i, 0xF0) & 255) != 255 &&
                    StreamGroup(state, i, 0xF0) <= g_max_l18_group_index[0] && entry &&
                    ((s16)entry[-1] >= 0 || entry == g_condition_target_lists[StreamGroup(state, i, 0xF0)]);
                    entry++) {
                        entity = g_moby_l18_table[0] + ((*entry & 0x7FFF) << 8);
                        if (!entity) break;
                        if (entity->state != 0xFE) {
                            if (entity->state != 0xFD) {
                                if (((entity->flags) ^ 1) & 1) {
                                    allReady = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (allReady) {
                    if (!g_trigger_event_flags[3]) {
                        g_trigger_event_flags[3] = 1;
                        snd_play_from_global_bank(1, 0, 0);
                        value_set_entry_by_index(0x1233, -1);
                        g_two_step_trigger_step[0] = 1;
                    }
                    moby_mark_table_entry_flagged((state->flag_to_mark));
                }
            }
        }
    }
}
