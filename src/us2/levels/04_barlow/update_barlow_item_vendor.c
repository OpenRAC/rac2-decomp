#include "common.h"
#include "enums/text_id_us2.h"
#include "enums/item_id.h"
#include "globals/request_queue.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/save.h"
#include "game/text.h"
#include "game/ui.h"
#include "vector_math.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CheckpointState g_level_state_l04;
extern CheckpointState g_level_checkpoint_l04;

#include "pvars/barlow_item_vendor.h"
#include "structs/pad.h"

extern u8 g_has_thermanator, g_level_event_flag NOT_SDA, g_level_event_byte, g_cheats;
extern u32 g_scene_played_bits[];
extern int g_current_map_index MACRO_ADDR;
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_moby_kill_counts[];
extern WeaponRow g_weapon_table_l04[];
extern Moby *g_moby_pool_start_l04[] __attribute__((sda));
extern int g_level_frame_count_l04, g_current_game_mode_l04;
extern int g_weapon_wheel_slot_seven_l04[] __attribute__((sda));
extern RequestQueue g_request_queue_l04;

extern int subtitle_request_voice_line_us2(int,int);
extern void msg_box_show_short_text_id_us2(int,int);

/* Offers the item in slot 0x27 of g_item_slot_to_record for sale: compares the currency with
   its cost, and on purchase plays a cutscene, charges the cost and clears the
   linked object's flags. g_weapon_wheel_slot_seven_l04[1] is set while the cutscene runs. */
