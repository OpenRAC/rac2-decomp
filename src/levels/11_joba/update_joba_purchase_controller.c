#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateJobaPurchaseControllerVars {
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
    /* 0x11E */ s16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 unk_124;
} UpdateJobaPurchaseControllerVars;

typedef struct BarlowUtilityQueueView BarlowUtilityQueueView;
extern u8 g_inventory_have_flags, g_unlocked_item_flags;
extern u32 g_object_state_flags_d NOT_SDA;
extern u32 g_pad_held_flags NOT_SDA;
extern u8 g_item_slot_to_record[];
extern int g_player_bolts MACRO_ADDR;
extern u8 g_request_l11_queue[];
typedef struct {
    u8 pad[0x30];
    float position[4];
    u8 pad40[0x30];
    float rotation[4];
} VendorRecord;
extern VendorRecord *g_arena_camera_table[] MACRO_ADDR;
typedef struct {
    u8 pad[0x80];
    int price;
    u8 tail[0x5C];
} VendorOffer;
extern VendorOffer g_item_l11_record_table[];
/* The dialogue gate is written before each poll and cleared on completion. */
extern volatile int g_arena_script_flags[] MACRO_ADDR;
extern int g_arena_state[] MACRO_ADDR;
extern void moby_reset_matching_effects_alt(u8 *);
extern void moby_set_state(u8 *, int, int);
extern void moby_reset_vars_defaults(char *);
extern int IsPointInCuboid(char *, int);
extern int req_push_queue(u8 *, int);
extern int req_launch_queued(BarlowUtilityQueueView *);
extern int game_is_either_mode_two(void);
extern void hero_reset_position_and_direction(float *, float *, int, int);
extern int hero_is_reachable_for_count(u8 *, int, float);
extern void module_call_table_handler(int);
extern void text_print_localized_formatted(int, int, int);
extern void level_apply_index_for_key(int);
extern void moby_set_byte_on_group(int, int);
extern void help_unlock_entry(int);
extern void value_set_entry_by_index(int, int);
extern int MemcardSave(int, int);
extern void DeleteMoby(void *);
extern int FastDecTimer(void *);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern void anim_start_blended(u8 *, int, int, int);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastVecLength(void *);
extern int fast_dec_word_timer(void *);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void FastVecAdd(float *, float *, float *);
extern void FastVecSub(float *, float *, float *);
extern float fast_subtract_rotations(float, float);
extern float vec_length_xy(void *);
extern void moby_update_eased_node(char *, u8 *, char *, float, float);

