#include "common.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/save.h"
#include "game/render.h"

#include "pvars/linked_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l20;
extern Cuboid *g_cuboids_l20;
extern float g_black_fade_l20 MACRO_ADDR;
extern void moby_set_scaled_speed_capped(char *);
extern LevelChunks g_level_chunks_l20 __attribute__((nosda));
extern float g_death_height_l20;
extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern int g_requested_game_mode_l20;
extern int g_current_game_mode_l20;
extern void load_scene_chunk_pal(int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void trooper_legs_destroy_group(s32);
extern void hero_load_state_by_game_mode(int);

/* The platform controller records switch edges and raises its linked platform. */
void UpdateLinkedPlatformController_pal(Moby *moby) {
    LinkedPlatformVars *state = moby->pvars;
    int save_offset;

    if ((u32)g_level_chunks_l20.current < 2) g_death_height_l20 = 85.0f;
    switch (moby->state) {
    case 0: {
        Moby *other_moby;
        save_offset = g_current_map_index * 16;
        state->scene = g_level_chunks_l20.current;
        state->frames = 0;
        state->is_started = 0;
        state->was_started = g_moby_group_flags[state->start_flag + save_offset] >> 7;
        if ((g_moby_group_flags[state->done_flag + save_offset] & 0x80) == 0) {
            state->is_done = 0;
            other_moby = (char *)((state->raised_moby << 8) + (u32)g_moby_pool_start_l20);
            state->raised_start_z = other_moby->position[2];
            other_moby->position[2] += 20.0f;
        } else state->is_done = 1;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1: {
        Moby *other_moby;
        if (state->was_started == 0 &&
            (g_moby_group_flags[state->start_flag + g_current_map_index * 16] & 0x80) != 0 &&
            IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_28) != 0) {
            state->was_started = 1;
            MemcardSave(0, -1);
        }
        if ((u32)g_level_chunks_l20.current == 2) {
            if (state->is_started == 0) {
                if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_60)) {
                    state->is_started = 1;
                    script_queue_keyed_request(state->request_key, -1);
                }
            }
        }
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index_2C) != 0) {
            if (g_moby_group_flags[state->done_flag + g_current_map_index * 16] & 0x80) return;
            moby_mark_table_entry_flagged(state->done_flag);
            if (state->second_watched_moby >= 0)
                moby_set_flag_bit(&g_moby_pool_start_l20[state->second_watched_moby], 1);
            trooper_legs_destroy_group(state->group_50);
            trooper_legs_destroy_group(state->group_54);
            state->scene = 2;
            state->stage = 3;
            moby_set_state(moby, 5, -1);
        }
        if (g_moby_group_flags[state->done_flag + g_current_map_index * 16] & 0x80) return;
        if (g_moby_pool_start_l20[state->lift_moby].command == 1) return;
        if (state->is_done != 0) return;
        other_moby = &g_moby_pool_start_l20[state->first_part];
        if (other_moby != 0 && other_moby->oclass == MOBY_CLASS_MEGACORP_HOVER_TANK &&
            other_moby->state != MOBY_FREE && other_moby->state != MOBY_DELETED) return;
        other_moby = &g_moby_pool_start_l20[state->second_part];
        if (other_moby != 0 && other_moby->oclass == MOBY_CLASS_MEGACORP_HOVER_TANK) {
            int status = other_moby->state;
            if (status != 0xFE && other_moby->state != MOBY_DELETED) return;
        }
        moby_set_state(moby, 7, -1);
        break;
    }
    case 2:
    case 3:
        if (flag_set_first_pending(moby)) state->frames = 104;
        if (!fast_dec_word_timer(&state->frames)) {
            if (moby->state == 2) state->progress = 1.0f - (float)state->frames * 0.008f;
            else state->progress = (float)state->frames * 0.008f;
        } else {
            moby_set_state(moby, state->next_state, -1);
        }
        gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, moby);
        break;
    case 4: {
        Cuboid *other_moby;
        s32 *entry = (s32 *)((u32)state + (state->stage * 4));
        other_moby = &g_cuboids_l20[entry[9]];
        load_scene_chunk_pal(state->scene, state->scene_part);
        moby_mark_table_entry_flagged(state->flag_to_mark);
        hero_reset_position_and_direction_pal(other_moby->position, other_moby->rotation, 0x6F, 1);
        hero_load_state_by_game_mode(0);
        state->next_state = 1;
        g_black_fade_l20 = 1.0f;
        state->progress = 1.0f;
        gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, moby);
        moby_set_state(moby, 6, -1);
        break;
    }
    case 5:
        if (g_requested_game_mode_l20 == -2 && g_current_game_mode_l20 != 2) {
            state->progress = 1.0f;
            gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, moby);
            if (g_moby_pool_start_l20[state->second_watched_moby].state > 0x80)
                moby_set_state(moby, 4, -1);
        }
        state->duration_18++;
        break;
    case 6: {
        if (g_current_game_mode_l20 != 2) {
            g_black_fade_l20 = 1.0f;
            state->progress = 1.0f;
            gfx_add_draw_callback_third((void (*)(void *))moby_set_scaled_speed_capped, moby);
        } else g_black_fade_l20 = 0.0f;
        if (g_current_game_mode_l20 != 2) {
            char *mobys = g_moby_pool_start_l20;
            if (*(u8 *)(mobys + state->watched_moby * 0x100 + 0x20) > 0x80) {
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) &= 0xFFFD;
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) &= 0xFFFD;
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) &= 0xFFBE;
                *(u16 *)(mobys + state->second_actor * 0x100 + 0x34) |= 0x1000;
                {
                    Moby *first = (char *)((state->second_actor << 8) + (u32)mobys);
                    first->collision = first->pclass->collision;
                }
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) &= 0xFFBE;
                *(u16 *)(mobys + state->first_actor * 0x100 + 0x34) |= 0x1000;
                {
                    Moby *second = (char *)((state->first_actor << 8) + (u32)mobys);
                    second->collision = second->pclass->collision;
                }
                g_black_fade_l20 = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        state->duration_18++;
        break;
    }
    case 7: {
        Moby *other_moby;
        if (flag_set_first_pending(moby)) {
            other_moby = &g_moby_pool_start_l20[state->lift_moby];
            other_moby->command = 1;
            {
                int duration = *(int *)((other_moby->pvars) + 0x2C);
                state->is_done = 1;
                state->duration_18 = duration;
                state->duration_78 = duration;
            }
        }
        g_moby_pool_start_l20[state->raised_moby].position[2] =
            state->raised_start_z + ((float)state->duration_18 * 20.0f) / (float)state->duration_78;
        if (fast_dec_word_timer(&state->duration_18)) moby_set_state(moby, 1, -1);
        break;
    }
    }
}
