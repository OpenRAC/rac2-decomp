/* parts_purchase_npc_update_pal, the PAL copy of UpdatePartsPurchaseNpc: the same C, where the timers and fades take the 50 Hz scale,
   the text ids become 0x132B to 0x132D, and the two blend calls take speed and blend times 1.44f. */
#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/ui.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartsPurchaseNpcUpdateVars {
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
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 unk_124;
} PartsPurchaseNpcUpdateVars;

extern WeaponRow g_weapon_table_l18[];
extern RequestQueue g_request_queue_l18;
extern u8 g_game_flag_table[];
extern int g_object_state_flags_h NOT_SDA;
extern int g_player_bolts;
extern u8 g_has_hypnomatic;
extern u8 g_purchase_level_index NOT_SDA;
extern u8 g_cheats;
extern int g_current_game_mode_l18;
extern int g_weapon_wheel_slot_seven_l18[] __attribute__((sda));
extern u8 *g_cuboids_l18, *g_moby_pool_start_l18;

/* Parts shop keeper: sells the ship part for bolts once the hero holds the other parts, and looks about idly (PAL: 50 Hz timings). */
void parts_purchase_npc_update_pal(Moby *obj)
{
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    PartsPurchaseNpcUpdateVars *state = obj->pvars;
    float speed, yaw, pitch, random_yaw;
    float blend;
    int active;

    moby_reset_matching_effects(obj);
    switch ((*(&obj->state))) {
    case 0:
        if (g_has_hypnomatic)
            goto remove_object;
        if (g_object_state_flags_h & 0x10000)
            moby_set_state(obj, 3, -1);
        else
            moby_set_state(obj, 1, -1);
        moby_reset_vars_defaults(obj);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) && req_push_queue(&g_request_queue_l18, 0x90)) {
            level_apply_index_for_key(obj);
            req_launch_queued(&g_request_queue_l18);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l18[1] = 1;
        if (g_current_game_mode_l18 == GAME_MODE_CUTSCENE) {
            (*(&obj->in_view)) = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            hero_reset_position_and_direction(g_cuboids_l18 + state->cuboid_index * 128 + 0x30,
                              g_cuboids_l18 + state->cuboid_index * 128 + 0x70, 0, 1);
            (*(&obj->in_view)) = 1;
            obj->flags &= ~MOBY_HIDDEN;
            g_weapon_wheel_slot_seven_l18[1] = 0;
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        if (g_game_flag_table[PROGRESS_DISTRIBUTION_FACILITY_SEARCHED] && g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN] && g_game_flag_table[PROGRESS_MOONSTONES_TRADED]) {
            if (g_player_bolts >= (&g_weapon_table_l18[g_purchase_level_index])->price)
                moby_set_state(obj, 5, -1);
            else
                moby_set_state(obj, 4, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            int count = 3;
            if (g_game_flag_table[PROGRESS_DISTRIBUTION_FACILITY_SEARCHED])
                count = 2;
            if (g_game_flag_table[PROGRESS_TRAIN_RAILS_RIDDEN])
                count--;
            if (g_game_flag_table[PROGRESS_MOONSTONES_TRADED])
                count--;
            text_print_localized_formatted(0x132B, count, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        if ((&g_weapon_table_l18[g_item_slot_to_record[ITEM_HYPNOMATIC]])->price < g_player_bolts) {
            moby_set_state(obj, 5, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x132C, (&g_weapon_table_l18[g_item_slot_to_record[ITEM_HYPNOMATIC]])->price, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 5:
        if (g_player_bolts < (&g_weapon_table_l18[g_item_slot_to_record[ITEM_HYPNOMATIC]])->price) {
            module_call_table_handler(150);
            moby_set_state(obj, 4, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x132D, (&g_weapon_table_l18[g_item_slot_to_record[ITEM_HYPNOMATIC]])->price, -1);
            level_apply_index_for_key(obj);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l18, 0x91)) {
                req_launch_queued(&g_request_queue_l18);
                moby_set_state(obj, 6, -1);
                mission_set_done((*(&obj->mission)));
            }
        }
        break;
    case 6:
        if (g_current_game_mode_l18 == GAME_MODE_CUTSCENE) {
            (*(&obj->in_view)) = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        {
            unsigned int timer = obj->state_time;
            unsigned int elapsed = timer++;
            obj->state_time = timer;
            if (elapsed >= 17) {
                g_weapon_wheel_slot_seven_l18[1] = 1;
                if (!game_is_either_mode_two()) {
                    g_weapon_wheel_slot_seven_l18[1] = 0;
                    (*(&obj->in_view)) = 1;
                    obj->flags &= ~MOBY_HIDDEN;
                    if (!g_has_hypnomatic) {
                        g_player_bolts -= (&g_weapon_table_l18[g_purchase_level_index])->price;
                        module_call_table_handler(150);
                        if (state->unk_124 != -1)
                            (*((u8 *)(g_moby_pool_start_l18 + state->unk_124 * 256) + 0xBC)) = 1;
                        give_item(55);
                        moby_handle_request_slot_state(55);
                    }
                    moby_set_state(obj, 7, -1);
                    (*(&obj->in_view)) = 0;
                    obj->flags |= MOBY_HIDDEN;
                }
            }
        }
        break;
    case 7: {
        unsigned int timer = obj->state_time;
        unsigned int elapsed = timer++;
        obj->state_time = timer;
        if (elapsed >= 34) {
            msg_box_show_short_text_id(TEXT_YOU_GOT_THE_HYPNOMATIC, -1);
            subtitle_request_voice_line(0xA11, 0x68);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            MemcardSave(0, -1);
        remove_object:
            DeleteMoby(obj);
            return;
        }
        break;
    }
    }
    if ((*(&obj->state))) {
        if (!(*(&obj->next_seq)) && FastDecTimer(&state->timer_11E)) {
            state->timer_11E = FloatToInt((math_random_float_range(1200, 2400) * 5 + 2) * 0.16666667f);
            if ((*(&obj->next_seq)) != 1)
                anim_start_blended(obj, 1, 0, 8);
        } else if (((*(&obj->anim_flags)) & 2) && (*(&obj->next_seq))) {
            anim_start_blended(obj, 0, 0, 8);
        }
    }
    speed = 0.02f;
    blend = 0.3f;
    active = 0;
    if (!(*(&obj->next_seq))) {
        active = 1;
        if (vec_distance_xy(obj->position, g_hero.motion.pos) < 8 &&
            FastDiffRots(obj->rot[2],
                          fast_arc_tan(g_hero.motion.body_center[0] - obj->position[0],
                                        g_hero.motion.body_center[1] - obj->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                state->timer_114 = 100;
            else
                fast_dec_word_timer(&state->timer_114);
        } else if (state->timer_114) {
            state->timer_114 = 0;
            qcopy_nc(state->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&state->timer_118)) {
            state->timer_118 = FloatToInt((math_random_float_range(180, 300) * 5 + 2) * 0.16666667f);
            random_yaw = FastAddRotations(obj->rot[2], math_random_float_range(-90, 90) * 0.017453294f);
            pitch = math_random_float_range(0, 30);
            vec_build_spherical_offset(state->unk_100, 6, random_yaw, pitch * 0.017453294f);
            FastVecAdd(state->unk_100, state->unk_100, obj->position);
        }
        if (state->timer_114) {
            qcopy_nc(target, g_hero.motion.body_center);
            speed = 0.04f;
            blend = 0.3f;
        } else {
            qcopy_nc(target, state->unk_100);
        }
    }
    if (active) {
        qcopy_nc(position, obj->position);
        position[2] += 2;
        FastVecSub(delta, target, position);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), obj->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (yaw > 1.5707965f)
            yaw = 1.5707965f;
        else if (yaw < -1.5707965f)
            yaw = -1.5707965f;
        if (pitch > 0.52359885f)
            pitch = 0.52359885f;
        else if (pitch < -0.52359885f)
            pitch = -0.52359885f;
        state->pitch = pitch;
        state->unk_68 = yaw * 0.6f;
        state->unk_E8 = yaw * 0.4f;
    }
    if (g_cheats)
        state->unk_70 = 2.75f;
    joint_turn_update(obj, state, 0, speed * 1.44f, blend * 1.44f);
    joint_turn_update(obj, (u8 *)state + 0x80, 1, speed * 1.44f, blend * 1.44f);
}