/* Updates the Shady Salesman (moby class 3733): he waits for the hero, offers an item for bolts, takes payment, and turns his head to watch the hero. */
void UpdateJobaPurchaseController(Moby *object) {
    float destination[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    UpdateJobaPurchaseControllerVars *vars = object->pvars;
    int index, tracking;
    float rate;
    float yaw, pitch, distance, yaw_offset, pitch_offset, heading;
    moby_reset_matching_effects_alt(object);
    switch (object->state) {
    case 0:
        if (g_inventory_have_flags) { DeleteMoby(object); return; }
        if (g_object_state_flags_d & 0x800) moby_set_state(object, 2, -1);
        else moby_set_state(object, 1, -1);
        moby_reset_vars_defaults((char *)object);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) && req_push_queue(g_request_l11_queue, 0x6B)) {
            level_apply_index_for_key((int)object);
            req_launch_queued((BarlowUtilityQueueView *)g_request_l11_queue);
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        g_arena_script_flags[0] = 1;
        if (g_arena_state[0] == 2) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            VendorRecord *record;
            g_arena_script_flags[0] = 0;
            record = (VendorRecord *)((u32)g_arena_camera_table[0] + vars->cuboid_index * sizeof(VendorRecord));
            hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
            object->in_view = 1;
            *(u16 *)((u8 *)object + 0x34) &= 0xFFFE;
            if (g_player_bolts < ((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price) moby_set_state(object, 3, -1);
            else moby_set_state(object, 4, -1);
        }
        break;
    case 3:
        if (((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price < g_player_bolts) {
            moby_set_state(object, 4, -1);
        } else if (hero_is_reachable_for_count(object, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27BC, ((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price, -1);
            level_apply_index_for_key((int)object);
        }
        break;
    case 4:
        if (g_player_bolts < ((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price) {
            module_call_table_handler(180);
            moby_set_state(object, 3, -1);
        } else if (hero_is_reachable_for_count(object, 10, 2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x27BB, ((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price, -1);
            level_apply_index_for_key((int)object);
            if ((g_pad_held_flags & 0x10) && req_push_queue(g_request_l11_queue, 0x6C)) {
                req_launch_queued((BarlowUtilityQueueView *)g_request_l11_queue);
                moby_set_state(object, 5, -1);
            }
        }
        break;
    case 5:
        g_arena_script_flags[0] = 1;
        if (g_arena_state[0] == 2) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_arena_script_flags[0] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            if (object->group != MOBY_NO_GROUP) moby_set_byte_on_group(object->group, 1);
            if (!g_inventory_have_flags) {
                g_player_bolts = g_player_bolts - ((VendorOffer *)((u32)g_item_l11_record_table + g_item_slot_to_record[8] * sizeof(VendorOffer)))->price;
                module_call_table_handler(180);
                help_unlock_entry(8);
            }
            index = vars->unk_124;
            if (index != -1) {
                VendorRecord *record = (VendorRecord *)((u32)g_arena_camera_table[0] + index * sizeof(VendorRecord));
                hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
            }
            value_set_entry_by_index(0x1230, -1);
            MemcardSave(0, -1);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (object->state != 0) {
        if (object->next_seq == 0 && FastDecTimer(&vars->timer_11E)) {
            vars->timer_11E = FloatToInt(math_random_float_range(1200.0f, 2400.0f));
            if (object->next_seq != 1) anim_start_blended(object, 1, 0, 10);
        } else if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != 0) {
            anim_start_blended(object, 0, 0, 10);
        }
    }
    tracking = 0;
    rate = 0.02f;
    if (object->next_seq == 0) {
        tracking = 1;
        distance = vec_distance_xy(object->position, g_hero.motion.pos);
        if (distance < 8.0f && FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - object->position[0], g_hero.motion.body_center[1] - object->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer_114 = 120;
            else fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            yaw_offset = math_random_float_range(-90.0f, 90.0f);
            heading = FastAddRotations(object->rot[2], yaw_offset * 0.017453294f);
            pitch_offset = math_random_float_range(0, 30.0f);
            vec_build_spherical_offset(vars->unk_100, 6.0f, heading, pitch_offset * 0.017453294f);
            FastVecAdd(vars->unk_100, vars->unk_100, object->position);
        }
        if (vars->timer_114) {
            qcopy(destination, g_hero.motion.body_center);
            rate = 0.04f;
        } else qcopy(destination, vars->unk_100);
    }
    if (tracking) {
        qcopy(origin, object->position);
        origin[2] += 2.0f;
        FastVecSub(difference, destination, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(difference[0], difference[1]), object->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(difference), difference[2]);
        if (yaw > 1.5707965f) yaw = 1.5707965f;
        else if (yaw < -1.5707965f) yaw = -1.5707965f;
        if (pitch > 0.52359885f) pitch = 0.52359885f;
        else if (pitch < -0.52359885f) pitch = -0.52359885f;
        vars->pitch = pitch;
        vars->unk_68 = yaw * 0.6f;
        vars->unk_E8 = yaw * 0.4f;
    }
    if (g_unlocked_item_flags) vars->unk_70 = 2.75f;
    for (index = 0; index < 2; index++)
        moby_update_eased_node((char *)object, (u8 *)vars + index * 0x80, (char *)index, rate, 0.3f);
    return;
}
