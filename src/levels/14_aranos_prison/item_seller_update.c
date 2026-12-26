#include "common.h"
#include "pvars/item_seller.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"



extern u8 g_item_seller_busy MACRO_ADDR, g_item_seller_flags[] MACRO_ADDR, g_item_seller_done_flag MACRO_ADDR;
#define D_001A7B29 D_001A7B28[1]
extern u8 g_shop_flags[] MACRO_ADDR, g_unlocked_item_flags MACRO_ADDR;
#define D_L14_001A7C8F D_L14_001A7C88[7]
extern s32 g_seller_state_words[] MACRO_ADDR;
#define BUSY D_L14_001B22E4[1]

extern s32 g_pad_held_flags NOT_SDA;
extern s32 g_player_bolts MACRO_ADDR; /* the player's bolts */
extern s32 g_shop_mode MACRO_ADDR;
extern u8 g_item_request_queue[];
extern char g_request_flag_table[];

typedef struct { char pad[0x28]; s32 lo; s32 hi; } PriceTable;
extern PriceTable g_item_l14_price_table;
extern s32 g_item_price_low NOT_SDA, g_item_price_high NOT_SDA;
#define PRICE_LT(m) (D_L14_001A7C8F ? (m) < D_L14_0029187C : (m) < D_L14_00291878)


