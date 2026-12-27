#include "common.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/save.h"

/* item_trader_npc_update_us2, the USA v2.00 copy of UpdateItemTraderNpc: the same C, where the
   five message ids change and case 4 also sets g_game_flag_table[PROGRESS_CRYSTALS_RETURNED] once the item is bought. */
#include "structs/pad.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ItemTraderNpcUpdateVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 pitch;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x74];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 timer_11E;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
} ItemTraderNpcUpdateVars;

extern s32 g_current_game_mode_l08[] __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));

typedef struct L08Thing {
    u8 pad[0xAA];
    s16 kind;
} L08Thing;

extern void mystic_handle_entity_list(L08Thing *);
extern void text_print_localized_formatted(int, ...);
extern void STUB_printf(const char *, ...);

/* One 0x100-byte entity of the table at g_moby_pool_start_l08. */
extern Moby *g_moby_pool_start_l08 MACRO_ADDR;

extern PlayerStats g_player_stats __attribute__((sda));
extern u8 g_mystic_state[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l08[] __attribute__((sda));
extern int g_level_frame_count_l08 MACRO_ADDR;
extern int g_saved_entity_count MACRO_ADDR;
extern int g_player_bolts MACRO_ADDR;
extern u8 g_game_flag_table[];
extern int g_mystic_prices[];
extern RequestQueue g_request_queue_l08;
extern char g_str_mystic_debug[];

/* An interaction state machine at byte 0x20: offers an item for its price while
   the quantity at g_player_stats+0x1A covers it, then buys the remaining quantity back
   at 1000 (10000 with the flag at g_player_stats+0xA) each; afterwards aims the head at the hero. */
void item_trader_npc_update_us2(Moby *self)
{
    float dest[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    ItemTraderNpcUpdateVars *data = self->pvars;
    int bolt_multiplier, active;
    float speed, yaw, pitch, angle;
    float blend = 0.3f;

    mystic_handle_entity_list((L08Thing *)self);
    if (g_current_game_mode_l08[0] == 6) {
        self->in_view = 0;
        self->flags |= 1;
        self->rot[1] = -PI;
    } else {
        self->in_view = 1;
        self->rot[1] = 0;
        self->flags &= 0xFFFE;
    }
    if (g_level_frame_count_l08 == 5)
        level_get_saved_count();
    switch (self->state) {
    case 0:
        if (!g_game_flag_table[PROGRESS_CRYSTALS_RETURNED])
            moby_disable_object_list_flags();
        else if (data->unk_124 != -1) {
            DeleteMoby(&g_moby_pool_start_l08[data->unk_124]);
            data->unk_124 = -1;
        }
        level_get_saved_count();
        moby_reset_vars_defaults(self);
        if (g_game_flag_table[PROGRESS_CRYSTALS_RETURNED]) {
            if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) <= 0)
                moby_set_state(self, 6, -1);
            else
                moby_set_state(self, 7, -1);
        } else if (g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND]) {
            if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
                moby_set_state(self, 3, -1);
            else
                moby_set_state(self, 4, -1);
        } else
            moby_set_state(self, 1, -1);
        break;
    case 1:
        if (hero_is_reachable_for_count(self, 10, 2.5f)) {
            level_apply_index_for_key(self);
            if (req_push_queue(&g_request_queue_l08, 0x59)) {
                g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND] = 1;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(self, 2, -1);
            }
        }
        break;
    case 2:
        if (g_current_game_mode_l08[0] == 2) {
            self->in_view = 0;
            self->flags |= 1;
        }
        if (data->unk_124 != -1 && g_current_game_mode_l08[0] == 2) {
            g_moby_pool_start_l08[data->unk_124].flags |= 1;
            g_moby_pool_start_l08[data->unk_124].in_view = 0;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            self->in_view = 1;
            self->flags &= 0xFFFE;
            if (data->unk_124 != -1) {
                g_moby_pool_start_l08[data->unk_124].flags &= 0xFFFE;
                g_moby_pool_start_l08[data->unk_124].in_view = 1;
            }
            if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
                moby_set_state(self, 3, -1);
            else
                moby_set_state(self, 4, -1);
        }
        break;
    case 3:
        if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) >= (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
            moby_set_state(self, 4, -1);
        else if (hero_is_reachable_for_count(self, 10, 2.5f)) {
            text_print_localized_formatted(0x12F6, (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]), -1);
            level_apply_index_for_key(self);
        }
        break;
    case 4:
        if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) < (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]))
            moby_set_state(self, 3, -1);
        else if (hero_is_reachable_for_count(self, 10, 2.5f)) {
            text_print_localized_formatted(0x12E8, (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]), -1);
            level_apply_index_for_key(self);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l08, 0x5A);
                (*(s16 *)((u8 *)&g_player_stats + 0x1A)) -= (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2]);
                g_game_flag_table[PROGRESS_CRYSTALS_RETURNED] = 1;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(self, 5, -1);
            }
        }
        break;
    case 5:
        if (g_current_game_mode_l08[0] == 2) {
            self->in_view = 0;
            self->flags |= 1;
        }
        if (data->unk_124 != -1 && g_current_game_mode_l08[0] == 2) {
            DeleteMoby(&g_moby_pool_start_l08[data->unk_124]);
            data->unk_124 = -1;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            self->in_view = 1;
            self->flags &= 0xFFFE;
            if (self->group != MOBY_NO_GROUP)
                moby_set_byte_on_group(self->group, 1);
            g_game_flag_table[PROGRESS_CRYSTALS_RETURNED] = 1;
            moby_restore_object_list_flags();
            STUB_printf(g_str_mystic_debug);
            if (data->unk_124 != -1) {
                DeleteMoby(&g_moby_pool_start_l08[data->unk_124]);
                data->unk_124 = -1;
            }
            if (data->unk_120 != -1)
                g_moby_pool_start_l08[data->unk_120].command = 1;
            MemcardSave(0, -1);
            if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) <= 0)
                moby_set_state(self, 6, -1);
            else
                moby_set_state(self, 7, -1);
        }
        break;
    case 6:
        if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) > 0)
            moby_set_state(self, 7, -1);
        else if (hero_is_reachable_for_count(self, 10, 2.5f)) {
            if (!g_saved_entity_count)
                text_print_localized_formatted(0x1322, 0, -1);
            else
                text_print_localized_formatted(0x12F9, -1);
            level_apply_index_for_key(self);
        }
        break;
    case 7:
        if ((*(s16 *)((u8 *)&g_player_stats + 0x1A)) <= 0)
            moby_set_state(self, 6, -1);
        else {
            bolt_multiplier = g_player_stats.enabled ? 10 : 1;
            if (hero_is_reachable_for_count(self, 10, 2.5f)) {
                bolt_multiplier *= 1000;
                text_print_localized_formatted(0x12E9, (*(s16 *)((u8 *)&g_player_stats + 0x1A)), (*(s16 *)((u8 *)&g_player_stats + 0x1A)) * bolt_multiplier, -1);
                level_apply_index_for_key(self);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    level_get_saved_count();
                    g_player_bolts += (*(s16 *)((u8 *)&g_player_stats + 0x1A)) * bolt_multiplier;
                    snd_play_from_class_bank(0, 0, self, math_random_int_range(13, 17));
                    (*(s16 *)((u8 *)&g_player_stats + 0x1A)) = 0;
                    module_call_table_handler(180);
                    moby_set_state(self, 8, -1);
                }
            }
        }
        break;
    case 8:
        self->state_time++;
        if (self->state_time > 0x7FF8)
            self->state_time = 0x7FF8;
        if (self->state_time > 40 && self->state_time < 90 && self->state_time % 4 == 0)
            snd_play_from_class_bank(0, 0, self, math_random_int_range(13, 17));
        if (hero_is_reachable_for_count(self, 10, 2.5f))
            text_print_localized_formatted(0x1322, g_saved_entity_count, -1);
        else
            moby_set_state(self, 6, -1);
        break;
    }
    if (self->state) {
        if (self->next_seq == 1 && FastDecTimer(&data->timer_11E)) {
            data->timer_11E = FloatToInt(math_random_float_range(1200, 2400));
            if (self->next_seq != 2)
                anim_start_blended(self, 2, 0, 10);
        } else if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq != 1)
            anim_start_blended(self, 1, 0, 10);
    }
    speed = 0.02f;
    active = 0;
    if (self->next_seq == 1) {
        active = 1;
        if (vec_distance_xy(self->position, g_hero.motion.pos) < 8 &&
            FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - self->position[0],
                                                       g_hero.motion.body_center[1] - self->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                data->timer_114 = 120;
            else
                fast_dec_word_timer(&data->timer_114);
        } else if (data->timer_114) {
            data->timer_114 = 0;
            qcopy(data->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&data->timer_118)) {
            data->timer_118 = FloatToInt(math_random_float_range(180, 300));
            angle = FastAddRotations(self->rot[2], math_random_float_range(-90, 90) * DEG(1));
            pitch = math_random_float_range(0, 30) * DEG(1);
            vec_build_spherical_offset(data->unk_100, 6, angle, pitch);
            FastVecAdd(data->unk_100, data->unk_100, self->position);
        }
        if (data->timer_114) {
            qcopy(dest, g_hero.motion.body_center);
            speed = 0.04f;
        } else
            qcopy(dest, data->unk_100);
    }
    if (active) {
        qcopy(pos, self->position);
        pos[2] += 2;
        FastVecSub(delta, dest, pos);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), self->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (yaw > DEG(90))
            yaw = DEG(90);
        else if (yaw < -DEG(90))
            yaw = -DEG(90);
        if (pitch > DEG(30))
            pitch = DEG(30);
        else if (pitch < -DEG(30))
            pitch = -DEG(30);
        data->pitch = pitch;
        data->unk_68 = yaw * 0.6f;
        data->unk_E8 = yaw * 0.4f;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        data->unk_70 = 2.75f;
    joint_turn_update(self, data, 0, speed, blend);
    joint_turn_update(self, (u8 *)data + 0x80, 1, speed, blend);
}
