#include "names.h"
/* func_PAL_L04_00439C28, the PAL copy of func_L04_00434BB0: the same C, where 180 becomes 150,
   120 becomes 100, the two text ids change, the idle timer gets the 50 Hz scale, and the blend
   and smoothing rates are multiplied by 1.44 (1.2 squared) at the end. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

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

typedef int Quad __attribute__((mode(TI)));
extern u8 g_skill_point_zone_flag, g_level_event_flag NOT_SDA, g_level_event_byte, g_unlocked_item_flags;
extern unsigned g_pad_held_flags NOT_SDA;
extern u32 g_request_flag_table[];
extern int g_current_map_index MACRO_ADDR;
extern int g_player_bolts[] __attribute__((sda));
extern u8 g_moby_nibble_table[];
typedef struct { u8 prefix[0x80]; int cost; u8 tail[0x5C]; } WeaponSettings;
extern u8 g_item_l04_record_table[];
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
extern void anim_start_blended_pal(void *,int,int,int);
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
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void moby_set_byte_on_group(int,int);
extern int subtitle_request_voice_line_pal(int,int);
extern int IsPointInCuboid(void *,int);
extern void module_call_table_handler(int);
extern void value_set_entry_by_index_pal(int,int);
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
   linked moby's flags. D_L04_001B2224[1] is set while the cutscene runs. */
