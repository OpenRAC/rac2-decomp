#include "common.h"
#include "enums/text_id_pal.h"
#include "moby_classes.h"
#include "globals/request_queue.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/save.h"
#include "game/ui.h"

/* UpdateTodanoItemTradeNpc_pal, the PAL copy of UpdateTodanoItemTradeNpc: the same C, where the timers run at 50 Hz,
   the turn rates are multiplied by 1.44f (6/5 squared) and the 0.3f becomes a variable set beside rate. */

#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "pvars/todano_item_trade_npc.h"
#include "pal_units.h"

extern void anim_start_blended_pal(void *, s32, s32, s32);
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f;
extern int g_partner_mode_words[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l12[] __attribute__((sda));
extern RequestQueue g_request_queue_l12;
extern char *GetLocalizedString(int);
extern int ui_show_help_short_l00_pal(void *,int);
extern void text_print_localized_formatted(int,int);
extern void msg_box_show_short_text_id_pal(int,int);
static __inline__ void TurnJoint(void *self, void *joint, int index, float rate, float damping) {
    joint_turn_update(self,joint,index,rate*1.44f,damping*1.44f);
}

/* Updates the item trade NPC: creates its partner object, offers the trade and hands over the item, and turns its head and joints toward the hero or random directions (PAL: 50 Hz timers). */
void UpdateTodanoItemTradeNpc_pal(Moby *moby) {
    TodanoItemTradeNpcVars *vars = moby->pvars;
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float pitch, turn;
    float rate, damping;
    int active;
    Moby *partner;
    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
            partner = CreateMoby(MOBY_CLASS_ARMOR_MAGNETIZER_SHOWN);
            vars->partner = partner;
            if (partner) {
                partner->draw_dist = (u16)moby->draw_dist;
                vars->partner[0x30] = moby->update_dist;
                ((Moby *)vars->partner)->light = moby->light;
                ((Moby *)vars->partner)->glow_color = moby->glow_color;
                vars->partner[0x31] = 1;
                refresh_moby_spatial_bounds(vars->partner);
                if (g_object_state_flags_f & 0x200000) moby_set_state(moby,2,-1);
                else moby_set_state(moby,1,-1);
            }
            moby_reset_vars_defaults(moby);
        } else {
            DeleteMoby(moby);
            return;
        }
        break;
    case 1:
        if (hero_is_reachable_for_count(moby,10,2.5f)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l12,0x75)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(moby,2,-1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            moby->in_view = 0;
            {
                u16 flags = moby->flags | MOBY_HIDDEN;
                int partner_mode = g_partner_mode_words[1];
                moby->flags = flags;
                if (partner_mode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            ((Moby *)vars->partner)->flags &= ~MOBY_HIDDEN;
            vars->partner[0x31] = 1;
            if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(moby,4,-1);
            else moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(moby,4,-1);
        else if (hero_is_reachable_for_count(moby,10,2.5f)) {
            ui_show_help_short_l00_pal(GetLocalizedString(TEXT_YOU_NEED_THE_QWARK_FIGURE),2);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        if (!g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(moby,3,-1);
        else if (hero_is_reachable_for_count(moby,10,2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_QWARK_FIGURE_FOR_ARMOR_MAGNETIZER,-1);
            level_apply_index_for_key(moby);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l12,0x76)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(moby,5,-1);
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            moby->in_view = 0;
            {
                u16 flags = moby->flags | MOBY_HIDDEN;
                int partner_mode = g_partner_mode_words[1];
                moby->flags = flags;
                if (partner_mode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            DeleteMoby(vars->partner);
            vars->partner = 0;
            if (moby->group != MOBY_NO_GROUP) moby_set_group_command(moby->group,1);
            if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
                g_item_owned_flags[ITEM_QWARK_STATUETTE] = 0;
                g_item_owned_flags[0x69] = 0;
                give_item(ITEM_ARMOR_MAGNETIZER);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_THE_ARMOR_MAGNETIZER,-1);
                MemcardSave(0,-1);
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    if (moby->state != 0) {
        if (moby->next_seq < 2 && fast_dec_word_timer(&vars->timer11_c)) {
            vars->timer11_c = FloatToInt(((math_random_float_range(1200.0f,2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
            if (moby->next_seq != 2) anim_start_blended_pal(moby,2,0,8);
        }
        else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq == math_random_int_below(2))
            anim_start_blended_pal(moby,math_random_int_below(2)==0,0,8);
    }
    rate = 0.02f;
    damping = 0.3f;
    active = 0;
    if (moby->next_seq == 0 || moby->next_seq == 2) {
        active = 1;
        if (vec_distance_xy(moby->position,g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-moby->position[0],g_hero.motion.body_center[1]-moby->position[1])) < 1.5707965f) {
                if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer114 = 100;
                else fast_dec_word_timer(&vars->timer114);
        } else if (vars->timer114) {
            vars->timer114 = 0;
            qcopy(vars->direction,g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer118)) {
            float random_turn;
            vars->timer118 = FloatToInt(((math_random_float_range(180.0f,300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            random_turn = FastAddRotations(moby->rot[2],math_random_float_range(-90.0f,90.0f)*0.017453294f);
            pitch = math_random_float_range(0.0f,30.0f)*0.017453294f;
            vec_build_spherical_offset(vars->direction,6.0f,random_turn,pitch);
            FastVecAdd(vars->direction,vars->direction,moby->position);
        }
        if (vars->timer114) {
            qcopy(target,g_hero.motion.body_center);
            rate = 0.04f;
            damping = 0.3f;
        } else qcopy(target,vars->direction);
    }
    if (active) {
        qcopy(position,moby->position);
        position[2] += 2.0f;
        FastVecSub(delta,target,position);
        turn = fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta),delta[2]);
        if (turn > DEG(90)) turn = DEG(90);
        else if (turn < -DEG(90)) turn = -DEG(90);
        if (pitch > DEG(30)) pitch = DEG(30);
        else if (pitch < -DEG(30)) pitch = -DEG(30);
        *(float *)((u8 *)vars+0x64) = pitch;
        *(float *)((u8 *)vars+0x68) = turn*0.6f;
        *(float *)((u8 *)vars+0xE8) = turn*0.4f;
    }
    if (g_cheats) *(float *)((u8 *)vars+0x70) = 2.75f;
    TurnJoint(moby,vars,0,rate,damping);
    TurnJoint(moby,(u8 *)vars+0x80,1,rate,damping);
    if (vars->partner) moby_copy_joint_transform_to_object(moby,vars->partner,2,0);
}
