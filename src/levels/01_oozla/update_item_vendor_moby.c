#include "common.h"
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

/* A unit of its own: the jump table and float constants are this function's .rodata, and its
   global declarations differ from the ones the rest of L01_003CAFE0.c depends on. */


typedef struct {
    u8 pad[0xE0];
    f32 position[4];
} HeroView;

typedef struct PurchaseMoby {
    u8 pad00[0x10];
    f32 position[4];
    u8 state, group;
    u8 pad22[0xE];
    u8 field30, enabled;
    u16 field32, flags;
    u8 pad36[0xD];
    u8 animation;
    u8 pad44[0x1C];
    u8 animFlags;
    u8 pad61[7];
    u8 *data;
    u8 pad6C[0x8C];
    f32 yaw;
} PurchaseMoby;

extern u8 g_removal_trigger_flag[] MACRO_ADDR;
extern u8 g_cheats[] MACRO_ADDR;
extern s32 g_player_bolts[] MACRO_ADDR;
extern u8 g_level_flag_byte;
extern s32 g_pad_held_flags;
extern WeaponRow g_weapon_l01_table[];
extern u8 g_cutscene_vars[];
extern u8 *g_swamp_patrol_positions[] MACRO_ADDR;
extern s32 g_hero_l01_control_mode MACRO_ADDR;

/* The word at 0x001B22A8 follows the halfwords this level reads at 0x001B22A0/2/4. Retail keeps
   its store out of every delay slot: only a symbol-plus-offset operand does that, because the
   backend counts it as two instructions, so the word is written as a member of the block. */
extern struct {
    s16 f0, f2, f4, pad6;
    s32 busy;
} D_L01_001B22A0 MACRO_ADDR;

extern void cutscene_scale_joint_of_class(void *, s32, s32, f32);
extern void func_002A0F48(void *);
extern void level_apply_index_for_key(void *);

#define STATE_CHILD (*(u8 **)(state + 0x128))

/* Inlined, so its 0.3f is a constant loaded at each call rather than a pseudo shared across
   the first call. */
static __inline__ void TurnJoint(void *moby, void *joint, s32 index, f32 rate)
{
    joint_turn_update(moby, joint, index, rate, 0.3f);
}

/* An item vendor: offers the current item table entry, compares its cost with D_001A79F8, takes
   the cost on purchase and removes itself. */
