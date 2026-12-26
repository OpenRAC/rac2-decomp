#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBarlowItemVendorVars {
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
} UpdateBarlowItemVendorVars;

extern u8 g_skill_point_zone_flag, g_level_event_flag NOT_SDA, g_level_event_byte, g_unlocked_item_flags;
extern unsigned g_pad_held_flags NOT_SDA;
extern u32 g_request_flag_table[];
extern int g_current_map_index MACRO_ADDR;
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern WeaponRow g_item_l04_record_table[];
extern u8 g_item_slot_to_record[];
extern char *g_moby_l04_pool[] __attribute__((sda));
extern int g_game_tick_counter, g_game_l04_mode;
extern int g_cutscene_flags[] __attribute__((sda));
extern char g_request_l04_queue[];
typedef struct { u8 pad[0x464]; u8 active[0]; } SlotFlagView;
typedef struct { u8 pad[0x9c]; int x9c; } OtherVars;
extern SlotFlagView g_slot_flag_view_a, g_slot_flag_view_b;
extern void moby_reset_matching_effects_alt(char *);
extern void DeleteMoby(char *);
extern void anim_start_blended(void *,int,int,int);
extern void moby_set_state(void *,int,int);
extern void moby_reset_vars_defaults(char *);
extern void func_002A0F48(void *);
extern void hero_copy_field_to_moby(u8 *);
extern int hero_is_reachable_for_count(u8 *,int,float);
extern void level_apply_index_for_key(int);
extern int req_push_queue(u8 *,int);
extern int req_launch_queued(void *);
extern int game_is_either_mode_two(void);
extern float FastAddRotations(float,float);
extern void hero_reset_position_and_direction(void *,void *,int,int);
extern void moby_set_byte_on_group(int,int);
extern int subtitle_request_voice_line(int,int);
extern int IsPointInCuboid(void *,int);
extern void module_call_table_handler(int);
extern void value_set_entry_by_index(int,int);
extern int MemcardSave(int,int);
extern void text_print_localized_formatted(int,int,int);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern float vec_distance_xy(void *,void *);
extern float fast_arc_tan(float,float);
extern float FastDiffRots(float,float);
extern float vec_length_xy(void *);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float,float);
extern int FloatToInt(float);
extern void moby_copy_joint_transform_to_object(void *,void *,int,int);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *);
extern void help_unlock_entry(int);
extern float fast_subtract_rotations(float,float);
extern void vec_build_spherical_offset(float *,float,float,float);
extern int moby_handle_request_slot_state(int);

/* Offers the item in slot 0x27 of D_00139568 for sale: compares the currency with
   its cost, and on purchase plays a cutscene, charges the cost and clears the
   linked object's flags. D_L04_001B2224[1] is set while the cutscene runs. */
