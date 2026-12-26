#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/animation.h"
/* func_PAL_L11_004676D0, the PAL copy of func_L11_004618C0: the same C with 50 Hz timers, sound ids and
   both look rates scaled by 1.44 (1.2 squared), which the two calls at the end share. */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"
typedef struct BarlowUtilityQueueView BarlowUtilityQueueView;
extern u8 g_inventory_have_flags, g_cheats;
extern u32 g_object_state_flags_d NOT_SDA;
extern u32 g_pad_held_flags NOT_SDA;
extern int g_player_bolts MACRO_ADDR;
extern u8 g_request_l11_queue[];
typedef struct {
    u8 pad[0x30];
    float position[4];
    u8 pad40[0x30];
    float rotation[4];
} VendorRecord;
extern VendorRecord *g_arena_camera_table[] MACRO_ADDR;
extern WeaponRow g_weapon_l11_table[];
extern int g_level_state_flags[] __attribute__((sda));
extern int g_arena_state[] MACRO_ADDR;
extern void moby_reset_matching_effects_alt(u8 *);
extern void hero_reset_position_and_direction_pal(float *, float *, int, int);
extern void level_apply_index_for_key(int);
extern void value_set_entry_by_index_pal(int, int);
extern int FastDecTimer(void *);
extern void anim_start_blended_pal(u8 *, int, int, int);

/* Per-frame update of the Joba vendor: it waits for the player, runs the purchase flow (price check, prompts, bolts and unlock) and keeps its head turned toward the player (PAL: 50 Hz timings). */
void joba_purchase_controller_update_pal(Moby *moby) {
    float destination[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    u8 *vars = moby->pvars;
    int record_index, tracking;
    float rate, blend;
    float yaw, pitch, distance, yaw_jitter, pitch_jitter, heading;
    moby_reset_matching_effects_alt(moby);
    switch ((moby->state)) {
    case 0:
        if (g_inventory_have_flags) { DeleteMoby(moby); return; }
        if (g_object_state_flags_d & 0x800) moby_set_state(moby, 2, -1);
        else moby_set_state(moby, 1, -1);
        moby_reset_vars_defaults((char *)moby);
        break;
    case 1:
        if (IsPointInCuboid((char *)(g_hero.motion.pos), *(int *)(vars + 0x120)) && req_push_queue(g_request_l11_queue, 0x6B)) {
            level_apply_index_for_key((int)moby);
            req_launch_queued((BarlowUtilityQueueView *)g_request_l11_queue);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        g_level_state_flags[2] = 1;
        if (g_arena_state[0] == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            VendorRecord *record;
            g_level_state_flags[2] = 0;
            record = (VendorRecord *)((u32)g_arena_camera_table[0] + *(int *)(vars + 0x120) * sizeof(VendorRecord));
            hero_reset_position_and_direction_pal(record->position, record->rotation, 0, 1);
            moby->in_view = 1;
            *(u16 *)((char *)moby + 0x34) &= 0xFFFE;
            if (g_player_bolts < (&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price) moby_set_state(moby, 3, -1);
            else moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if ((&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price < g_player_bolts) {
            moby_set_state(moby, 4, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x130E, (&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key((int)moby);
        }
        break;
    case 4:
        if (g_player_bolts < (&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price) {
            module_call_table_handler(150);
            moby_set_state(moby, 3, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            module_call_table_handler(150);
            text_print_localized_formatted(0x130D, (&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key((int)moby);
            if ((g_pad_held_flags & 0x10) && req_push_queue(g_request_l11_queue, 0x6C)) {
                req_launch_queued((BarlowUtilityQueueView *)g_request_l11_queue);
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 5:
        g_level_state_flags[2] = 1;
        if (g_arena_state[0] == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (!game_is_either_mode_two()) {
            g_level_state_flags[2] = 0;
            moby->in_view = 1;
            moby->flags &= 0xFFFE;
            if ((moby->group) != 0xFF) moby_set_byte_on_group((moby->group), 1);
            if (!g_inventory_have_flags) {
                g_player_bolts = g_player_bolts - (&g_weapon_l11_table[g_item_slot_to_record[ITEM_LEVITATOR]])->price;
                module_call_table_handler(150);
                help_unlock_entry(8);
            }
            record_index = *(int *)(vars + 0x124);
            if (record_index != -1) {
                VendorRecord *record = (VendorRecord *)((u32)g_arena_camera_table[0] + record_index * sizeof(VendorRecord));
                hero_reset_position_and_direction_pal(record->position, record->rotation, 0, 1);
            }
            value_set_entry_by_index_pal(0x1230, -1);
            MemcardSave(0, -1);
            DeleteMoby(moby);
            return;
        }
        break;
    }
    if ((moby->state) != 0) {
        if ((moby->next_seq) == 0 && FastDecTimer(vars + 0x11E)) {
            *(short *)(vars + 0x11E) = FloatToInt(((math_random_float_range(1200.0f, 2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
            if ((moby->next_seq) != 1) anim_start_blended_pal(moby, 1, 0, 8);
        } else if (((moby->anim_flags) & 2) && (moby->next_seq) != 0) {
            anim_start_blended_pal(moby, 0, 0, 8);
        }
    }
    tracking = 0;
    rate = 0.02f;
    blend = 0.3f;
    if ((moby->next_seq) == 0) {
        tracking = 1;
        distance = vec_distance_xy(moby->position, (g_hero.motion.pos));
        if (distance < 8.0f && FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1])) < 1.5707965f) {
            if (FastVecLength((g_hero.motion.displacement)) > 0.01f) *(int *)(vars + 0x114) = 100;
            else fast_dec_word_timer(vars + 0x114);
        } else if (*(int *)(vars + 0x114)) {
            *(int *)(vars + 0x114) = 0;
            qcopy(vars + 0x100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(vars + 0x118)) {
            *(int *)(vars + 0x118) = FloatToInt(((math_random_float_range(180.0f, 300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            yaw_jitter = math_random_float_range(-90.0f, 90.0f);
            heading = FastAddRotations(moby->rot[2], yaw_jitter * 0.017453294f);
            pitch_jitter = math_random_float_range(0, 30.0f);
            vec_build_spherical_offset((float *)(vars + 0x100), 6.0f, heading, pitch_jitter * 0.017453294f);
            FastVecAdd((float *)(vars + 0x100), (float *)(vars + 0x100), (float *)(moby->position));
        }
        if (*(int *)(vars + 0x114)) {
            qcopy(destination, g_hero.motion.body_center);
            rate = 0.04f;
            blend = 0.3f;
        } else qcopy(destination, vars + 0x100);
    }
    if (tracking) {
        qcopy(origin, moby->position);
        origin[2] += 2.0f;
        FastVecSub(difference, destination, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(difference[0], difference[1]), moby->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(difference), difference[2]);
        if (yaw > 1.5707965f) yaw = 1.5707965f;
        else if (yaw < -1.5707965f) yaw = -1.5707965f;
        if (pitch > 0.52359885f) pitch = 0.52359885f;
        else if (pitch < -0.52359885f) pitch = -0.52359885f;
        *(float *)(vars + 0x64) = pitch;
        *(float *)(vars + 0x68) = yaw * 0.6f;
        *(float *)(vars + 0xE8) = yaw * 0.4f;
    }
    if (g_cheats) *(float *)(vars + 0x70) = 2.75f;
    joint_turn_update((char *)moby, vars, (char *)0, rate * 1.44f, blend * 1.44f);
    joint_turn_update((char *)moby, vars + 0x80, (char *)1, rate * 1.44f, blend * 1.44f);
    return;
}
