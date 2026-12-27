#include "common.h"
#include "globals/request_queue.h"
#include "units.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/save.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/text.h"
#include "structs/pad.h"
#include "globals/item_price_table.h"
/* item_seller_update_pal, the PAL copy of item_seller_update: the same C, where the text ids 0x27D5/0x27D6 become
   0x1327/0x1328, the delays 180, 120 and one 10 become 150, 100 and 8, both random timers take the 50 Hz scale,
   and the joint speed and rate (now a local) are scaled by 1.44. */
#include "pvars/item_seller.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 g_item_seller_busy MACRO_ADDR, g_item_seller_flags[] MACRO_ADDR, g_item_seller_done_flag MACRO_ADDR;
extern u8 g_str_debug_message_l14[] MACRO_ADDR, g_cheats MACRO_ADDR;
extern s32 g_weapon_wheel_slot_seven_l14[] MACRO_ADDR;

extern s32 g_player_bolts MACRO_ADDR; /* the player's bolts */
extern s32 g_current_game_mode_l14 MACRO_ADDR;
extern RequestQueue g_request_queue_l14;
extern char g_scene_played_bits[];

extern ItemPriceTable g_item_l14_price_table;
extern s32 g_item_price_low NOT_SDA, g_item_price_high NOT_SDA;
#define PRICE_LT(m) (D_L14_001A7C88[7] ? (m) < g_item_price_high : (m) < g_item_price_low)

extern void cutscene_scale_joint_of_class(s32, s32, s32, float);
extern s8 *moby_get_or_create_linked(s32);

static inline void update_joint(s32 obj, s32 joint, s32 index, float speed, float rate) {
    joint_turn_update(obj, joint, index, speed, rate);
}

