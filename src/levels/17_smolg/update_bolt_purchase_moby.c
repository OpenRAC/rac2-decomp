#include "common.h"
#include "enums/text_id.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/pad.h"
#include "pvars/bolt_purchase.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"
#include "game/audio.h"
#include "globals/vendor_price_table.h"

/* An offset from a macro-addressed symbol is two words long and never fills a
   delay slot, while a bare macro-addressed scalar can. Retail shows both. */
extern u8 g_visited_snivelak[] MACRO_ADDR, g_str_debug_message_l17[] MACRO_ADDR, g_cheats MACRO_ADDR;
#define D_001A7BDA D_001A7BD8[2]
#define g_price_use_high_flag D_L17_001A7C88[7]
extern s32 g_weapon_wheel_slot_seven_l17[] MACRO_ADDR;
#define BUSY D_L17_001B2964[1]

extern s32 g_object_state_flags_g NOT_SDA;
extern s32 g_player_bolts MACRO_ADDR; /* the player's bolts */
extern s32 g_current_game_mode_l17 MACRO_ADDR, g_cuboids_l17 MACRO_ADDR, g_moby_pool_start_l17 MACRO_ADDR;
extern RequestQueue g_request_queue_l17;

extern VendorPriceTable g_vendor_price_table_l17;
extern s32 g_vendor_price_low NOT_SDA, g_vendor_price_high NOT_SDA;
#define PRICE_LT(m) (g_price_use_high_flag ? (m) < g_vendor_price_high : (m) < g_vendor_price_low)

/* A constant rate reaches the argument register directly, so each call loads it again. */
static inline void update_joint(s32 obj, s32 joint, s32 index, float speed, float rate) {
    joint_turn_update(obj, joint, index, speed, rate);
}

/* Runs a machine that sells something for bolts: it checks the price, takes the bolts and
   gives the item, while its head follows the player. */