void UpdateBarlowItemVendor(Moby *object)
{
    UpdateBarlowItemVendorVars *vars = object->pvars;
    union { VecQuad q; float f[4]; } target, rotation, difference;
    float smoothing;
    float blend = 0.3f;
    int facing;
    moby_reset_matching_effects_alt(object);

    switch ((u8)(s8)object->state) {
    case 0: {
        char *child;
        if (g_game_tick_counter < 2) return;
        if (g_skill_point_zone_flag) {
            char *other;
            unsigned index;
            int save;
            other = g_moby_l04_pool[0] + vars->unk_124*256;
            other[0x20] = 2;
            (*(OtherVars **)(other+0x68))->x9c = 0;
            save = g_current_map_index<<10;
            g_slot_flag_view_a.active[*(short *)((u8 *)other + 0xb2)] = 0;
            g_slot_flag_view_b.active[*(short *)((u8 *)other + 0xb2)] = 0;
            index = *(u16 *)((u8 *)other + 0xb2);
            {
                u8 *entry = &g_moby_nibble_table[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            if (vars->unk_12C != -1) DeleteMoby(g_moby_l04_pool[0] + vars->unk_12C*256);
            DeleteMoby(object);
            return;
        }
        if (g_request_flag_table[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)object)[0x43] != 1) anim_start_blended(object,1,0,10);
            moby_set_state(object,2,-1);
        }
        moby_reset_vars_defaults(object);
        vars->child = CreateMoby(0xd99 /* moby class 3481 */);
        child = vars->child;
        if (child) {
            (((char *)vars->child))[0x30] = (s8)object->update_dist;
            *(u16 *)((u8 *)((char *)vars->child) + 0x32) = *(u16 *)((u8 *)object + 0x32);
            (((char *)vars->child))[0x31] = 1;
            func_002A0F48(vars->child);
            hero_copy_field_to_moby((u8 *)vars->child);
        }
        moby_set_state(object,1,-1);
        if (g_request_flag_table[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)object)[0x43] != 1) anim_start_blended(object,1,0,10);
            moby_set_state(object,4,-1);
            if (vars->unk_12C != -1)
                DeleteMoby(g_moby_l04_pool[0] + vars->unk_12C*256);
        }
        break;
    }
    case 1: {
        char *other = g_moby_l04_pool[0] + vars->unk_12C*256;
        if (hero_is_reachable_for_count((u8 *)object,10,4.0f) &&
            (!other || (u8)other[0x20] == 254 || (u8)other[0x20] == 253)) {
            g_level_event_flag = 1;
            *(float *)((u8 *)object + 0x48) = 1.0f;
            level_apply_index_for_key((int)object);
            req_push_queue((u8 *)g_request_l04_queue,59);
            req_launch_queued(g_request_l04_queue);
            moby_set_state(object,2,-1);
        }
        break;
    }
    case 2:
        g_cutscene_flags[1] = 1;
        if (g_game_l04_mode == 2) {
            object->in_view = 0;
            *(u16 *)((u8 *)object + 0x34) |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, object->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],3.1415929794311523f);
            hero_reset_position_and_direction(&target,&rotation,0,1);
            g_cutscene_flags[1] = 0;
            object->in_view = 1;
            *(u16 *)((u8 *)object + 0x34) &= 0xfffe;
            if (((u8 *)object)[0x43] != 1) anim_start_blended(object,1,0,10);
            if (g_player_bolts[0] < (&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price) moby_set_state(object,3,-1);
            else moby_set_state(object,4,-1);
        }
        break;
    case 3:
        if ((&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price < g_player_bolts[0]) moby_set_state(object,4,-1);
        else if (hero_is_reachable_for_count((u8 *)object,10,2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27a0,(&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price,-1);
            level_apply_index_for_key((int)object);
        }
        break;
    case 4:
        if (g_player_bolts[0] < (&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price) {
            module_call_table_handler(180);
            moby_set_state(object,3,-1);
        } else if (hero_is_reachable_for_count((u8 *)object,10,2.5f) && IsPointInCuboid((&g_hero.motion),vars->cuboid_index)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x279f,(&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price,-1);
            level_apply_index_for_key((int)object);
            if (g_pad_held_flags & 16) {
                req_push_queue((u8 *)g_request_l04_queue,60);
                req_launch_queued(g_request_l04_queue);
                moby_set_state(object,5,-1);
            }
        }
        break;
    case 5: {
        char *other;
        unsigned index;
        int save;
        g_cutscene_flags[1] = 1;
        if (g_game_l04_mode == 2) {
            object->in_view = 0;
            *(u16 *)((u8 *)object + 0x34) |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, object->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],-1.5707964897155762f);
            hero_reset_position_and_direction(&target,&rotation,0,1);
            g_cutscene_flags[1] = 0;
            object->in_view = 1;
            *(u16 *)((u8 *)object + 0x34) &= 0xfffe;
            if (((u8 *)object)[0x21] != 255) moby_set_byte_on_group(((u8 *)object)[0x21],1);
            if (!g_skill_point_zone_flag) {
                g_player_bolts[0] = g_player_bolts[0] - (&g_item_l04_record_table[g_item_slot_to_record[0x27]])->price;
                module_call_table_handler(180);
                help_unlock_entry(39);
                moby_handle_request_slot_state(39);
                value_set_entry_by_index(0x122a,-1);
            }
            if (vars->unk_128 != -1) g_moby_l04_pool[0][vars->unk_128*256+0xbc] = 1;
            other = g_moby_l04_pool[0] + vars->unk_124*256;
            other[0x20] = 2;
            (*(OtherVars **)(other+0x68))->x9c = 0;
            save = g_current_map_index<<10;
            g_slot_flag_view_a.active[*(short *)((u8 *)other + 0xb2)] = 0;
            g_slot_flag_view_b.active[*(short *)((u8 *)other + 0xb2)] = 0;
            index = *(u16 *)((u8 *)other + 0xb2);
            {
                u8 *entry = &g_moby_nibble_table[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            subtitle_request_voice_line(0x9dc,0x33);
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
        *(float *)((u8 *)object + 0xf0) = 0.0f;
        if (((u8 *)object)[0x43] == 1) {
            float distance, angle;
            facing = 1;
            distance = vec_distance_xy(object->position,(&g_hero.motion));
            if (distance < 8.0f) {
                angle = fast_arc_tan(g_hero.motion.body_center[0]-*(float *)((u8 *)object + 0x10),g_hero.motion.body_center[1]-*(float *)((u8 *)object + 0x14));
                if (FastDiffRots(*(float *)((u8 *)object + 0xf8),angle) < 1.5707964897155762f) {
                    if (FastVecLength((g_hero.motion.displacement)) > 0.01f) vars->timer_114 = 120;
                    else fast_dec_word_timer((int *)&vars->timer_114);
                } else goto stopTracking;
            } else {
stopTracking:
                if (vars->timer_114) {
                    vars->timer_114 = 0;
                    qcopy(vars->unk_100, ((g_hero.motion.body_center)));
                }
            }
            if (fast_dec_word_timer((int *)&vars->timer_118)) {
                float turn = 0.01745329424738884f;
                vars->timer_118 = FloatToInt(math_random_float_range(180.0f,300.0f));
                angle = FastAddRotations(*(float *)((u8 *)object + 0xf8),math_random_float_range(-90.0f,90.0f)*turn);
                vec_build_spherical_offset(vars->unk_100,6.0f,angle,math_random_float_range(0.0f,30.0f)*turn);
                FastVecAdd(vars->unk_100,vars->unk_100,object->position);
            }
            if (vars->timer_114 != 0) {
                qcopy(&target, ((g_hero.motion.body_center)));
                smoothing = 0.04f;
            } else qcopy(&target, vars->unk_100);
        }
    } else {
        *(float *)((u8 *)object + 0x48) = 0.0f;
        *(float *)((u8 *)object + 0xf0) = -0.0872664749622345f;
    }
    if (facing) {
        float yaw, pitch;
        qcopy(&rotation, object->position);
        rotation.f[2] += 2.0f;
        FastVecSub(&difference,&target,&rotation);
        yaw = fast_subtract_rotations(fast_arc_tan(difference.f[0],difference.f[1]),*(float *)((u8 *)object + 0xf8));
        pitch = -fast_arc_tan(vec_length_xy(&difference),difference.f[2]);
        if (yaw > 1.5707964897155762f) yaw = 1.5707964897155762f;
        else if (yaw < -1.5707964897155762f) yaw = -1.5707964897155762f;
        if (pitch > 0.523598849773407f) pitch = 0.523598849773407f;
        else if (pitch < -0.523598849773407f) pitch = -0.523598849773407f;
        vars->pitch = pitch;
        vars->unk_68 = yaw*0.6f;
        vars->unk_E8 = yaw*0.4f;
    }
    if (g_unlocked_item_flags) vars->unk_70 = 2.75f;
    moby_update_eased_node(object,vars,0,smoothing,blend);
    moby_update_eased_node(object,(char *)vars+0x80,1,smoothing,blend);
    if ((int)vars->child) moby_copy_joint_transform_to_object(object,vars->child,2,0);
}
