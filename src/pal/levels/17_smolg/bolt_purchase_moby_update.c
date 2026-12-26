/* func_PAL_L17_00423A58, the PAL copy of func_L17_0041E208: the same C, with the frame counts, the
   random timers and the joint speed and rate scaled for 50 Hz, and 0x27d7/0x27d8 becoming 0x1329/0x132a. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"



/* An offset from a macro-addressed symbol is two words long and never fills a
   delay slot, while a bare macro-addressed scalar can. Retail shows both. */
extern u8 g_level_flag_bytes[] MACRO_ADDR, g_price_flag_block[] MACRO_ADDR, g_unlocked_item_flags MACRO_ADDR;
extern s32 g_message_switch_busy_flags[] MACRO_ADDR;

extern s32 g_object_state_flags_g NOT_SDA, g_pad_held_flags NOT_SDA;
extern s32 g_player_bolts MACRO_ADDR; /* the player's bolts */
extern s32 g_spark_effect_state MACRO_ADDR, g_linked_moby_base MACRO_ADDR, g_moby_l17_pool MACRO_ADDR;
extern u8 g_request_l17_queue[];

/* The two prices, read as scalars and as members of their table. */
typedef struct { char pad[0x30]; s32 lo; s32 hi; } PriceTable;
extern PriceTable g_vendor_l17_price_table;
extern s32 g_vendor_price_low NOT_SDA, g_vendor_price_high NOT_SDA;
#define PRICE_LT(m) (D_L17_001A7C88[7] ? (m) < D_L17_0028C584 : (m) < D_L17_0028C580)


