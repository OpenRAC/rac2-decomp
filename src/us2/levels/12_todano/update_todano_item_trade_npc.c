#include "common.h"
#include "enums/text_id_us2.h"
#include "moby_classes.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/save.h"
#include "game/ui.h"

#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "pvars/todano_item_trade_npc.h"

extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f;
extern int g_partner_mode_words[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l12[] __attribute__((sda));
extern RequestQueue g_request_queue_l12;
extern char *GetLocalizedString(int);
extern int ui_show_help_short_l00_us2(void *,int);
extern void text_print_localized_formatted(int,int);
extern void msg_box_show_short_text_id_us2(int,int);
/* Inlined, so its 0.3f is a constant loaded at each call rather than a pseudo shared across
   the first call. */
static __inline__ void TurnJoint(void *self, void *joint, int index, float rate) {
    joint_turn_update(self,joint,index,rate,0.3f);
}

/* Updates the item trade NPC (moby class 2001). It spawns a partner object, talks to the hero, and keeps turning its head to follow the hero or look around. (USA v2.00) */
void UpdateTodanoItemTradeNpc_us2(Moby *self) {
    TodanoItemTradeNpcVars *vars = self->pvars;
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float pitch, turn;
    float rate;
    int active;
    Moby *partner;
    moby_reset_matching_effects(self);
    switch (self->state) {
    case 0:
        if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
            partner = CreateMoby(MOBY_CLASS_ARMOR_MAGNETIZER_SHOWN);
            vars->partner = partner;
            if (partner) {
                partner->draw_dist = (u16)self->draw_dist;
                vars->partner[0x30] = self->update_dist;
                ((Moby *)vars->partner)->light = self->light;
                ((Moby *)vars->partner)->glow_color = self->glow_color;
                vars->partner[0x31] = 1;
                refresh_moby_spatial_bounds(vars->partner);
                if (g_object_state_flags_f & 0x200000) moby_set_state(self,2,-1);
                else moby_set_state(self,1,-1);
            }
            moby_reset_vars_defaults(self);
        } else {
            DeleteMoby(self);
            return;
        }
        break;
    case 1:
        if (hero_is_reachable_for_count(self,10,2.5f)) {
            level_apply_index_for_key(self);
            if (req_push_queue(&g_request_queue_l12,0x75)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(self,2,-1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            self->in_view = 1;
            self->flags &= ~MOBY_HIDDEN;
            ((Moby *)vars->partner)->flags &= ~MOBY_HIDDEN;
            vars->partner[0x31] = 1;
            if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
            else moby_set_state(self,3,-1);
        }
        break;
    case 3:
        if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            ui_show_help_short_l00_us2(GetLocalizedString(0x1325),2);
            level_apply_index_for_key(self);
        }
        break;
    case 4:
        if (!g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,3,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_QWARK_FIGURE_FOR_ARMOR_MAGNETIZER,-1);
            level_apply_index_for_key(self);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l12,0x76)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(self,5,-1);
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            self->in_view = 1;
            self->flags &= ~MOBY_HIDDEN;
            DeleteMoby(vars->partner);
            vars->partner = 0;
            if (self->group != 0xFF) moby_set_group_command(self->group,1);
            if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
                g_item_owned_flags[ITEM_QWARK_STATUETTE] = 0;
                g_item_owned_flags[0x69] = 0;
                give_item(ITEM_ARMOR_MAGNETIZER);
                msg_box_show_short_text_id_us2(TEXT_YOU_GOT_THE_ARMOR_MAGNETIZER,-1);
                MemcardSave(0,-1);
                DeleteMoby(self);
                return;
            }
        }
        break;
    }
    if (self->state != 0) {
        if (self->next_seq < 2 && fast_dec_word_timer(&vars->timer11_c)) {
            vars->timer11_c = FloatToInt(math_random_float_range(1200.0f,2400.0f));
            if (self->next_seq != 2) anim_start_blended(self,2,0,10);
        }
        else if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq == math_random_int_below(2))
            anim_start_blended(self,math_random_int_below(2)==0,0,10);
    }
    rate = 0.02f;
    active = 0;
    if (self->next_seq == 0 || self->next_seq == 2) {
        active = 1;
        if (vec_distance_xy(self->position,g_hero.motion.pos) < 8.0f &&
            FastDiffRots(self->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-self->position[0],g_hero.motion.body_center[1]-self->position[1])) < DEG(90)) {
                if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer114 = 120;
                else fast_dec_word_timer(&vars->timer114);
        } else if (vars->timer114) {
            vars->timer114 = 0;
            qcopy(vars->direction,g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer118)) {
            float randomTurn;
            vars->timer118 = FloatToInt(math_random_float_range(180.0f,300.0f));
            randomTurn = FastAddRotations(self->rot[2],math_random_float_range(-90.0f,90.0f)*DEG(1));
            pitch = math_random_float_range(0.0f,30.0f)*DEG(1);
            vec_build_spherical_offset(vars->direction,6.0f,randomTurn,pitch);
            FastVecAdd(vars->direction,vars->direction,self->position);
        }
        if (vars->timer114) {
            qcopy(target,g_hero.motion.body_center);
            rate = 0.04f;
        } else qcopy(target,vars->direction);
    }
    if (active) {
        qcopy(position,self->position);
        position[2] += 2.0f;
        FastVecSub(delta,target,position);
        turn = fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),self->rot[2]);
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
    TurnJoint(self,vars,0,rate);
    TurnJoint(self,(u8 *)vars+0x80,1,rate);
    if (vars->partner) moby_copy_joint_transform_to_object(self,vars->partner,2,0);
}
