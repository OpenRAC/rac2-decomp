#include "include_asm.h"

#include "common.h"
#include "pvars/linked_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char *g_group_l20_member_table;
extern char *g_linked_moby_table;
extern float g_hero_timer_trigger_a MACRO_ADDR;
extern void moby_set_scaled_speed_capped(char *);
extern u32 g_level_mode __attribute__((nosda));
extern float g_level_shared_float;
extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern int g_boss_timer;
extern int g_hero_vehicle_mode;
extern int MemcardSave(int, int);
extern void script_queue_keyed_request(int, int);
extern void load_scene_chunk_pal(int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern int IsPointInCuboid(void *, int);
extern void moby_mark_table_entry_flagged(unsigned int);
extern void moby_set_flag_bit(unsigned char *, int);
extern void trooper_legs_destroy_group(s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 flag_set_first_pending(u8 *);
extern int fast_dec_word_timer(int *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void hero_load_state_by_game_mode(int);

/* The platform controller records switch edges and raises its linked platform. */
void UpdateLinkedPlatformController_pal(Moby *object) {
    LinkedPlatformVars *state = object->pvars;
    int frame_offset;

    if (g_level_mode < 2) g_level_shared_float = 85.0f;
    switch (object->state) {
    case 0: {
        char *record;
        frame_offset = g_current_map_index * 16;
        state->scene = g_level_mode;
        state->frames = 0;
        state->is_started = 0;
        state->was_started = g_moby_group_flags[state->start_flag + frame_offset] >> 7;
        if ((g_moby_group_flags[state->done_flag + frame_offset] & 0x80) == 0) {
            state->is_done = 0;
            record = (char *)((state->raised_moby << 8) + (u32)g_group_l20_member_table);
            state->raised_start_z = *(float *)(record + 0x18);
            *(float *)(record + 0x18) += 20.0f;
        } else state->is_done = 1;
        moby_set_state(object, 1, -1);
        break;
    }
    case 1: {
        char *record;
        if (state->was_started == 0 &&
            (g_moby_group_flags[state->start_flag + g_current_map_index * 16] & 0x80) != 0 &&
            IsPointInCuboid((&g_hero.motion), state->cuboid_index_28) != 0) {
            state->was_started = 1;
            MemcardSave(0, -1);
        }
        if (g_level_mode == 2) {
            if (state->is_started == 0) {
                if (IsPointInCuboid((&g_hero.motion), state->cuboid_index_60)) {
                    state->is_started = 1;
                    script_queue_keyed_request(state->request_key, -1);
                }
            }
        }
        if (IsPointInCuboid((&g_hero.motion), state->cuboid_index_2C) != 0) {
            if (g_moby_group_flags[state->done_flag + g_current_map_index * 16] & 0x80) return;
            moby_mark_table_entry_flagged(state->done_flag);
            if (state->second_watched_moby >= 0)
                moby_set_flag_bit((u8 *)g_group_l20_member_table + state->second_watched_moby * 0x100, 1);
            trooper_legs_destroy_group(state->group_50);
            trooper_legs_destroy_group(state->group_54);
            state->scene = 2;
            state->stage = 3;
            moby_set_state(object, 5, -1);
        }
        if (g_moby_group_flags[state->done_flag + g_current_map_index * 16] & 0x80) return;
        if (*(u8 *)(g_group_l20_member_table + state->lift_moby * 0x100 + 0xBC) == 1) return;
        if (state->is_done != 0) return;
        record = g_group_l20_member_table + state->first_part * 0x100;
        if (record != 0 && *(s16 *)(record + 0xAA) == 0xCBC &&
            *(u8 *)(record + 0x20) != 0xFE && *(u8 *)(record + 0x20) != 0xFD) return;
        record = g_group_l20_member_table + state->second_part * 0x100;
        if (record != 0 && *(s16 *)(record + 0xAA) == 0xCBC) {
            int status = *(u8 *)(record + 0x20);
            if (status != 0xFE && *(u8 *)(record + 0x20) != 0xFD) return;
        }
        moby_set_state(object, 7, -1);
        break;
    }
    case 2:
    case 3:
        if (flag_set_first_pending(object)) state->frames = 104;
        if (!fast_dec_word_timer((s32 *)&state->frames)) {
            if (object->state == 2) state->progress = 1.0f - (float)state->frames * 0.008f;
            else state->progress = (float)state->frames * 0.008f;
        } else {
            moby_set_state(object, state->next_state, -1);
        }
        gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, object);
        break;
    case 4: {
        char *record;
        s32 *entry = (s32 *)((u32)state + (state->stage * 4));
        record = g_linked_moby_table + entry[9] * 0x80;
        load_scene_chunk_pal(state->scene, state->scene_part);
        moby_mark_table_entry_flagged(state->flag_to_mark);
        hero_reset_position_and_direction_pal(record + 0x30, record + 0x70, 0x6F, 1);
        hero_load_state_by_game_mode(0);
        state->next_state = 1;
        g_hero_timer_trigger_a = 1.0f;
        state->progress = 1.0f;
        gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, object);
        moby_set_state(object, 6, -1);
        break;
    }
    case 5:
        if (g_boss_timer == -2 && g_hero_vehicle_mode != 2) {
            state->progress = 1.0f;
            gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, object);
            if (*(u8 *)(g_group_l20_member_table + state->second_watched_moby * 0x100 + 0x20) > 0x80)
                moby_set_state(object, 4, -1);
        }
        state->duration_18++;
        break;
    case 6: {
        if (g_hero_vehicle_mode != 2) {
            g_hero_timer_trigger_a = 1.0f;
            state->progress = 1.0f;
            gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, object);
        } else g_hero_timer_trigger_a = 0.0f;
        if (g_hero_vehicle_mode != 2) {
            char *mobys = g_group_l20_member_table;
            if (*(u8 *)(mobys + state->watched_moby * 0x100 + 0x20) > 0x80) {
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) &= 0xFFFD;
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) &= 0xFFFD;
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) &= 0xFFBE;
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) |= 0x1000;
                {
                    char *first = (char *)((state->second_actor << 8) + (u32)mobys);
                    *(int *)(first + 0x98) = *(int *)(*(char **)(first + 0x24) + 0x10);
                }
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) &= 0xFFBE;
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) |= 0x1000;
                {
                    char *second = (char *)((state->first_actor << 8) + (u32)mobys);
                    *(int *)(second + 0x98) = *(int *)(*(char **)(second + 0x24) + 0x10);
                }
                g_hero_timer_trigger_a = 0.0f;
                moby_set_state(object, 3, -1);
            }
        }
        state->duration_18++;
        break;
    }
    case 7: {
        char *record;
        if (flag_set_first_pending(object)) {
            record = g_group_l20_member_table + state->lift_moby * 0x100;
            record[0xBC] = 1;
            {
                int duration = *(int *)(*(char **)(record + 0x68) + 0x2C);
                state->is_done = 1;
                state->duration_18 = duration;
                state->duration_78 = duration;
            }
        }
        *(float *)(g_group_l20_member_table + state->raised_moby * 0x100 + 0x18) =
            state->raised_start_z + ((float)state->duration_18 * 20.0f) / (float)state->duration_78;
        if (fast_dec_word_timer((s32 *)&state->duration_18)) moby_set_state(object, 1, -1);
        break;
    }
    }
}