void barlow_item_vendor_update_pal(Moby *moby)
{
    BarlowItemVendorUpdateVars *vars = moby->pvars;
    union { Quad q; float f[4]; } target, rotation, difference;
    float smoothing;
    float blend;
    int facing;
    moby_reset_matching_effects_alt(moby);

    switch ((u8)(s8)moby->state) {
    case 0: {
        char *child;
        if (g_game_tick_counter < 2) return;
        if (g_skill_point_zone_flag) {
            Moby *other;
            unsigned index;
            int save;
            other = g_moby_l04_pool[0] + vars->unk_124*256;
            other->state = 2;
            (((OtherVars *)other->pvars))->x9c = 0;
            save = g_current_map_index<<10;
            g_slot_flag_view_a.active[other->uid] = 0;
            g_slot_flag_view_b.active[other->uid] = 0;
            index = (u16)other->uid;
            {
                u8 *entry = &g_moby_nibble_table[((short)index>>1)+save];
                unsigned flags = *entry;
                unsigned value = flags & 0xf8;
                if (index&1) value = flags & 0x8f;
                *entry = value;
            }
            if (vars->unk_12C != -1) DeleteMoby(g_moby_l04_pool[0] + vars->unk_12C*256);
            DeleteMoby(moby);
            return;
        }
        if (g_request_flag_table[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,2,-1);
        }
        moby_reset_vars_defaults(moby);
        vars->child = CreateMoby(0xd99);
        child = vars->child;
        if (child) {
            (((char *)vars->child))[0x30] = (s8)moby->update_dist;
            *(u16 *)((u8 *)((char *)vars->child) + 0x32) = (u16)moby->draw_dist;
            (((char *)vars->child))[0x31] = 1;
            func_002A0F48(vars->child);
            hero_copy_field_to_moby((u8 *)vars->child);
        }
        moby_set_state(moby,1,-1);
        if (g_request_flag_table[0x38 / sizeof(u32)] & 0x8000000) {
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            moby_set_state(moby,4,-1);
            if (vars->unk_12C != -1)
                DeleteMoby(g_moby_l04_pool[0] + vars->unk_12C*256);
        }
        break;
    }
    case 1: {
        Moby *other = g_moby_l04_pool[0] + vars->unk_12C*256;
        if (hero_is_reachable_for_count((u8 *)moby,10,4.0f) &&
            (!other || (u8)(char)other->state == 254 || (u8)(char)other->state == 253)) {
            g_level_event_flag = 1;
            moby->anim_speed = 1.0f;
            level_apply_index_for_key((int)moby);
            req_push_queue((u8 *)g_request_l04_queue,59);
            req_launch_queued(g_request_l04_queue);
            moby_set_state(moby,2,-1);
        }
        break;
    }
    case 2:
        g_cutscene_flags[1] = 1;
        if (g_game_l04_mode == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, moby->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],3.1415929794311523f);
            hero_reset_position_and_direction_pal(&target,&rotation,0,1);
            g_cutscene_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (((u8 *)moby)[0x43] != 1) anim_start_blended_pal(moby,1,0,10);
            if (g_player_bolts[0] < ((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost) moby_set_state(moby,3,-1);
            else moby_set_state(moby,4,-1);
        }
        break;
    case 3:
        if (((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost < g_player_bolts[0]) moby_set_state(moby,4,-1);
        else if (hero_is_reachable_for_count((u8 *)moby,10,2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x12F2,((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost,-1);
            level_apply_index_for_key((int)moby);
        }
        break;
    case 4:
        if (g_player_bolts[0] < ((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost) {
            module_call_table_handler(150);
            moby_set_state(moby,3,-1);
        } else if (hero_is_reachable_for_count((u8 *)moby,10,2.5f) && IsPointInCuboid((&g_hero.motion),vars->cuboid_index)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x12F1,((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost,-1);
            level_apply_index_for_key((int)moby);
            if (g_pad_held_flags & 16) {
                req_push_queue((u8 *)g_request_l04_queue,60);
                req_launch_queued(g_request_l04_queue);
                moby_set_state(moby,5,-1);
            }
        }
        break;
    case 5: {
        Moby *other;
        unsigned index;
        int save;
        g_cutscene_flags[1] = 1;
        if (g_game_l04_mode == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            target.f[0] = 338.0f;
            target.f[1] = 366.81f;
            target.f[2] = 63.0f;
            qcopy(&rotation, moby->rot);
            rotation.f[2] = FastAddRotations(rotation.f[2],-1.5707964897155762f);
            hero_reset_position_and_direction_pal(&target,&rotation,0,1);
            g_cutscene_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= 0xfffe;
            if (((u8 *)moby)[0x21] != 255) moby_set_byte_on_group(((u8 *)moby)[0x21],1);
            if (!g_skill_point_zone_flag) {
                g_player_bolts[0] = g_player_bolts[0] - ((WeaponSettings *)(g_item_l04_record_table + g_item_slot_to_record[0x27]*0xE0))->cost;
                module_call_table_handler(150);
                help_unlock_entry(39);
                moby_handle_request_slot_state(39);
                value_set_entry_by_index_pal(0x122a,-1);
            }
            if (vars->unk_128 != -1) g_moby_l04_pool[0][vars->unk_128*256+0xbc] = 1;
            other = g_moby_l04_pool[0] + vars->unk_124*256;
            other->state = 2;
            (((OtherVars *)other->pvars))->x9c = 0;
            save = g_current_map_index<<10;
            g_slot_flag_view_a.active[other->uid] = 0;
            g_slot_flag_view_b.active[other->uid] = 0;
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
            distance = vec_distance_xy(moby->position,(&g_hero.motion));
            if (distance < 8.0f) {
                angle = fast_arc_tan(g_hero.motion.body_center[0]-moby->position[0],g_hero.motion.body_center[1]-moby->position[1]);
                if (FastDiffRots(moby->rot[2],angle) < 1.5707964897155762f) {
                    if (FastVecLength((g_hero.motion.displacement)) > 0.01f) vars->timer_114 = 100;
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
                vars->timer_118 = FloatToInt(((math_random_float_range(180.0f,300.0f)) * 5.0f + 2.0f) * 0.16666667f);
                angle = FastAddRotations(moby->rot[2],math_random_float_range(-90.0f,90.0f)*turn);
                vec_build_spherical_offset(vars->unk_100,6.0f,angle,math_random_float_range(0.0f,30.0f)*turn);
                FastVecAdd(vars->unk_100,vars->unk_100,moby->position);
            }
            if (vars->timer_114 != 0) {
                qcopy(&target, ((g_hero.motion.body_center)));
                smoothing = 0.04f;
                blend = 0.3f;
            } else qcopy(&target, vars->unk_100);
        }
    } else {
        moby->anim_speed = 0.0f;
        moby->rot[0] = -0.0872664749622345f;
    }
    if (facing) {
        float yaw, pitch;
        qcopy(&rotation, moby->position);
        rotation.f[2] += 2.0f;
        FastVecSub(&difference,&target,&rotation);
        yaw = fast_subtract_rotations(fast_arc_tan(difference.f[0],difference.f[1]),moby->rot[2]);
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
    {
        float scale = 1.44f;
        float speed = smoothing * scale;
        float rate = blend * scale;
        moby_update_eased_node(moby,vars,0,speed,rate);
        moby_update_eased_node(moby,(char *)vars+0x80,1,speed,rate);
    }
    if ((int)vars->child) moby_copy_joint_transform_to_object(moby,vars->child,2,0);
}
