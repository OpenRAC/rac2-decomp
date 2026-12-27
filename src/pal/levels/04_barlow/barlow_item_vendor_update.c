#include "common.h"
#include "globals/request_queue.h"
#include "enums/game_mode.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/save.h"
#include "game/text.h"
#include "game/animation.h"
#include "game/ui.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "structs/pad.h"

extern CheckpointState g_level_l04_state;
extern CheckpointState g_level_l04_checkpoint;
/* barlow_item_vendor_update_pal, the PAL copy of UpdateBarlowItemVendor: the same C, where 180 becomes 150,
   120 becomes 100, the two text ids change, the idle timer gets the 50 Hz scale, and the blend
   and smoothing rates are multiplied by 1.44 (1.2 squared) at the end. */

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowItemVendorUpdateVars {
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
    /* 0x11C */ void *child;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
} BarlowItemVendorUpdateVars;

extern u8 g_skill_point_zone_flag, g_level_event_flag NOT_SDA, g_level_event_byte, g_cheats;
extern u32 g_scene_played_bits[];
extern int g_current_map_index MACRO_ADDR;
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern WeaponRow g_weapon_table_l04[];
extern Moby *g_moby_pool_start_l04[] __attribute__((sda));
extern int g_level_frame_count_l04, g_current_game_mode_l04;
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern RequestQueue g_request_queue_l04;

