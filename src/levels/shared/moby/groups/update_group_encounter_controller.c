#include "common.h"
#include "structs/moby.h"
#include "pvars/damosel_group_trigger.h"
#include "structs/hero.h"

extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));
extern s32 g_random_range_limit __attribute__((sda));
extern s32 g_warp_sequence_state __attribute__((sda));
extern u8 g_hero_l19_reset_position[] SDATA(D_L19_001B0A70);
extern u8 g_hero_l19_reset_direction[] SDATA(D_L19_001B0A80);
extern s32 g_frame_l19_counter[] __attribute__((sda));
extern s32 g_glow_state_flags[] __attribute__((sda));
extern s32 g_hero_l19_mode[] __attribute__((sda));
extern s32 g_warp_triggered_flags[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 g_game_flag_table[];
extern u8 g_request_l19_queue[];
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
extern void ref_L19_003DD9D8_01(int);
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
extern void ref_L19_003DD9D8_00(void *, void *);
extern void protopet_clear_link_minus_one(void *);
extern void protopet_clear_link_zero(void *);
extern int flag_is_third_pending_set(void *);
extern void moby_mark_table_entry_flagged(int);
extern void ref_L19_003DD9D8_02(int);
extern void moby_set_flag_bit(void *, int);
extern int snd_play_from_global_bank(int, int, void *);


/* Returns a pointer to the i-th 16-bit flag of the array at pvars+0xA0; the flag becomes 1 once
   the hero has entered that enemy wave's trigger cuboid. */
static __inline__ s16 *StreamFlag(DamoselGroupTriggerVars *state, int i)
{
    int byte_offset = i << 1;
    s16 *flags = (s16 *)((u8 *)state + 0xA0);
    return (s16 *)((u8 *)flags + byte_offset);
}

/* Returns a pointer to the i-th word of the array that starts at byte offset base in pvars. */
static __inline__ s32 *StateSlot(u8 *state, int i, int array_offset)
{
    int byte_offset = i << 2;
    s32 *slots = (s32 *)(state + array_offset);
    return (s32 *)((u8 *)slots + byte_offset);
}

/* Returns the i-th group id from the array that starts at byte offset base in pvars. */
static __inline__ int StreamGroup(u8 *state, int i, int array_offset)
{
    int byte_offset = i << 2;
    int *ids = (int *)(state + array_offset);
    return *(int *)((u8 *)ids + byte_offset);
}

/* The same instructions as func_L18_003F90A0. The group id and D_001A7A7B are read
 * again where the logic needs them: GCSE reduces the rereads to one load and a copy.
 * D_L19_001B2728 and D_001A7A7B are written as a base plus offset, which keeps those
 * stores out of delay slots.
 */
/* Runs the group encounter: starts the enemy waves when the hero reaches each trigger point, advances through the stages, and opens or closes the linked gates and doors. */
void UpdateGroupEncounterController(Moby *object)
{
    u8 *state = object->pvars;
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
            for (entry = g_group_ptr_table[StreamGroup(state, i, 0)];
                 (StreamGroup(state, i, 0) & 255) != 255 &&
                 StreamGroup(state, i, 0) <= g_max_l19_group_index[0] && entry &&
                 ((s16)entry[-1] >= 0 || entry == g_group_ptr_table[StreamGroup(state, i, 0)]);
                 entry++) {
                entity = g_moby_l19_array[0] + ((*entry & 0x7FFF) << 8);
                if (!entity) break;
                owner_set_word(entity, object);
            }
        }
        (*(s16 *)(state + 0xA8)) = 1;
        object->state = 1;
        (*(s32 *)(state + 0x88)) = -1;
        (*(s16 *)(state + 0xAA)) = math_random_int_below(g_random_range_limit);
        (*(s16 *)(state + 0xAE)) = -1;
        (*(s16 *)(state + 0xAC)) = 0;
        protopet_reset_group_members(object);
        if ((*(s32 *)(state + 0xC4)) != -1) {
            u8 *base = g_moby_l19_array[0];
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((*(s32 *)(state + 0xC8)) != -1) {
            u8 *base = g_moby_l19_array[0];
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((g_moby_group_flags[(*(s32 *)(state + 0xB4)) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(*(s32 *)(state + 0xB8)) + g_current_map_index[0] * 16] & 0x80)) {
            state_set_flag_one();
            hero_reset_position_and_direction((g_moby_l19_array[0] + ((*(s32 *)(state + 0xE4)) << 8)) + 0x10, (g_moby_l19_array[0] + ((*(s32 *)(state + 0xE4)) << 8)) + 0xF0, 0, 1);
        }
        if (g_game_flag_table[0x9F]) {
            state_set_flag_one();
            hero_reset_position_and_direction(g_hero_l19_reset_position, g_hero_l19_reset_direction, 0, 1);
            g_game_flag_table[0x9F] = 0;
            g_warp_sequence_state = 1;
        }
        if (IsPointInCuboid(&g_hero.motion, (*(s32 *)(state + 0x84))))
            (*(s32 *)(state + 0x88)) = 5;
    } else {
        if (g_frame_l19_counter[0] < 10 && g_warp_sequence_state == 1) {
            if (req_push_queue(g_request_l19_queue, 0x95)) {
                req_launch_queued(g_request_l19_queue);
                game_set_slowdown_factor();
                g_warp_sequence_state = 2;
            }
        } else if (g_warp_sequence_state == 2) {
            if (game_is_either_mode_two()) {
                g_glow_state_flags[1] = 1;
                if (g_hero_l19_mode[0] == 2) {
                    object->in_view = 0;
                    (object->flags) |= 1;
                }
            } else {
                g_glow_state_flags[1] = 0;
                ref_L19_003DD9D8_01(0);
                g_warp_sequence_state = 0;
                if (!g_map_overlay_flag[0] && g_game_flag_table[0xA1]) {
                    help_unlock_entry(5);
                    moby_handle_request_slot_state(5);
                    value_set_entry_by_index(0x129F, -1);
                }
                level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
                MemcardSave(0, -1);
            }
        }
        if (g_hero.state.current != HERO_STATE_STAND_STILL) {
            for (i = 0; i < 4; i++) {
                if (!*StreamFlag(state, i)) {
                    if (IsPointInCuboid(&g_hero.motion, *StateSlot(state, i, 0x30)))
                        *StreamFlag(state, i) = 1;
                } else if (*StreamFlag(state, i) > 0) {
                    if (FastDecTimer((s16 *)(state + 0xAA)) &&
                        SelectGroupMembersAndTarget(object, i))
                        (*(s16 *)(state + 0xAA)) = math_random_int_below(g_random_range_limit);
                }
            }
        }
        if (IsPointInCuboid(&g_hero.motion, *StateSlot(state, (*(s32 *)(state + 0x88)) + 1, 0x40))) {
            (*(s32 *)(state + 0x88))++;
            if ((*(s32 *)(state + 0x88)) == 6) {
                protopet_wake_group_members(object);
                script_queue_keyed_request((*(s32 *)(state + 0x104)), -1);
            } else {
                if (!(*(s32 *)(state + 0x88)))
                    script_queue_keyed_request((*(s32 *)(state + 0x100)), -1);
                L18_DisableModeGroups(object, (*(s32 *)(state + 0x88)));
            }
        }
        if ((*(s32 *)(state + 0x88)) == 5 && IsPointInCuboid(&g_hero.motion, (*(s32 *)(state + 0x44)))) {
            protopet_wake_group_members(object);
            (*(s32 *)(state + 0x88)) = 1;
            L18_DisableModeGroups(object, 1);
        }
        mode = 0;
        switch (*(s32 *)(state + 0x88)) {
        case 2:
            mode = 2;
            break;
        case 0: case 1: case 3: case 4:
            mode = 1;
            break;
        }
        moby_set_color_effect(object, mode);
        if (*(s16 *)(state + 0xAC)) {
            part_update_timed_sequence(object);
        } else {
            int i;
            for (i = 0; i < 4; i++) {
                if (*StateSlot(state, i, 0x90) != -1 &&
                    ((u32)i >= 8 || (((g_game_flag_table[0x94] >> i) ^ 1) & 1)) &&
                    IsPointInCuboid(&g_hero.motion, *StateSlot(state, i, 0x90))) {
                    *StateSlot(state, i, 0x90) = -1;
                    (*(s16 *)(state + 0xAE)) = i;
                    part_start_timed_sequence(object);
                    if ((u32)i < 8) g_game_flag_table[0x94] |= 1 << i;
                }
            }
        }
    }
    ref_L19_003DD9D8_00(DrawSegmentedBeams, object);
    if ((g_moby_group_flags[(*(s32 *)(state + 0xBC)) + g_current_map_index[0] * 16] & 0x80) || ((g_moby_group_flags[(*(s32 *)(state + 0xB0)) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(*(s32 *)(state + 0xB4)) + g_current_map_index[0] * 16] & 0x80))) {
        if ((*(s32 *)(state + 0xC8)) != -1 && (*(s32 *)(state + 0xCC)) != -1) {
            u8 *base = g_moby_l19_array[0];
            if (((*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) & 1) && (((*(u16 *)((((u8 *)(((*(s32 *)(state + 0xCC)) << 8) + (s32)base))) + 0x34)) ^ 1) & 1)) {
                (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
                (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
                (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base)) + 0x24)) + 0x10));
                if ((*(s32 *)(state + 0xCC)) != -1) (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xCC)) << 8) + (s32)base))) + 0x34)) |= 2;
                {
                    u8 *nextBase = g_moby_l19_array[0];
                    (*(u16 *)(((u8 *)(((*(s32 *)(state + 0xCC)) << 8) + (s32)nextBase)) + 0x34)) |= 1;
                    (*(s32 *)(((u8 *)(((*(s32 *)(state + 0xCC)) << 8) + (s32)nextBase)) + 0x98)) = 0;
                }
            }
        }
    }
    if ((g_moby_group_flags[(*(s32 *)(state + 0xB4)) + g_current_map_index[0] * 16] & 0x80) && !(g_moby_group_flags[(*(s32 *)(state + 0xB8)) + g_current_map_index[0] * 16] & 0x80)) {
        u8 *base = g_moby_l19_array[0];
        if ((*(s32 *)(state + 0xC8)) != -1) {
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x98)) = 0;
            protopet_clear_link_minus_one(base + ((*(s32 *)(state + 0xD8)) << 8));
            protopet_clear_link_minus_one((g_moby_l19_array[0] + ((*(s32 *)(state + 0xDC)) << 8)));
        }
    }
    if (!(g_moby_group_flags[(*(s32 *)(state + 0xB8)) + g_current_map_index[0] * 16] & 0x80) && flag_is_third_pending_set(object)) {
        object->unk_BC = 1;
        object->pending_flags &= 0xFB;
        moby_mark_table_entry_flagged((*(s32 *)(state + 0xB8)));
        ref_L19_003DD9D8_02(0);
        if ((*(s32 *)(state + 0xC4)) != -1) {
            u8 *base = g_moby_l19_array[0];
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base)) + 0x24)) + 0x10));
        }
        if ((*(s32 *)(state + 0xC0)) != -1) {
            if ((*(s32 *)(state + 0xD0)) != -1) moby_set_flag_bit((g_moby_l19_array[0] + ((*(s32 *)(state + 0xD0)) << 8)), 1);
            if ((*(s32 *)(state + 0xD4)) != -1) moby_set_flag_bit((g_moby_l19_array[0] + ((*(s32 *)(state + 0xD0)) << 8)), 1);
            ((u8 *)(((*(s32 *)(state + 0xC0)) << 8) + (s32)g_moby_l19_array[0]))[0xBC] = 1;
        }
    }
    if (object->unk_BC && (g_moby_group_flags[(*(s32 *)(state + 0xBC)) + g_current_map_index[0] * 16] & 0x80)) {
        object->unk_BC = 0;
        if ((*(s32 *)(state + 0xC8)) != -1) {
            u8 *base = g_moby_l19_array[0];
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) &= 0xFFFD;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x34)) &= 0xFFFE;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base))) + 0x98)) = (*(s32 *)((*(u8 **)(((u8 *)(((*(s32 *)(state + 0xC8)) << 8) + (s32)base)) + 0x24)) + 0x10));
        }
        if ((*(s32 *)(state + 0xC4)) != -1) {
            u8 *base = g_moby_l19_array[0];
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) |= 2;
            (*(u16 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x34)) |= 1;
            (*(s32 *)((((u8 *)(((*(s32 *)(state + 0xC4)) << 8) + (s32)base))) + 0x98)) = 0;
        }
        if ((*(s32 *)(state + 0xD0)) != -1) moby_set_flag_bit((g_moby_l19_array[0] + ((*(s32 *)(state + 0xD0)) << 8)), 1);
        if ((*(s32 *)(state + 0xD4)) != -1) moby_set_flag_bit((g_moby_l19_array[0] + ((*(s32 *)(state + 0xD0)) << 8)), 1);
        protopet_clear_link_zero((g_moby_l19_array[0] + ((*(s32 *)(state + 0xD8)) << 8)));
        protopet_clear_link_zero((g_moby_l19_array[0] + ((*(s32 *)(state + 0xDC)) << 8)));
    }
    {
        if (!g_trigger_event_flags[3]) {
            int ready;
            u16 *entry;
            Moby *entity;
            ready = 1;
            for (entry = g_group_ptr_table[(*(s32 *)(state + 0xE0))];
            ((*(s32 *)(state + 0xE0)) & 255) != 255 && (*(s32 *)(state + 0xE0)) <= g_max_l19_group_index[0] && entry &&
            ((entry && (s16)entry[-1] >= 0) || entry == g_group_ptr_table[(*(s32 *)(state + 0xE0))]); entry++) {
                entity = g_moby_l19_array[0] + ((*entry & 0x7FFF) << 8);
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
                    for (entry = g_group_ptr_table[StreamGroup(state, i, 0xF0)];
                    (StreamGroup(state, i, 0xF0) & 255) != 255 &&
                    StreamGroup(state, i, 0xF0) <= g_max_l19_group_index[0] && entry &&
                    ((s16)entry[-1] >= 0 || entry == g_group_ptr_table[StreamGroup(state, i, 0xF0)]);
                    entry++) {
                        entity = g_moby_l19_array[0] + ((*entry & 0x7FFF) << 8);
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
                        g_warp_triggered_flags[0] = 1;
                    }
                    moby_mark_table_entry_flagged((*(s32 *)(state + 0xE8)));
                }
            }
        }
    }
}
