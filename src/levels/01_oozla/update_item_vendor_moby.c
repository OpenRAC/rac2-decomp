#include "common.h"
#include "enums/text_id.h"
#include "pvars/oozla_item_vendor.h"
#include "enums/item_id.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/animation.h"
#include "game/ui.h"
#include "game/camera.h"
#include "game/save.h"
#include "globals/player_bolts.h"

extern u8 g_has_tractor_beam[] MACRO_ADDR;
extern u8 g_cheats[] MACRO_ADDR;
extern PlayerBolts g_player_bolts MACRO_ADDR;
extern u8 g_level_flag_byte;
extern WeaponRow g_weapon_table_l01[];
extern RequestQueue g_request_queue_l01;
extern Cuboid *g_cuboids_l01[] MACRO_ADDR;
extern s32 g_current_game_mode_l01 MACRO_ADDR;

/* The word at 0x001B22A8 follows the halfwords this level reads at 0x001B22A0/2/4. Retail keeps
   its store out of every delay slot: only a symbol-plus-offset operand does that, because the
   backend counts it as two instructions, so the word is written as a member of the block. */
extern struct {
    s16 f0, f2, f4, pad6;
    s32 busy;
} D_L01_001B22A0 MACRO_ADDR;

/* Inlined, so its 0.3f is a constant loaded at each call rather than a pseudo shared across
   the first call. */
static __inline__ void TurnJoint(void *moby, void *joint, s32 index, f32 rate)
{
    joint_turn_update(moby, joint, index, rate, 0.3f);
}

/* An item vendor: offers the current item table entry, compares its cost with g_player_bolts, takes
   the cost on purchase and removes itself. */
void UpdateItemVendorMoby(Moby *moby)
{
    u8 target[16] __attribute__((aligned(16)));
    u8 origin[16] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    OozlaItemVendorVars *state = moby->pvars;
    Moby *child;
    Cuboid *record;
    f32 turnRate, angle, yaw, pitch;
    s32 active;
    u64 flag;

    cutscene_scale_joint_of_class(moby, 0, 0xB1A, 2.5f);
    switch (moby->state) {
    case 0:
        if (g_has_tractor_beam[0])
            goto remove_self;
        flag = g_level_flag_byte;
        if (flag >> 7) {
            if (g_player_bolts.bolts < (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price)
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        moby_reset_vars_defaults(moby);
        child = CreateMoby(0xD7E /* moby class 3454 */);
        state->child = child;
        if (child) {
            child->update_dist = moby->update_dist;
            state->child->draw_dist = moby->draw_dist;
            state->child->in_view = 1;
            refresh_moby_spatial_bounds(state->child);
            moby_copy_hero_light(state->child);
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid) && req_push_queue(&g_request_queue_l01, 0x27)) {
            level_apply_index_for_key(moby);
            req_launch_queued(&g_request_queue_l01);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        g_weapon_wheel_slot_six_l01.busy = 1;
        if (g_current_game_mode_l01 == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
            if (g_current_game_mode_l01 == 2) {
                state->child->flags |= MOBY_HIDDEN;
                state->child->in_view = 0;
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_six_l01.busy = 0;
            record = &g_cuboids_l01[0][state->cuboid];
            hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            state->child->flags &= ~MOBY_HIDDEN;
            state->child->in_view = 1;
            if (g_player_bolts.bolts < (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price)
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if ((&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price < g_player_bolts.bolts) {
            moby_set_state(moby, 4, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_FOR_THE_TRACTOR_BEAM, (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        if (g_player_bolts.bolts < (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price) {
            module_call_table_handler(180);
            moby_set_state(moby, 3, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(TEXT_BUY_TRACTOR_BEAM_FOR_BOLTS, (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price, -1);
            level_apply_index_for_key(moby);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l01, 40)) {
                req_launch_queued(&g_request_queue_l01);
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_six_l01.busy = 1;
        if (g_current_game_mode_l01 == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
            if (g_current_game_mode_l01 == 2) {
                state->child->flags |= MOBY_HIDDEN;
                state->child->in_view = 0;
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_six_l01.busy = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            state->child->flags &= ~MOBY_HIDDEN;
            state->child->in_view = 1;
            moby_set_group_command(moby->group, 1);
            if (!g_has_tractor_beam[0]) {
                g_player_bolts.bolts = g_player_bolts.bolts - (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TRACTOR_BEAM]])->price;
                module_call_table_handler(180);
                give_item(ITEM_TRACTOR_BEAM);
                moby_handle_request_slot_state(ITEM_TRACTOR_BEAM);
                msg_box_show_short_text_id(TEXT_YOU_GOT_THE_TRACTOR_BEAM, -1);
                subtitle_request_voice_line(0x9BC, 19);
                if (state->camera != -1)
                    cam_lock_entry(state->camera);
                MemcardSave(0, -1);
                if (state->child) {
                    DeleteMoby(state->child);
                    state->child = 0;
                }
remove_self:
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    if (moby->state) {
        if (!moby->next_seq && FastDecTimer(&state->anim_timer)) {
            state->anim_timer = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq) {
            anim_start_blended(moby, 0, 0, 10);
        }
    }
    turnRate = 0.02f;
    active = 0;
    if (!moby->next_seq) {
        active = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                                                   g_hero.motion.body_center[1] - moby->position[1])) < DEG(90)) {
            if (0.01f < FastVecLength(g_hero.motion.displacement))
                state->hero_look_timer = 120;
            else
                fast_dec_word_timer(&state->hero_look_timer);
        } else if (state->hero_look_timer) {
            state->hero_look_timer = 0;
            qcopy(state->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&state->look_timer)) {
            state->look_timer = FloatToInt(math_random_float_range(180.0f, 300.0f));
            angle = FastAddRotations(moby->rot[2], math_random_float_range(-90.0f, 90.0f) * DEG(1));
            vec_build_spherical_offset(state->look_target, 6.0f, angle, math_random_float_range(0.0f, 30.0f) * DEG(1));
            FastVecAdd(state->look_target, state->look_target, moby->position);
        }
        if (state->hero_look_timer) {
            qcopy(target, g_hero.motion.body_center);
            turnRate = 0.04f;
        } else {
            qcopy(target, state->look_target);
        }
    }
    if (active) {
        qcopy(origin, moby->position);
        ((f32 *)origin)[2] += 2.0f;
        FastVecSub(delta, target, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (DEG(90) < yaw)
            yaw = DEG(90);
        else if (yaw < -DEG(90))
            yaw = -DEG(90);
        if (DEG(10) < pitch)
            pitch = DEG(10);
        else if (pitch < -DEG(10))
            pitch = -DEG(10);
        state->head_turn.goal[1] = pitch;
        state->head_turn.goal[2] = yaw * 0.6f;
        state->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        state->head_turn.scale = 2.75f;
    TurnJoint(moby, &state->head_turn, 0, turnRate);
    TurnJoint(moby, &state->neck_turn, 1, turnRate);
    if (state->child)
        moby_copy_joint_transform_to_object(moby, state->child, 2, 0);
}
