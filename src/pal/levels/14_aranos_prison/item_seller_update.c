#include "common.h"
#include "enums/text_id_pal.h"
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

extern u8 g_has_armor_magnetizer MACRO_ADDR, g_has_biker_helmet[] MACRO_ADDR, g_item_seller_done_flag MACRO_ADDR;
extern u8 g_str_debug_message_l14[] MACRO_ADDR, g_cheats MACRO_ADDR;
extern s32 g_weapon_wheel_slot_seven_l14[] MACRO_ADDR;

extern s32 g_player_bolts MACRO_ADDR; /* the player's bolts */
extern s32 g_current_game_mode_l14 MACRO_ADDR;
extern RequestQueue g_request_queue_l14;
extern char g_scene_played_bits[];

extern ItemPriceTable g_item_price_table_l14;
extern s32 g_item_price_low NOT_SDA, g_item_price_high NOT_SDA;
#define PRICE_LT(m) (D_L14_001A7C88[7] ? (m) < g_item_price_high : (m) < g_item_price_low)

extern s8 *moby_get_or_create_linked(s32);

static inline void update_joint(s32 moby, s32 joint, s32 index, float speed, float rate) {
    joint_turn_update(moby, joint, index, speed, rate);
}

/* Item seller: waits for the hero, offers the item for bolts, takes the payment and hands the item over, while its head and eyes follow the hero or wander (PAL: 50 Hz timings). */
void item_seller_update_pal(Moby *obj) {
    Vec4 target, raised, delta;
    s32 data = (s32)obj->pvars, request_flags;
    float speed, rate, yaw, pitch, ang;

    cutscene_scale_joint_of_class(obj, 0, 0x11D3, 2.5f);
    switch (obj->state) {
    case 0:
        ((ItemSellerVars *)data)->existing = 0;
        if (g_has_armor_magnetizer || g_has_biker_helmet[1] || (request_flags = (s32)g_scene_played_bits, *(s32 *)(request_flags + 0x7C) < 0)) {
            DeleteMoby(obj);
            return;
        }
        moby_reset_vars_defaults(obj);
        if (*(s32 *)(request_flags + 0x7C) & 0x40000000) {
            if (moby_get_or_create_linked(obj)) moby_set_state(obj, 2, -1);
        } else {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 1:
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            level_apply_index_for_key(obj);
            if (req_push_queue(&g_request_queue_l14, 0x7E)) {
                req_launch_queued(&g_request_queue_l14);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l14[1] = 1;
        if (g_current_game_mode_l14 == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            obj->rot[2] = FastAddRotations(obj->rot[2], PI);
            g_weapon_wheel_slot_seven_l14[1] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            if (moby_get_or_create_linked(obj)) {
                if (obj->next_seq != 1) anim_start_blended(obj, 1, 0, 10);
                {
                    s32 bolts = g_player_bolts;
                    if (PRICE_LT(bolts)) moby_set_state(obj, 3, -1);
                    else moby_set_state(obj, 4, -1);
                }
            }
        }
        break;
    case 3:
        {
            s32 bolts = g_player_bolts;
            if (g_str_debug_message_l14[7] ? g_item_price_table_l14.price_high <= bolts : g_item_price_table_l14.price <= bolts) {
                moby_set_state(obj, 4, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            hud_show_bolts_for_l00(150);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_FOR_THE_QWARK_FIGURE, g_str_debug_message_l14[7] ? g_item_price_table_l14.price_high : g_item_price_table_l14.price, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        {
            s32 bolts = g_player_bolts;
            if (g_str_debug_message_l14[7] ? bolts < g_item_price_table_l14.price_high : bolts < g_item_price_table_l14.price) {
                hud_show_bolts_for_l00(150);
                moby_set_state(obj, 3, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            hud_show_bolts_for_l00(150);
            text_print_localized_formatted(TEXT_BUY_QWARK_FIGURE_FOR_BOLTS, g_str_debug_message_l14[7] ? g_item_price_table_l14.price_high : g_item_price_table_l14.price, -1);
            level_apply_index_for_key(obj);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                {
                    s32 bolts = g_player_bolts;
                    g_player_bolts = bolts - (g_str_debug_message_l14[7] ? g_item_price_table_l14.price_high : g_item_price_table_l14.price);
                }
                if (req_push_queue(&g_request_queue_l14, 0x7f)) {
                    req_launch_queued(&g_request_queue_l14);
                    moby_set_state(obj, 5, -1);
                }
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_seven_l14[1] = 1;
        if (g_current_game_mode_l14 == 2) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (((ItemSellerVars *)data)->existing && g_current_game_mode_l14 == 2) {
            *(u16 *)(((ItemSellerVars *)data)->existing + 0x34) |= 1;
            *(u8 *)(((ItemSellerVars *)data)->existing + 0x31) = 0;
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l14[1] = 0;
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
            if (obj->group != 0xff) moby_set_group_command(obj->group, 1);
            if (((ItemSellerVars *)data)->existing) {
                DeleteMoby(((ItemSellerVars *)data)->existing);
                ((ItemSellerVars *)data)->existing = 0;
            }
            if (!g_has_biker_helmet[1]) {
                g_has_biker_helmet[1] = 1;
                g_item_seller_done_flag = 1;
            }
            MemcardSave(0, -1);
            obj->rot[2] = FastAddRotations(obj->rot[2], PI);
            if (obj->next_seq) anim_start_blended(obj, 0, 0, 10);
            moby_set_state(obj, 6, -1);
        }
        break;
    }

    if (obj->state == 1 || obj->state == 2 || obj->state == 6) {
        if (!obj->next_seq && fast_dec_word_timer(&((ItemSellerVars *)data)->idle_delay))
            ((ItemSellerVars *)data)->idle_delay = FloatToInt((math_random_float_range(1200.f, 2400.f) * 5.0f + 2.0f) * 0.16666667f);
        else if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq)
            anim_start_blended(obj, 0, 0, 8);
    }

    speed = .02f;
    rate = .3f;
    if (vec_distance_xy(obj->position, g_hero.motion.pos) < 8.f
        && FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - obj->position[0],
                                                     g_hero.motion.body_center[1] - obj->position[1])) < DEG(90)) {
        if (FastVecLength(g_hero.motion.displacement) > .01f) ((ItemSellerVars *)data)->look_frames = 100;
        else fast_dec_word_timer(&((ItemSellerVars *)data)->look_frames);
    } else if (((ItemSellerVars *)data)->look_frames) {
        ((ItemSellerVars *)data)->look_frames = 0;
        qcopy((void *)((ItemSellerVars *)data)->unk_100, g_hero.motion.body_center);
    }
    if (fast_dec_word_timer(&((ItemSellerVars *)data)->look_delay)) {
        ((ItemSellerVars *)data)->look_delay = FloatToInt((math_random_float_range(180.f, 300.f) * 5.0f + 2.0f) * 0.16666667f);
        ang = FastAddRotations(obj->rot[2], math_random_float_range(-90.f, 90.f) * DEG(1));
        pitch = math_random_float_range(0.f, 30.f) * DEG(1);
        vec_build_spherical_offset(((ItemSellerVars *)data)->unk_100, 6.f, ang, pitch);
        FastVecAdd(((ItemSellerVars *)data)->unk_100, ((ItemSellerVars *)data)->unk_100, obj->position);
    }
    if (((ItemSellerVars *)data)->look_frames) {
        qcopy(&target, g_hero.motion.body_center);
        speed = .04f;
        rate = .3f;
    } else {
        qcopy(&target, (void *)((ItemSellerVars *)data)->unk_100);
    }
    qcopy(&raised, obj->position);
    raised.f[2] += 2.f;
    FastVecSub(&delta, &target, &raised);
    yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), obj->rot[2]);
    pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
    if (yaw > .8726647f) yaw = .8726647f;
    else if (yaw < -.8726647f) yaw = -.8726647f;
    if (pitch > .52359885f) pitch = .52359885f;
    else if (pitch < -.017453294f) pitch = -.017453294f;
    ((ItemSellerVars *)data)->head_turn.goal[1] = pitch;
    ((ItemSellerVars *)data)->head_turn.goal[2] = yaw * .5f;
    ((ItemSellerVars *)data)->neck_turn.goal[2] = yaw * .3f;
    if (((ItemSellerVars *)data)->existing) moby_copy_joint_transform_to_object(obj, ((ItemSellerVars *)data)->existing, 2, 0);
    if (g_cheats) ((ItemSellerVars *)data)->head_turn.scale = 2.75f;
    update_joint(obj, data, 0, speed * 1.44f, rate * 1.44f);
    update_joint(obj, data + 0x80, 1, speed * 1.44f, rate * 1.44f);
}
