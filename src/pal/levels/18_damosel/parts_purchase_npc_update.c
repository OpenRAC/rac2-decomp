/* func_PAL_L18_00445BB0, the PAL copy of func_L18_00440718: the same C, where the timers and fades take the 50 Hz scale,
   the text ids become 0x132B to 0x132D, and the two blend calls take speed and blend times 1.44f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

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

#define U8_AT(p, o) (*((u8 *)(p) + (o)))

typedef struct { u8 pad[0x84]; u8 first; u8 pad85; u8 second; u8 pad87[2]; u8 third; } PurchaseParts;
typedef struct { u8 pad[0x37]; u8 planet; } PurchaseSave;
typedef struct { u8 pad[0x80]; int cost; u8 tail[0x5C]; } PurchaseLevelInfo;
typedef struct { u8 pad[0xE0]; float x; float y; } PurchaseHero;

extern u8 g_weapon_l18_table[];
extern u8 g_request_l18_queue[];
extern PurchaseParts g_game_flag_table;
extern PurchaseSave g_item_slot_to_record;
extern int g_object_state_flags_h NOT_SDA;
extern int g_player_bolts;
extern int g_pad_held_flags NOT_SDA;
extern u8 g_mover_trigger_flag;
extern u8 g_purchase_level_index NOT_SDA;
extern u8 g_unlocked_item_flags;
extern int g_game_l18_mode_state;
extern int g_door_trigger_flags[] __attribute__((sda));
extern u8 *g_waypoint_table, *g_moby_l18_table;

extern void moby_reset_matching_effects(void *), moby_reset_vars_defaults(void *), level_apply_index_for_key(void *);
extern void moby_set_state(void *, int, int);
extern int IsPointInCuboid(void *, int), req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern int hero_is_reachable_for_count(void *, int, float);
extern void text_print_localized_formatted(int, int, int), module_call_table_handler(int), moby_mark_table_entry_flagged(int);
extern void help_unlock_entry(int), value_set_entry_by_index(int, int);
extern int moby_handle_request_slot_state(int);
extern int subtitle_request_voice_line(int, int);
extern void level_capture_checkpoint_state(void *, void *), DeleteMoby(void *);
extern int MemcardSave(int, int);
extern int fast_dec_word_timer(void *), FastDecTimer(void *), FloatToInt(float);
extern float math_random_float_range(float, float), vec_distance_xy(void *, void *), fast_arc_tan(float, float);
extern float FastDiffRots(float, float), FastVecLength(void *), FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float), vec_length_xy(void *);
extern void anim_start_blended(void *, int, int, int), vec_build_spherical_offset(void *, float, float, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *);
extern void moby_update_eased_node(void *, void *, int, float, float);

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
    switch (U8_AT((u8 *)obj, 0x20)) {
    case 0:
        if (g_mover_trigger_flag)
            goto remove_object;
        if (g_object_state_flags_h & 0x10000)
            moby_set_state(obj, 3, -1);
        else
            moby_set_state(obj, 1, -1);
        moby_reset_vars_defaults(obj);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) && req_push_queue(g_request_l18_queue, 0x90)) {
            level_apply_index_for_key(obj);
            req_launch_queued(g_request_l18_queue);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        g_door_trigger_flags[1] = 1;
        if (g_game_l18_mode_state == 2) {
            U8_AT((u8 *)obj, 0x31) = 0;
            obj->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            hero_reset_position_and_direction(g_waypoint_table + state->cuboid_index * 128 + 0x30,
                              g_waypoint_table + state->cuboid_index * 128 + 0x70, 0, 1);
            U8_AT((u8 *)obj, 0x31) = 1;
            obj->flags &= 0xFFFE;
            g_door_trigger_flags[1] = 0;
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        if (g_game_flag_table.first && g_game_flag_table.second && g_game_flag_table.third) {
            if (g_player_bolts >= ((PurchaseLevelInfo *)g_weapon_l18_table)[g_purchase_level_index].cost)
                moby_set_state(obj, 5, -1);
            else
                moby_set_state(obj, 4, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            int count = 3;
            if (g_game_flag_table.first)
                count = 2;
            if (g_game_flag_table.second)
                count--;
            if (g_game_flag_table.third)
                count--;
            text_print_localized_formatted(0x132B, count, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 4:
        if (((PurchaseLevelInfo *)g_weapon_l18_table)[g_item_slot_to_record.planet].cost < g_player_bolts) {
            moby_set_state(obj, 5, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x132C, ((PurchaseLevelInfo *)g_weapon_l18_table)[g_item_slot_to_record.planet].cost, -1);
            level_apply_index_for_key(obj);
        }
        break;
    case 5:
        if (g_player_bolts < ((PurchaseLevelInfo *)g_weapon_l18_table)[g_item_slot_to_record.planet].cost) {
            module_call_table_handler(150);
            moby_set_state(obj, 4, -1);
        } else if (hero_is_reachable_for_count(obj, 10, 1.0f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x132D, ((PurchaseLevelInfo *)g_weapon_l18_table)[g_item_slot_to_record.planet].cost, -1);
            level_apply_index_for_key(obj);
            if ((g_pad_held_flags & 16) && req_push_queue(g_request_l18_queue, 0x91)) {
                req_launch_queued(g_request_l18_queue);
                moby_set_state(obj, 6, -1);
                moby_mark_table_entry_flagged(U8_AT((u8 *)obj, 0xB0));
            }
        }
        break;
    case 6:
        if (g_game_l18_mode_state == 2) {
            U8_AT((u8 *)obj, 0x31) = 0;
            obj->flags |= 1;
        }
        {
            unsigned int timer = obj->state_time;
            unsigned int elapsed = timer++;
            obj->state_time = timer;
            if (elapsed >= 17) {
                g_door_trigger_flags[1] = 1;
                if (!game_is_either_mode_two()) {
                    g_door_trigger_flags[1] = 0;
                    U8_AT((u8 *)obj, 0x31) = 1;
                    obj->flags &= 0xFFFE;
                    if (!g_mover_trigger_flag) {
                        g_player_bolts -= ((PurchaseLevelInfo *)g_weapon_l18_table)[g_purchase_level_index].cost;
                        module_call_table_handler(150);
                        if (state->unk_124 != -1)
                            U8_AT(g_moby_l18_table + state->unk_124 * 256, 0xBC) = 1;
                        help_unlock_entry(55);
                        moby_handle_request_slot_state(55);
                    }
                    moby_set_state(obj, 7, -1);
                    U8_AT((u8 *)obj, 0x31) = 0;
                    obj->flags |= 1;
                }
            }
        }
        break;
    case 7: {
        unsigned int timer = obj->state_time;
        unsigned int elapsed = timer++;
        obj->state_time = timer;
        if (elapsed >= 34) {
            value_set_entry_by_index(0x1231, -1);
            subtitle_request_voice_line(0xA11, 0x68);
            level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 16);
            MemcardSave(0, -1);
        remove_object:
            DeleteMoby(obj);
            return;
        }
        break;
    }
    }
    if (U8_AT((u8 *)obj, 0x20)) {
        if (!U8_AT((u8 *)obj, 0x43) && FastDecTimer(&state->timer_11E)) {
            state->timer_11E = FloatToInt((math_random_float_range(1200, 2400) * 5 + 2) * 0.16666667f);
            if (U8_AT((u8 *)obj, 0x43) != 1)
                anim_start_blended(obj, 1, 0, 8);
        } else if ((U8_AT((u8 *)obj, 0x60) & 2) && U8_AT((u8 *)obj, 0x43)) {
            anim_start_blended(obj, 0, 0, 8);
        }
    }
    speed = 0.02f;
    blend = 0.3f;
    active = 0;
    if (!U8_AT((u8 *)obj, 0x43)) {
        active = 1;
        if (vec_distance_xy(obj->position, g_hero.motion.pos) < 8 &&
            FastDiffRots(obj->rot[2],
                          fast_arc_tan(((PurchaseHero *)(((char *)&g_hero + 0x80) - 128))->x - obj->position[0],
                                        ((PurchaseHero *)(((char *)&g_hero + 0x80) - 128))->y - obj->position[1])) < 1.5707965f) {
            if (FastVecLength((char *)&g_hero + 0x110) > 0.01f)
                state->timer_114 = 100;
            else
                fast_dec_word_timer(&state->timer_114);
        } else if (state->timer_114) {
            state->timer_114 = 0;
            qcopy_nc(state->unk_100, ((char *)&g_hero + 0x80) + 0x60);
        }
        if (fast_dec_word_timer(&state->timer_118)) {
            state->timer_118 = FloatToInt((math_random_float_range(180, 300) * 5 + 2) * 0.16666667f);
            random_yaw = FastAddRotations(obj->rot[2], math_random_float_range(-90, 90) * 0.017453294f);
            pitch = math_random_float_range(0, 30);
            vec_build_spherical_offset(state->unk_100, 6, random_yaw, pitch * 0.017453294f);
            FastVecAdd(state->unk_100, state->unk_100, obj->position);
        }
        if (state->timer_114) {
            qcopy_nc(target, ((char *)&g_hero + 0x80) + 0x60);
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
    if (g_unlocked_item_flags)
        state->unk_70 = 2.75f;
    moby_update_eased_node(obj, state, 0, speed * 1.44f, blend * 1.44f);
    moby_update_eased_node(obj, (u8 *)state + 0x80, 1, speed * 1.44f, blend * 1.44f);
}