void UpdateBarlowItemVendor_us2(Moby *object)
{
    BarlowItemVendorVars *vars = object->pvars;
    union { VecQuad q; float f[4]; } target, rotation, difference;
    float smoothing;
    float blend = 0.3f;
    int facing;
    moby_reset_matching_effects_alt(object);

    switch ((u8)(s8)object->state) {
    case 0: {
        Moby *child;
        if (g_level_frame_count_l04 < 2) return;
        if (g_has_thermanator) {
            Moby *other;
            unsigned index;
            int save;
            other = &g_moby_pool_start_l04[0][vars->linked_moby];
            other->state = 2;
            ((Moby *)other->pvars)->ray_collision = 0;
            save = g_current_map_index<<10;
            g_level_state_l04.mobys.gone[other->uid] = 0;
            g_level_checkpoint_l04.mobys.gone[other->uid] = 0;
            index = (u16)other->uid;
            {
                u8 *entry = &g_moby_kill_counts[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            if (vars->moby_to_delete != -1) DeleteMoby(&g_moby_pool_start_l04[0][vars->moby_to_delete]);
            DeleteMoby(object);
            return;
        }
        if (g_scene_played_bits[0x38 / sizeof(u32)] & 0x8000000) {
            if (object->next_seq != 1) anim_start_blended(object,1,0,10);
            moby_set_state(object,2,-1);
        }
        moby_reset_vars_defaults(object);
        vars->child = CreateMoby(0xd99);
        child = vars->child;
        if (child) {
            (((char *)vars->child))[0x30] = (s8)object->update_dist;
            vars->child->draw_dist = object->draw_dist;
            (((char *)vars->child))[0x31] = 1;
            refresh_moby_spatial_bounds(vars->child);
            moby_copy_hero_light(vars->child);
        }
        moby_set_state(object,1,-1);
        if (g_scene_played_bits[0x38 / sizeof(u32)] & 0x8000000) {
            if (object->next_seq != 1) anim_start_blended(object,1,0,10);
            moby_set_state(object,4,-1);
            if (vars->moby_to_delete != -1)
                DeleteMoby(&g_moby_pool_start_l04[0][vars->moby_to_delete]);
        }
        break;
    }
    case 1: {
        Moby *other = &g_moby_pool_start_l04[0][vars->moby_to_delete];
        if (hero_is_reachable_for_count(object,10,4.0f) &&
            (!other || (u8)(char)other->state == MOBY_FREE || (u8)(char)other->state == MOBY_DELETED)) {
            g_level_event_flag = 1;
            object->anim_speed = 1.0f;
            level_apply_index_for_key(object);
            req_push_queue(&g_request_queue_l04,59);
            req_launch_queued(&g_request_queue_l04);
            moby_set_state(object,2,-1);
        }
        break;
    }
    case 2:
        g_weapon_wheel_slot_seven_l04[1] = 1;
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, object->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],DEG(180));
            hero_reset_position_and_direction(&target,&rotation,0,1);
            g_weapon_wheel_slot_seven_l04[1] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            if (object->next_seq != 1) anim_start_blended(object,1,0,10);
            if (g_player_bolts[0] < (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price) moby_set_state(object,3,-1);
            else moby_set_state(object,4,-1);
        }
        break;
    case 3:
        if ((&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price < g_player_bolts[0]) moby_set_state(object,4,-1);
        else if (hero_is_reachable_for_count(object,10,2.5f)) {
            hud_show_bolts_for_l00(180);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_TO_BUY_THE_THERMANATOR,(&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price,-1);
            level_apply_index_for_key(object);
        }
        break;
    case 4:
        if (g_player_bolts[0] < (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price) {
            hud_show_bolts_for_l00(180);
            moby_set_state(object,3,-1);
        } else if (hero_is_reachable_for_count(object,10,2.5f) && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index)) {
            hud_show_bolts_for_l00(180);
            text_print_localized_formatted(TEXT_BUY_THERMANATOR_FOR_BOLTS,(&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price,-1);
            level_apply_index_for_key(object);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l04,60);
                req_launch_queued(&g_request_queue_l04);
                moby_set_state(object,5,-1);
            }
        }
        break;
    case 5: {
        Moby *other;
        unsigned index;
        int save;
        g_weapon_wheel_slot_seven_l04[1] = 1;
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, object->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],-DEG(90));
            hero_reset_position_and_direction(&target,&rotation,0,1);
            g_weapon_wheel_slot_seven_l04[1] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            if (object->group != 255) moby_set_group_command(object->group,1);
            if (!g_has_thermanator) {
                g_player_bolts[0] = g_player_bolts[0] - (&g_weapon_table_l04[g_item_slot_to_record[ITEM_THERMANATOR]])->price;
                hud_show_bolts_for_l00(180);
                give_item(ITEM_THERMANATOR);
                hero_equip_item(ITEM_THERMANATOR);
                msg_box_show_short_text_id_us2(TEXT_YOU_GOT_THE_THERMANATOR,-1);
            }
            if (vars->moby_to_switch_on != -1) g_moby_pool_start_l04[0][vars->moby_to_switch_on].command = 1;
            other = &g_moby_pool_start_l04[0][vars->linked_moby];
            other->state = 2;
            ((Moby *)other->pvars)->ray_collision = 0;
            save = g_current_map_index<<10;
            g_level_state_l04.mobys.gone[other->uid] = 0;
            g_level_checkpoint_l04.mobys.gone[other->uid] = 0;
            index = (u16)other->uid;
            {
                u8 *entry = &g_moby_kill_counts[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            subtitle_request_voice_line_us2(0x9dc,0x33);
            MemcardSave(0,-1);
            DeleteMoby(object);
            return;
        }
        break;
    }
    }
    smoothing = 0.02f;
    facing = 0;
    if ((u8)(s8)object->state >= 2) {
        object->rot[0] = 0.0f;
        if (object->next_seq == 1) {
            float distance, angle;
            facing = 1;
            distance = vec_distance_xy(object->position,g_hero.motion.pos);
            if (distance < 8.0f) {
                angle = fast_arc_tan(g_hero.motion.body_center[0]-object->position[0],g_hero.motion.body_center[1]-object->position[1]);
                if (FastDiffRots(object->rot[2],angle) < DEG(90)) {
                    if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer_114 = 120;
                    else fast_dec_word_timer(&vars->timer_114);
                } else goto stopTracking;
            } else {
stopTracking:
                if (vars->timer_114) {
                    vars->timer_114 = 0;
                    qcopy(vars->look_target, g_hero.motion.body_center);
                }
            }
            if (fast_dec_word_timer(&vars->timer_118)) {
                float turn = DEG(1);
                vars->timer_118 = FloatToInt(math_random_float_range(180.0f,300.0f));
                angle = FastAddRotations(object->rot[2],math_random_float_range(-90.0f,90.0f)*turn);
                vec_build_spherical_offset(vars->look_target,6.0f,angle,math_random_float_range(0.0f,30.0f)*turn);
                FastVecAdd(vars->look_target,vars->look_target,object->position);
            }
            if (vars->timer_114 != 0) {
                qcopy(&target, g_hero.motion.body_center);
                smoothing = 0.04f;
            } else qcopy(&target, vars->look_target);
        }
    } else {
        object->anim_speed = 0.0f;
        object->rot[0] = -DEG(5);
    }
    if (facing) {
        float yaw, pitch;
        qcopy(&rotation, object->position);
        rotation.f[2] += 2.0f;
        FastVecSub(&difference,&target,&rotation);
        yaw = fast_subtract_rotations(fast_arc_tan(difference.f[0],difference.f[1]),object->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(&difference),difference.f[2]);
        if (yaw > DEG(90)) yaw = DEG(90);
        else if (yaw < -DEG(90)) yaw = -DEG(90);
        if (pitch > DEG(30)) pitch = DEG(30);
        else if (pitch < -DEG(30)) pitch = -DEG(30);
        vars->head_turn.goal[1] = pitch;
        vars->head_turn.goal[2] = yaw*0.6f;
        vars->neck_turn.goal[2] = yaw*0.4f;
    }
    if (g_cheats) vars->head_turn.scale = 2.75f;
    joint_turn_update(object,vars,0,smoothing,blend);
    joint_turn_update(object,&vars->neck_turn,1,smoothing,blend);
    if ((int)vars->child) moby_copy_joint_transform_to_object(object,vars->child,2,0);
}