void UpdateBoltPurchaseMoby(Moby *obj) {
    Vec4 target, raised, delta;
    s32 data = (s32)obj->pvars, active;
    float speed, yaw, pitch, ang;

    moby_reset_matching_effects(obj);
    switch (obj->state) {
    case 0:
        if (g_visited_damosel) goto destroy;
        if (g_object_state_flags_g & 0x200) {
            s32 bolts = g_player_bolts;
            if (PRICE_LT(bolts)) moby_set_state(obj, 3, -1);
            else moby_set_state(obj, 4, -1);
        } else {
            moby_set_state(obj, 1, -1);
        }
        moby_reset_vars_defaults(obj);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, ((BoltPurchaseVars *)data)->cuboid_index) && req_push_queue(&g_request_queue_l17, 0x89)) {
            level_apply_index_for_key(obj);
            req_launch_queued(&g_request_queue_l17);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        BUSY = 1;
        if (g_current_game_mode_l17 == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            BUSY = 0;
            {
                s32 p = g_cuboids_l17 + (((BoltPurchaseVars *)data)->cuboid_index << 7);
                hero_reset_position_and_direction(p + 0x30, p + 0x70, 0, 1);
            }
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            {
                s32 bolts = g_player_bolts;
                if (PRICE_LT(bolts)) moby_set_state(obj, 3, -1);
                else moby_set_state(obj, 4, -1);
            }
        }
        break;
    case 3:
        {
            s32 bolts = g_player_bolts;
            if (g_price_use_high_flag ? g_vendor_price_table_l17.price_high < bolts : g_vendor_price_table_l17.price < bolts) {
                moby_set_state(obj, 4, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 4.f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_FOR_TELESCREEN_TRANSMISSION, g_price_use_high_flag ? g_vendor_price_table_l17.price_high : g_vendor_price_table_l17.price, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        {
            s32 bolts = g_player_bolts;
            if (g_price_use_high_flag ? bolts < g_vendor_price_table_l17.price_high : bolts < g_vendor_price_table_l17.price) {
                module_call_table_handler(180);
                moby_set_state(obj, 3, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 4.f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(TEXT_BUY_TELESCREEN_TRANSMISSION_FOR_BOLTS, g_price_use_high_flag ? g_vendor_price_table_l17.price_high : g_vendor_price_table_l17.price, -1);
            level_apply_index_for_key(obj);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l17, 0x8a)) {
                req_push_queue(&g_request_queue_l17, 0x12);
                req_push_queue(&g_request_queue_l17, 0x8b);
                req_launch_queued(&g_request_queue_l17);
                moby_set_state(obj, 5, -1);
            }
        }
        break;
    case 5:
        BUSY = 1;
        if (g_current_game_mode_l17 == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            BUSY = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            if (!g_visited_damosel) {
                {
                    s32 bolts = g_player_bolts;
                    g_player_bolts = bolts - (g_price_use_high_flag ? g_vendor_price_high : g_vendor_price_low);
                }
                module_call_table_handler(180);
                moby_mark_flag_and_append_to_list(0x12);
                snd_play_indexed(0x12);
                if (((BoltPurchaseVars *)data)->linked_moby != -1) *(u8 *)(((((BoltPurchaseVars *)data)->linked_moby << 8) + g_moby_pool_start_l17) + 0xbc) = 1;
                MemcardSave(0, -1);
destroy:
                DeleteMoby(obj);
                return;
            }
        }
        break;
    }

    if (obj->state) {
        if (!obj->next_seq && FastDecTimer(&((BoltPurchaseVars *)data)->idle_delay))
            ((BoltPurchaseVars *)data)->idle_delay = FloatToInt(math_random_float_range(1200.f, 2400.f));
        else if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq)
            anim_start_blended(obj, 0, 0, 10);
    }

    speed = .02f;
    active = 0;
    if (!obj->next_seq) {
        active = 1;
        if (vec_distance_xy(obj->position, g_hero.motion.pos) < 8.f
            && FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - obj->position[0],
                                                         g_hero.motion.body_center[1] - obj->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > .01f) ((BoltPurchaseVars *)data)->look_frames = 120;
            else fast_dec_word_timer(&((BoltPurchaseVars *)data)->look_frames);
        } else if (((BoltPurchaseVars *)data)->look_frames) {
            ((BoltPurchaseVars *)data)->look_frames = 0;
            qcopy((void *)((BoltPurchaseVars *)data)->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&((BoltPurchaseVars *)data)->look_delay)) {
            ((BoltPurchaseVars *)data)->look_delay = FloatToInt(math_random_float_range(180.f, 300.f));
            ang = FastAddRotations(obj->rot[2], math_random_float_range(-90.f, 90.f) * DEG(1));
            pitch = math_random_float_range(0.f, 30.f) * DEG(1);
            vec_build_spherical_offset(((BoltPurchaseVars *)data)->unk_100, 6.f, ang, pitch);
            FastVecAdd(((BoltPurchaseVars *)data)->unk_100, ((BoltPurchaseVars *)data)->unk_100, obj->position);
        }
        if (((BoltPurchaseVars *)data)->look_frames) {
            qcopy(&target, g_hero.motion.body_center);
            speed = .04f;
        } else {
            qcopy(&target, (void *)((BoltPurchaseVars *)data)->unk_100);
        }
    }

    if (active) {
        qcopy(&raised, obj->position);
        raised.f[2] += 2.f;
        FastVecSub(&delta, &target, &raised);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), obj->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > DEG(90)) yaw = DEG(90);
        else if (yaw < -DEG(90)) yaw = -DEG(90);
        if (pitch > .52359885f) pitch = .52359885f;
        else if (pitch < -.52359885f) pitch = -.52359885f;
        ((BoltPurchaseVars *)data)->head_turn.goal[1] = pitch;
        ((BoltPurchaseVars *)data)->head_turn.goal[2] = yaw * .6f;
        ((BoltPurchaseVars *)data)->neck_turn.goal[2] = yaw * .4f;
    }

    if (g_cheats) ((BoltPurchaseVars *)data)->head_turn.scale = 2.75f;
    update_joint(obj, data, 0, speed, .3f);
    update_joint(obj, data + 0x80, 1, speed, .3f);
}