extern void moby_reset_matching_effects(s32);
extern void moby_set_state(s32, s32, s32);
extern void moby_reset_vars_defaults(s32);
extern int IsPointInCuboid(void *, s32);
extern int req_push_queue(void *, s32);
extern void level_apply_index_for_key(s32);
extern s32 req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern void hero_reset_position_and_direction(s32, s32, s32, s32);
extern int hero_is_reachable_for_count(s32, s32, float);
extern void module_call_table_handler(s32), text_print_localized_formatted(s32, s32, s32);
extern void moby_mark_flag_and_append_to_list(s32), snd_play_indexed(s32), DeleteMoby(s32);
extern int MemcardSave(s32, s32);
extern int FastDecTimer(s32), fast_dec_word_timer(s32);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern void anim_start_blended(s32, s32, s32, s32);
extern float vec_distance_xy(s32, void *), fast_arc_tan(float, float), FastDiffRots(float, float);
extern float FastVecLength(void *), FastAddRotations(float, float);
extern void vec_build_spherical_offset(s32, float, float, float), FastVecAdd(s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern float fast_subtract_rotations(float, float), vec_length_xy(void *);
extern void moby_update_eased_node(s32, s32, s32, float, float);

/* Runs a machine that sells something for bolts: it checks the price, takes the bolts and gives the item, while its head follows the player (PAL: 50 Hz timings). */
void bolt_purchase_moby_update_pal(Moby *obj) {
    Vec4 target, raised, delta;
    s32 data = (s32)obj->pvars, active;
    float speed, rate, yaw, pitch, ang;

    moby_reset_matching_effects(obj);
    switch (obj->state) {
    case 0:
        if (g_level_flag_bytes[2]) goto destroy;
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
        if (IsPointInCuboid((&g_hero.motion), *(s32 *)(data + 0x120)) && req_push_queue(g_request_l17_queue, 0x89)) {
            level_apply_index_for_key(obj);
            req_launch_queued(g_request_l17_queue);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        g_message_switch_busy_flags[1] = 1;
        if (g_spark_effect_state == 2) {
            obj->in_view = 0;
            obj->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            g_message_switch_busy_flags[1] = 0;
            {
                s32 p = g_linked_moby_base + (*(s32 *)(data + 0x120) << 7);
                hero_reset_position_and_direction(p + 0x30, p + 0x70, 0, 1);
            }
            obj->in_view = 1;
            obj->flags &= 0xfffe;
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
            if (g_price_flag_block[7] ? g_vendor_l17_price_table.hi < bolts : g_vendor_l17_price_table.lo < bolts) {
                moby_set_state(obj, 4, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 4.f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x1329, g_price_flag_block[7] ? g_vendor_l17_price_table.hi : g_vendor_l17_price_table.lo, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        {
            s32 bolts = g_player_bolts;
            if (g_price_flag_block[7] ? bolts < g_vendor_l17_price_table.hi : bolts < g_vendor_l17_price_table.lo) {
                module_call_table_handler(150);
                moby_set_state(obj, 3, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 4.f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x132a, g_price_flag_block[7] ? g_vendor_l17_price_table.hi : g_vendor_l17_price_table.lo, -1);
            level_apply_index_for_key(obj);
            if ((g_pad_held_flags & 0x10) && req_push_queue(g_request_l17_queue, 0x8a)) {
                req_push_queue(g_request_l17_queue, 0x12);
                req_push_queue(g_request_l17_queue, 0x8b);
                req_launch_queued(g_request_l17_queue);
                moby_set_state(obj, 5, -1);
            }
        }
        break;
    case 5:
        g_message_switch_busy_flags[1] = 1;
        if (g_spark_effect_state == 2) {
            obj->in_view = 0;
            obj->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            g_message_switch_busy_flags[1] = 0;
            obj->in_view = 1;
            obj->flags &= 0xfffe;
            if (!g_level_flag_bytes[2]) {
                {
                    s32 bolts = g_player_bolts;
                    g_player_bolts = bolts - (g_price_flag_block[7] ? g_vendor_price_high : g_vendor_price_low);
                }
                module_call_table_handler(150);
                moby_mark_flag_and_append_to_list(0x12);
                snd_play_indexed(0x12);
                if (*(s32 *)(data + 0x124) != -1) *(u8 *)(((*(s32 *)(data + 0x124) << 8) + g_moby_l17_pool) + 0xbc) = 1;
                MemcardSave(0, -1);
destroy:
                DeleteMoby(obj);
                return;
            }
        }
        break;
    }

    if (obj->state) {
        if (!obj->next_seq && FastDecTimer(data + 0x11e))
            *(u16 *)(data + 0x11e) = FloatToInt((math_random_float_range(1200.f, 2400.f) * 5.f + 2.f) * 0.16666667f);
        else if ((obj->anim_flags & 2) && obj->next_seq)
            anim_start_blended(obj, 0, 0, 8);
    }

    speed = .02f;
    rate = .3f;
    active = 0;
    if (!obj->next_seq) {
        active = 1;
        if (vec_distance_xy((int)obj->position, (&g_hero.motion)) < 8.f
            && FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - obj->position[0],
                                                         g_hero.motion.body_center[1] - obj->position[1])) < 1.5707964897155762f) {
            if (FastVecLength(((char *)((char *)&g_hero + 0x80)) + 0x90) > .01f) *(s32 *)(data + 0x114) = 100;
            else fast_dec_word_timer(data + 0x114);
        } else if (*(s32 *)(data + 0x114)) {
            *(s32 *)(data + 0x114) = 0;
            qcopy((void *)(data + 0x100), (Vec4 *)g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(data + 0x118)) {
            *(s32 *)(data + 0x118) = FloatToInt((math_random_float_range(180.f, 300.f) * 5.f + 2.f) * 0.16666667f);
            ang = FastAddRotations(obj->rot[2], math_random_float_range(-90.f, 90.f) * 0.01745329424738884f);
            pitch = math_random_float_range(0.f, 30.f) * 0.01745329424738884f;
            vec_build_spherical_offset(data + 0x100, 6.f, ang, pitch);
            FastVecAdd(data + 0x100, data + 0x100, (int)obj->position);
        }
        if (*(s32 *)(data + 0x114)) {
            qcopy(&target, (Vec4 *)g_hero.motion.body_center);
            speed = .04f;
            rate = .3f;
        } else {
            qcopy(&target, (void *)(data + 0x100));
        }
    }

    if (active) {
        qcopy(&raised, (void *)obj->position);
        raised.f[2] += 2.f;
        FastVecSub(&delta, &target, &raised);
        yaw = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), obj->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
        if (yaw > 1.5707964897155762f) yaw = 1.5707964897155762f;
        else if (yaw < -1.5707964897155762f) yaw = -1.5707964897155762f;
        if (pitch > .52359885f) pitch = .52359885f;
        else if (pitch < -.52359885f) pitch = -.52359885f;
        *(float *)(data + 0x64) = pitch;
        *(float *)(data + 0x68) = yaw * .6f;
        *(float *)(data + 0xe8) = yaw * .4f;
    }

    if (g_unlocked_item_flags) *(float *)(data + 0x70) = 2.75f;
    moby_update_eased_node(obj, data, 0, speed * 1.44f, rate * 1.44f);
    moby_update_eased_node(obj, data + 0x80, 1, speed * 1.44f, rate * 1.44f);
}