/* Item seller: waits for the hero, offers the item for bolts, takes the payment and hands the item over, while its head and eyes follow the hero or wander (PAL: 50 Hz timings). */
void item_seller_update_pal(Moby *moby) {
    Vec4 target, raised, delta;
    s32 vars = (s32)moby->pvars, request_table;
    float speed, rate, yaw, pitch, aim_yaw;

    cutscene_scale_joint_of_class(moby, 0, 0x11D3, 2.5f);
    switch (moby->state) {
    case 0:
        ((ItemSellerVars *)vars)->existing = 0;
        if (g_item_seller_busy || g_item_seller_flags[1] || (request_table = (s32)g_scene_played_bits, *(s32 *)(request_table + 0x7C) < 0)) {
            DeleteMoby(moby);
            return;
        }
        moby_reset_vars_defaults(moby);
        if (*(s32 *)(request_table + 0x7C) & 0x40000000) {
            if (moby_get_or_create_linked(moby)) moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            level_apply_index_for_key(moby);
            if (req_push_queue(&g_request_queue_l14, 0x7E)) {
                req_launch_queued(&g_request_queue_l14);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l14[1] = 1;
        if (g_current_game_mode_l14 == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            moby->rot[2] = FastAddRotations(moby->rot[2], PI);
            g_weapon_wheel_slot_seven_l14[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (moby_get_or_create_linked(moby)) {
                if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
                {
                    s32 bolt_count = g_player_bolts;
                    if (PRICE_LT(bolt_count)) moby_set_state(moby, 3, -1);
                    else moby_set_state(moby, 4, -1);
                }
            }
        }
        break;
    case 3:
        {
            s32 bolt_count = g_player_bolts;
            if (g_str_debug_message_l14[7] ? g_item_l14_price_table.price_high <= bolt_count : g_item_l14_price_table.price <= bolt_count) {
                moby_set_state(moby, 4, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x1327, g_str_debug_message_l14[7] ? g_item_l14_price_table.price_high : g_item_l14_price_table.price, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        {
            s32 bolt_count = g_player_bolts;
            if (g_str_debug_message_l14[7] ? bolt_count < g_item_l14_price_table.price_high : bolt_count < g_item_l14_price_table.price) {
                module_call_table_handler(150);
                moby_set_state(moby, 3, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x1328, g_str_debug_message_l14[7] ? g_item_l14_price_table.price_high : g_item_l14_price_table.price, -1);
            level_apply_index_for_key(moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                {
                    s32 bolt_count = g_player_bolts;
                    g_player_bolts = bolt_count - (g_str_debug_message_l14[7] ? g_item_l14_price_table.price_high : g_item_l14_price_table.price);
                }
                if (req_push_queue(&g_request_queue_l14, 0x7f)) {
                    req_launch_queued(&g_request_queue_l14);
                    moby_set_state(moby, 5, -1);
                }
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_seven_l14[1] = 1;
        if (g_current_game_mode_l14 == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (((ItemSellerVars *)vars)->existing && g_current_game_mode_l14 == 2) {
            *(u16 *)(((ItemSellerVars *)vars)->existing + 0x34) |= 1;
            *(u8 *)(((ItemSellerVars *)vars)->existing + 0x31) = 0;
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l14[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (moby->group != 0xff) moby_set_byte_on_group(moby->group, 1);
            if (((ItemSellerVars *)vars)->existing) {
                DeleteMoby(((ItemSellerVars *)vars)->existing);
                ((ItemSellerVars *)vars)->existing = 0;
            }
            if (!g_item_seller_flags[1]) {
                g_item_seller_flags[1] = 1;
                g_item_seller_done_flag = 1;
            }
            MemcardSave(0, -1);
            moby->rot[2] = FastAddRotations(moby->rot[2], PI);
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            moby_set_state(moby, 6, -1);
        }
        break;
    }

    if (moby->state == 1 || moby->state == 2 || moby->state == 6) {
        if (!moby->next_seq && fast_dec_word_timer((int)&((ItemSellerVars *)vars)->idle_delay))
            ((ItemSellerVars *)vars)->idle_delay = FloatToInt((math_random_float_range(1200.f, 2400.f) * 5.0f + 2.0f) * 0.16666667f);
        else if ((moby->anim_flags & 2) && moby->next_seq)
            anim_start_blended(moby, 0, 0, 8);
    }

    speed = .02f;
    rate = .3f;
    if (vec_distance_xy((int)moby->position, g_hero.motion.pos) < 8.f
        && FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0],
                                                     g_hero.motion.body_center[1] - moby->position[1])) < DEG(90)) {
        if (FastVecLength(g_hero.motion.displacement) > .01f) ((ItemSellerVars *)vars)->look_frames = 100;
        else fast_dec_word_timer((int)&((ItemSellerVars *)vars)->look_frames);
    } else if (((ItemSellerVars *)vars)->look_frames) {
        ((ItemSellerVars *)vars)->look_frames = 0;
        qcopy((void *)((ItemSellerVars *)vars)->unk_100, g_hero.motion.body_center);
    }
    if (fast_dec_word_timer((int)&((ItemSellerVars *)vars)->look_delay)) {
        ((ItemSellerVars *)vars)->look_delay = FloatToInt((math_random_float_range(180.f, 300.f) * 5.0f + 2.0f) * 0.16666667f);
        aim_yaw = FastAddRotations(moby->rot[2], math_random_float_range(-90.f, 90.f) * DEG(1));
        pitch = math_random_float_range(0.f, 30.f) * DEG(1);
        vec_build_spherical_offset((int)((ItemSellerVars *)vars)->unk_100, 6.f, aim_yaw, pitch);
        FastVecAdd((int)((ItemSellerVars *)vars)->unk_100, (int)((ItemSellerVars *)vars)->unk_100, (int)moby->position);
    }
    if (((ItemSellerVars *)vars)->look_frames) {
        qcopy(&target, g_hero.motion.body_center);
        speed = .04f;
        rate = .3f;
    } else {
        qcopy(&target, (void *)((ItemSellerVars *)vars)->unk_100);
    }
    qcopy(&raised, moby->position);
    raised.f[2] += 2.f;
    FastVecSub(&delta, &target, &raised);
    yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), moby->rot[2]);
    pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
    if (yaw > .8726647f) yaw = .8726647f;
    else if (yaw < -.8726647f) yaw = -.8726647f;
    if (pitch > .52359885f) pitch = .52359885f;
    else if (pitch < -.017453294f) pitch = -.017453294f;
    ((ItemSellerVars *)vars)->pitch = pitch;
    ((ItemSellerVars *)vars)->head_yaw = yaw * .5f;
    ((ItemSellerVars *)vars)->neck_yaw = yaw * .3f;
    if (((ItemSellerVars *)vars)->existing) moby_copy_joint_transform_to_object(moby, ((ItemSellerVars *)vars)->existing, 2, 0);
    if (g_cheats) ((ItemSellerVars *)vars)->talk_distance = 2.75f;
    update_joint(moby, vars, 0, speed * 1.44f, rate * 1.44f);
    update_joint(moby, vars + 0x80, 1, speed * 1.44f, rate * 1.44f);
}