void UpdateItemVendorMoby(PurchaseMoby *moby)
{
    u8 target[16] __attribute__((aligned(16)));
    u8 origin[16] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    u8 *state = moby->data;
    Moby *child;
    u8 *record;
    f32 turnRate, angle, yaw, pitch;
    s32 active;
    u64 flag;

    cutscene_scale_joint_of_class(moby, 0, 0xB1A, 2.5f);
    switch (moby->state) {
    case 0:
        if (g_removal_trigger_flag[0])
            goto remove_self;
        flag = g_level_flag_byte;
        if (flag >> 7) {
            if (g_player_bolts[0] < (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price)
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        moby_reset_vars_defaults(moby);
        child = CreateMoby(0xD7E /* moby class 3454 */);
        STATE_CHILD = child;
        if (child) {
            child->update_dist = moby->field30;
            *(u16 *)(STATE_CHILD + 0x32) = moby->field32;
            STATE_CHILD[0x31] = 1;
            func_002A0F48(STATE_CHILD);
            moby_copy_hero_light(STATE_CHILD);
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, *(s32 *)(state + 0x120)) && req_push_queue(g_cutscene_vars, 0x27)) {
            level_apply_index_for_key(moby);
            req_launch_queued(g_cutscene_vars);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        g_cutscene_trigger_state.busy = 1;
        if (g_hero_l01_control_mode == 2) {
            moby->enabled = 0;
            moby->flags |= 1;
            if (g_hero_l01_control_mode == 2) {
                *(u16 *)(STATE_CHILD + 0x34) |= 1;
                STATE_CHILD[0x31] = 0;
            }
        }
        if (!game_is_either_mode_two()) {
            g_cutscene_trigger_state.busy = 0;
            record = g_swamp_patrol_positions[0] + (*(s32 *)(state + 0x120) << 7);
            hero_reset_position_and_direction(record + 0x30, record + 0x70, 0, 1);
            moby->enabled = 1;
            moby->flags &= 0xFFFE;
            *(u16 *)(STATE_CHILD + 0x34) &= 0xFFFE;
            STATE_CHILD[0x31] = 1;
            if (g_player_bolts[0] < (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price)
                moby_set_state(moby, 3, -1);
            else
                moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if ((&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price < g_player_bolts[0]) {
            moby_set_state(moby, 4, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27AE, (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        if (g_player_bolts[0] < (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price) {
            module_call_table_handler(180);
            moby_set_state(moby, 3, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27AC, (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price, -1);
            level_apply_index_for_key(moby);
            if ((g_pad_held_flags & 0x10) && req_push_queue(g_cutscene_vars, 40)) {
                req_launch_queued(g_cutscene_vars);
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 5:
        g_cutscene_trigger_state.busy = 1;
        if (g_hero_l01_control_mode == 2) {
            moby->enabled = 0;
            moby->flags |= 1;
            if (g_hero_l01_control_mode == 2) {
                *(u16 *)(STATE_CHILD + 0x34) |= 1;
                STATE_CHILD[0x31] = 0;
            }
        }
        if (!game_is_either_mode_two()) {
            g_cutscene_trigger_state.busy = 0;
            moby->enabled = 1;
            moby->flags &= 0xFFFE;
            *(u16 *)(STATE_CHILD + 0x34) &= 0xFFFE;
            STATE_CHILD[0x31] = 1;
            moby_set_byte_on_group(moby->group, 1);
            if (!g_removal_trigger_flag[0]) {
                g_player_bolts[0] = g_player_bolts[0] - (&g_weapon_l01_table[g_item_slot_to_record[0x2E]])->price;
                module_call_table_handler(180);
                help_unlock_entry(46);
                moby_handle_request_slot_state(46);
                msg_box_show_short_text_id(0x1226, -1);
                subtitle_request_voice_line(0x9BC, 19);
                if (*(s32 *)(state + 0x12C) != -1)
                    cam_lock_entry(*(s32 *)(state + 0x12C));
                MemcardSave(0, -1);
                if (STATE_CHILD) {
                    DeleteMoby(STATE_CHILD);
                    STATE_CHILD = 0;
                }
remove_self:
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    if (moby->state) {
        if (!moby->animation && FastDecTimer(state + 0x11E)) {
            *(u16 *)(state + 0x11E) = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
        } else if ((moby->animFlags & 2) && moby->animation) {
            anim_start_blended(moby, 0, 0, 10);
        }
    }
    turnRate = 0.02f;
    active = 0;
    if (!moby->animation) {
        active = 1;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->yaw, fast_arc_tan(((HeroView *)(((char *)&g_hero + 0x80) - 0x80))->position[0] - moby->position[0],
                                                   ((HeroView *)(((char *)&g_hero + 0x80) - 0x80))->position[1] - moby->position[1])) < 1.5707965f) {
            if (0.01f < FastVecLength(g_hero.motion.displacement))
                *(s32 *)(state + 0x114) = 120;
            else
                fast_dec_word_timer(state + 0x114);
        } else if (*(s32 *)(state + 0x114)) {
            *(s32 *)(state + 0x114) = 0;
            qcopy(state + 0x100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(state + 0x118)) {
            *(s32 *)(state + 0x118) = FloatToInt(math_random_float_range(180.0f, 300.0f));
            angle = FastAddRotations(moby->yaw, math_random_float_range(-90.0f, 90.0f) * 0.017453294f);
            vec_build_spherical_offset(state + 0x100, 6.0f, angle, math_random_float_range(0.0f, 30.0f) * 0.017453294f);
            FastVecAdd(state + 0x100, state + 0x100, moby->position);
        }
        if (*(s32 *)(state + 0x114)) {
            qcopy(target, g_hero.motion.body_center);
            turnRate = 0.04f;
        } else {
            qcopy(target, state + 0x100);
        }
    }
    if (active) {
        qcopy(origin, moby->position);
        ((f32 *)origin)[2] += 2.0f;
        FastVecSub(delta, target, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(delta[0], delta[1]), moby->yaw);
        pitch = -fast_arc_tan(vec_length_xy(delta), delta[2]);
        if (1.5707965f < yaw)
            yaw = 1.5707965f;
        else if (yaw < -1.5707965f)
            yaw = -1.5707965f;
        if (0.17453295f < pitch)
            pitch = 0.17453295f;
        else if (pitch < -0.17453295f)
            pitch = -0.17453295f;
        *(f32 *)(state + 0x64) = pitch;
        *(f32 *)(state + 0x68) = yaw * 0.6f;
        *(f32 *)(state + 0xE8) = yaw * 0.4f;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        *(f32 *)(state + 0x70) = 2.75f;
    TurnJoint(moby, state, 0, turnRate);
    TurnJoint(moby, state + 0x80, 1, turnRate);
    if (STATE_CHILD)
        moby_copy_joint_transform_to_object(moby, STATE_CHILD, 2, 0);
}