typedef struct { u8 pad[0x9c]; int x9c; } OtherVars;
extern void moby_reset_matching_effects_alt(char *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern int subtitle_request_voice_line_pal(int,int);
extern void value_set_entry_by_index_pal(int,int);

/* Offers the item in slot 0x27 of g_item_slot_to_record for sale: compares the currency with
   its cost, and on purchase plays a cutscene, charges the cost and clears the
   linked moby's flags. g_weapon_wheel_slot_seven_l04[1] is set while the cutscene runs. */
void barlow_item_vendor_update_pal(Moby *moby)
{
    BarlowItemVendorUpdateVars *vars = moby->pvars;
    union { VecQuad q; float f[4]; } target, rotation, difference;
    float smoothing;
    float blend;
    int facing;
    moby_reset_matching_effects_alt(moby);

    switch ((u8)(s8)moby->state) {
    case 0: {
        char *child;
        if (g_level_frame_count_l04 < 2) return;
        if (g_skill_point_zone_flag) {
            Moby *other;
            unsigned index;
            int save;
            other = &g_moby_pool_start_l04[0][vars->unk_124];
            other->state = 2;
            (((OtherVars *)other->pvars))->x9c = 0;
            save = g_current_map_index<<10;
            g_level_l04_state.mobys.gone[other->uid] = 0;
            g_level_l04_checkpoint.mobys.gone[other->uid] = 0;
            index = (u16)other->uid;
            {
                u8 *entry = &g_moby_nibble_table[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            if (vars->unk_12C != -1) DeleteMoby(&g_moby_pool_start_l04[0][vars->unk_12C]);
            DeleteMoby(moby);
            return;
        }
        if (g_scene_played_bits[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,2,-1);
        }
        moby_reset_vars_defaults(moby);
        vars->child = CreateMoby(0xd99);
        child = vars->child;
        if (child) {
            (((char *)vars->child))[0x30] = (s8)moby->update_dist;
            *(u16 *)((u8 *)(vars->child) + 0x32) = (u16)moby->draw_dist;
            (((char *)vars->child))[0x31] = 1;
            refresh_moby_spatial_bounds(vars->child);
            moby_copy_hero_light(vars->child);
        }
        moby_set_state(moby,1,-1);
        if (g_scene_played_bits[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,4,-1);
            if (vars->unk_12C != -1)
                DeleteMoby(&g_moby_pool_start_l04[0][vars->unk_12C]);
        }
        break;
    }
    case 1: {
        Moby *other = &g_moby_pool_start_l04[0][vars->unk_12C];
        if (hero_is_reachable_for_count(moby,10,4.0f) &&
            (!other || (u8)(char)other->state == MOBY_FREE || (u8)(char)other->state == MOBY_DELETED)) {
            g_level_event_flag = 1;
            moby->anim_speed = 1.0f;
            level_apply_index_for_key((int)moby);
            req_push_queue(&g_request_queue_l04,59);
            req_launch_queued(&g_request_queue_l04);
            moby_set_state(moby,2,-1);
        }
        break;
    }
    case 2:
        g_weapon_wheel_slot_seven_l04[1] = 1;
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, moby->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],3.141593f);
            hero_reset_position_and_direction_pal(&target,&rotation,0,1);
            g_weapon_wheel_slot_seven_l04[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            if (g_player_bolts[0] < (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price) moby_set_state(moby,3,-1);
            else moby_set_state(moby,4,-1);
        }
        break;
    case 3:
        if ((&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price < g_player_bolts[0]) moby_set_state(moby,4,-1);
        else if (hero_is_reachable_for_count(moby,10,2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x12F2,(&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price,-1);
            level_apply_index_for_key((int)moby);
        }
        break;
    case 4:
        if (g_player_bolts[0] < (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price) {
            module_call_table_handler(150);
            moby_set_state(moby,3,-1);
        } else if (hero_is_reachable_for_count(moby,10,2.5f) && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x12F1,(&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price,-1);
            level_apply_index_for_key((int)moby);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l04,60);
                req_launch_queued(&g_request_queue_l04);
                moby_set_state(moby,5,-1);
            }
        }
        break;
    case 5: {
        Moby *other;
        unsigned index;
        int save;
        g_weapon_wheel_slot_seven_l04[1] = 1;
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, moby->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],-1.5707965f);
            hero_reset_position_and_direction_pal(&target,&rotation,0,1);
            g_weapon_wheel_slot_seven_l04[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (((u8 *)moby)[0x21] != 255) moby_set_byte_on_group(((u8 *)moby)[0x21],1);
            if (!g_skill_point_zone_flag) {
                g_player_bolts[0] = g_player_bolts[0] - (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price;
                module_call_table_handler(150);
                help_unlock_entry(39);
                moby_handle_request_slot_state(39);
                value_set_entry_by_index_pal(0x122a,-1);
            }
            if (vars->unk_128 != -1) g_moby_pool_start_l04[0][vars->unk_128].command = 1;
            other = &g_moby_pool_start_l04[0][vars->unk_124];
            other->state = 2;
            (((OtherVars *)other->pvars))->x9c = 0;
            save = g_current_map_index<<10;
            g_level_l04_state.mobys.gone[other->uid] = 0;
            g_level_l04_checkpoint.mobys.gone[other->uid] = 0;
            index = (u16)other->uid;
            {
                u8 *entry = &g_moby_nibble_table[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            subtitle_request_voice_line_pal(0x9dc,0x33);
            MemcardSave(0,-1);
            DeleteMoby(moby);
            return;
        }
        break;
    }
    }
    smoothing = 0.02f;
    blend = 0.3f;
    facing = 0;
    if ((u8)(s8)moby->state >= 2) {
        moby->rot[0] = 0.0f;
        if (((u8 *)moby)[0x43] == 1) {
            float distance, angle;
            facing = 1;
            distance = vec_distance_xy(moby->position,g_hero.motion.pos);
            if (distance < 8.0f) {
                angle = fast_arc_tan(g_hero.motion.body_center[0]-moby->position[0],g_hero.motion.body_center[1]-moby->position[1]);
                if (FastDiffRots(moby->rot[2],angle) < 1.5707965f) {
                    if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer_114 = 100;
                    else fast_dec_word_timer((int *)&vars->timer_114);
                } else goto stopTracking;
            } else {
stopTracking:
                if (vars->timer_114) {
                    vars->timer_114 = 0;
                    qcopy(vars->unk_100, g_hero.motion.body_center);
                }
            }
            if (fast_dec_word_timer((int *)&vars->timer_118)) {
                float turn = 0.017453294f;
                vars->timer_118 = FloatToInt(((math_random_float_range(180.0f,300.0f)) * 5.0f + 2.0f) * 0.16666667f);
                angle = FastAddRotations(moby->rot[2],math_random_float_range(-90.0f,90.0f)*turn);
                vec_build_spherical_offset(vars->unk_100,6.0f,angle,math_random_float_range(0.0f,30.0f)*turn);
                FastVecAdd(vars->unk_100,vars->unk_100,moby->position);
            }
            if (vars->timer_114 != 0) {
                qcopy(&target, g_hero.motion.body_center);
                smoothing = 0.04f;
                blend = 0.3f;
            } else qcopy(&target, vars->unk_100);
        }
    } else {
        moby->anim_speed = 0.0f;
        moby->rot[0] = -0.087266475f;
    }
    if (facing) {
        float yaw, pitch;
        qcopy(&rotation, moby->position);
        rotation.f[2] += 2.0f;
        FastVecSub(&difference,&target,&rotation);
        yaw = fast_subtract_rotations(fast_arc_tan(difference.f[0],difference.f[1]),moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&difference),difference.f[2]);
        if (yaw > 1.5707965f) yaw = 1.5707965f;
        else if (yaw < -1.5707965f) yaw = -1.5707965f;
        if (pitch > 0.52359885f) pitch = 0.52359885f;
        else if (pitch < -0.52359885f) pitch = -0.52359885f;
        vars->pitch = pitch;
        vars->unk_68 = yaw*0.6f;
        vars->unk_E8 = yaw*0.4f;
    }
    if (g_cheats) vars->unk_70 = 2.75f;
    {
        float scale = 1.44f;
        float speed = smoothing * scale;
        float rate = blend * scale;
        joint_turn_update(moby,vars,0,speed,rate);
        joint_turn_update(moby,(char *)vars+0x80,1,speed,rate);
    }
    if ((int)vars->child) moby_copy_joint_transform_to_object(moby,vars->child,2,0);
}