extern void part_spawn_effect_on_matching_things(s32, s32, s32, float);
extern s8 *moby_get_or_create_linked(s32);
extern void moby_set_state(s32, s32, s32);
extern void moby_reset_vars_defaults(s32);
extern int req_push_queue(void *, s32);
extern void level_apply_index_for_key(s32);
extern s32 req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern int hero_is_reachable_for_count(s32, s32, float);
extern void module_call_table_handler(s32), text_print_localized_formatted(s32, s32, s32);
extern void DeleteMoby(s32), moby_set_byte_on_group(s32, s32);
extern int MemcardSave(s32, s32);
extern int fast_dec_word_timer(s32);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern void anim_start_blended(s32, s32, s32, s32);
extern float vec_distance_xy(s32, void *), fast_arc_tan(float, float), FastDiffRots(float, float);
extern float FastVecLength(void *), FastAddRotations(float, float);
extern void vec_build_spherical_offset(s32, float, float, float), FastVecAdd(s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern float fast_subtract_rotations(float, float), vec_length_xy(void *);
extern void moby_update_eased_node(s32, s32, s32, float, float);
extern void moby_copy_joint_transform_to_object(s32, s32, s32, s32);

/* Eases one of the moby's joint nodes, identified by its data block and index, with the given
   speed and rate. */
static inline void update_joint(s32 moby, s32 joint_data, s32 joint_index, float speed, float rate) {
    moby_update_eased_node(moby, joint_data, joint_index, speed, rate);
}

/* Updates the prison item seller: offers an item for bolts, takes the payment, hands the item over and turns to look at the player. */
void item_seller_update(Moby *obj) {
    Vec4 target, raised, delta;
    s32 data = (s32)obj->pvars, request_flags;
    float speed, yaw, pitch, ang;

    part_spawn_effect_on_matching_things(obj, 0, 0x11D3, 2.5f);
    switch (obj->state) {
    case 0:
        ((ItemSellerVars *)data)->existing = 0;
        if (g_item_seller_busy || g_item_seller_bought_flag || (request_flags = (s32)g_request_flag_table, *(s32 *)(request_flags + 0x7C) < 0)) {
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
            if (req_push_queue(g_item_request_queue, 0x7E)) {
                req_launch_queued(g_item_request_queue);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        BUSY = 1;
        if (g_shop_mode == 2) {
            obj->in_view = 0;
            obj->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            obj->rot[2] = FastAddRotations(obj->rot[2], 3.1415927f);
            BUSY = 0;
            obj->in_view = 1;
            obj->flags &= 0xfffe;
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
            if (D_L14_001A7C8F ? g_item_l14_price_table.hi <= bolts : g_item_l14_price_table.lo <= bolts) {
                moby_set_state(obj, 4, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27d5, D_L14_001A7C8F ? g_item_l14_price_table.hi : g_item_l14_price_table.lo, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        {
            s32 bolts = g_player_bolts;
            if (D_L14_001A7C8F ? bolts < g_item_l14_price_table.hi : bolts < g_item_l14_price_table.lo) {
                module_call_table_handler(180);
                moby_set_state(obj, 3, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27d6, D_L14_001A7C8F ? g_item_l14_price_table.hi : g_item_l14_price_table.lo, -1);
            level_apply_index_for_key(obj);
            if (g_pad_held_flags & 0x10) {
                {
                    s32 bolts = g_player_bolts;
                    g_player_bolts = bolts - (D_L14_001A7C8F ? g_item_l14_price_table.hi : g_item_l14_price_table.lo);
                }
                if (req_push_queue(g_item_request_queue, 0x7f)) {
                    req_launch_queued(g_item_request_queue);
                    moby_set_state(obj, 5, -1);
                }
            }
        }
        break;
    case 5:
        BUSY = 1;
        if (g_shop_mode == 2) {
            obj->in_view = 0;
            obj->flags |= 1;
        }
        if (((ItemSellerVars *)data)->existing && g_shop_mode == 2) {
            *(u16 *)(((ItemSellerVars *)data)->existing + 0x34) |= 1;
            *(u8 *)(((ItemSellerVars *)data)->existing + 0x31) = 0;
        }
        if (!game_is_either_mode_two()) {
            BUSY = 0;
            obj->in_view = 1;
            obj->flags &= 0xfffe;
            if (obj->group != 0xff) moby_set_byte_on_group(obj->group, 1);
            if (((ItemSellerVars *)data)->existing) {
                DeleteMoby(((ItemSellerVars *)data)->existing);
                ((ItemSellerVars *)data)->existing = 0;
            }
            if (!g_item_seller_bought_flag) {
                g_item_seller_bought_flag = 1;
                g_item_seller_done_flag = 1;
            }
            MemcardSave(0, -1);
            obj->rot[2] = FastAddRotations(obj->rot[2], 3.1415927f);
            if (obj->next_seq) anim_start_blended(obj, 0, 0, 10);
            moby_set_state(obj, 6, -1);
        }
        break;
    }

    if (obj->state == 1 || obj->state == 2 || obj->state == 6) {
        if (!obj->next_seq && fast_dec_word_timer((int)&((ItemSellerVars *)data)->idle_delay))
            ((ItemSellerVars *)data)->idle_delay = FloatToInt(math_random_float_range(1200.f, 2400.f));
        else if ((obj->anim_flags & 2) && obj->next_seq)
            anim_start_blended(obj, 0, 0, 10);
    }

    speed = .02f;
    if (vec_distance_xy((int)obj->position, (&g_hero.motion)) < 8.f
        && FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - obj->position[0],
                                                     g_hero.motion.body_center[1] - obj->position[1])) < 1.5707964897155762f) {
        if (FastVecLength(g_hero.motion.displacement) > .01f) ((ItemSellerVars *)data)->look_frames = 120;
        else fast_dec_word_timer((int)&((ItemSellerVars *)data)->look_frames);
    } else if (((ItemSellerVars *)data)->look_frames) {
        ((ItemSellerVars *)data)->look_frames = 0;
        qcopy((void *)((ItemSellerVars *)data)->unk_100, (Vec4 *)g_hero.motion.body_center);
    }
    if (fast_dec_word_timer((int)&((ItemSellerVars *)data)->look_delay)) {
        ((ItemSellerVars *)data)->look_delay = FloatToInt(math_random_float_range(180.f, 300.f));
        ang = FastAddRotations(obj->rot[2], math_random_float_range(-90.f, 90.f) * 0.01745329424738884f);
        pitch = math_random_float_range(0.f, 30.f) * 0.01745329424738884f;
        vec_build_spherical_offset((int)((ItemSellerVars *)data)->unk_100, 6.f, ang, pitch);
        FastVecAdd((int)((ItemSellerVars *)data)->unk_100, (int)((ItemSellerVars *)data)->unk_100, (int)obj->position);
    }
    if (((ItemSellerVars *)data)->look_frames) {
        qcopy(&target, (Vec4 *)g_hero.motion.body_center);
        speed = .04f;
    } else {
        qcopy(&target, (void *)((ItemSellerVars *)data)->unk_100);
    }
    qcopy(&raised, (void *)obj->position);
    raised.f[2] += 2.f;
    FastVecSub(&delta, &target, &raised);
    yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), obj->rot[2]);
    pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
    if (yaw > .8726647f) yaw = .8726647f;
    else if (yaw < -.8726647f) yaw = -.8726647f;
    if (pitch > .52359885f) pitch = .52359885f;
    else if (pitch < -.017453294f) pitch = -.017453294f;
    ((ItemSellerVars *)data)->pitch = pitch;
    ((ItemSellerVars *)data)->head_yaw = yaw * .5f;
    ((ItemSellerVars *)data)->neck_yaw = yaw * .3f;
    if (((ItemSellerVars *)data)->existing) moby_copy_joint_transform_to_object(obj, ((ItemSellerVars *)data)->existing, 2, 0);
    if (g_unlocked_item_flags) ((ItemSellerVars *)data)->talk_distance = 2.75f;
    update_joint(obj, data, 0, speed, .3f);
    update_joint(obj, data + 0x80, 1, speed, .3f);
}
