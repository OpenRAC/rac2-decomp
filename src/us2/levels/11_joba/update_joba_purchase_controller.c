#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/save.h"
#include "globals/arena_camera_entry.h"

#include "pvars/joba_purchase.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"

typedef struct BarlowUtilityQueueView BarlowUtilityQueueView;
extern u8 g_has_levitator, g_cheats;
extern u32 g_object_state_flags_d NOT_SDA;
extern int g_player_bolts MACRO_ADDR;
extern RequestQueue g_request_queue_l11;
extern Cuboid *g_cuboids_l11[] MACRO_ADDR;
extern WeaponRow g_weapon_table_l11[];
extern volatile int g_cinematic_phase_flag_l11[] MACRO_ADDR;
extern int g_current_game_mode_l11[] MACRO_ADDR;
extern void msg_box_show_short_text_id_us2(int, int);

/* Updates the Shady Salesman (moby class 3733): he waits for the hero, offers an item for bolts, takes payment, and turns his head to watch the hero. (USA v2.00) */
void UpdateJobaPurchaseController_us2(Moby *object) {
    float destination[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    JobaPurchaseVars *vars = object->pvars;
    int index, tracking;
    float rate;
    float yaw, pitch, distance, yaw_offset, pitch_offset, heading;
    moby_reset_matching_effects_alt(object);
    switch (object->state) {
    case 0:
        if (g_has_levitator) { DeleteMoby(object); return; }
        if (g_object_state_flags_d & 0x800) moby_set_state(object, 2, -1);
        else moby_set_state(object, 1, -1);
        moby_reset_vars_defaults(object);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) && req_push_queue(&g_request_queue_l11, 0x6B)) {
            level_apply_index_for_key(object);
            req_launch_queued((BarlowUtilityQueueView *)&g_request_queue_l11);
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        g_cinematic_phase_flag_l11[0] = 1;
        if (g_current_game_mode_l11[0] == 2) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            Cuboid *record;
            g_cinematic_phase_flag_l11[0] = 0;
            record = (Cuboid *)((u32)g_cuboids_l11[0] + vars->cuboid_index * sizeof(Cuboid));
            hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
            object->in_view = 1;
            *(u16 *)((u8 *)object + 0x34) &= 0xFFFE;
            if (g_player_bolts < (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price) moby_set_state(object, 3, -1);
            else moby_set_state(object, 4, -1);
        }
        break;
    case 3:
        if ((&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price < g_player_bolts) {
            moby_set_state(object, 4, -1);
        } else if (hero_is_reachable_for_count(object, 10, 2.5f)) {
            hud_show_bolts_for_l00(180);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_FOR_THE_LEVITATOR, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key(object);
        }
        break;
    case 4:
        if (g_player_bolts < (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price) {
            hud_show_bolts_for_l00(180);
            moby_set_state(object, 3, -1);
        } else if (hero_is_reachable_for_count(object, 10, 2.5f)) {
            hud_show_bolts_for_l00(180);
            text_print_localized_formatted(TEXT_BUY_LEVITATOR_FOR_BOLTS, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key(object);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l11, 0x6C)) {
                req_launch_queued((BarlowUtilityQueueView *)&g_request_queue_l11);
                moby_set_state(object, 5, -1);
            }
        }
        break;
    case 5:
        g_cinematic_phase_flag_l11[0] = 1;
        if (g_current_game_mode_l11[0] == 2) {
            object->in_view = 0;
            object->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_cinematic_phase_flag_l11[0] = 0;
            object->in_view = 1;
            object->flags &= ~MOBY_HIDDEN;
            if (object->group != MOBY_NO_GROUP) moby_set_group_command(object->group, 1);
            if (!g_has_levitator) {
                g_player_bolts = g_player_bolts - (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price;
                hud_show_bolts_for_l00(180);
                give_item(ITEM_LEVITATOR);
            }
            index = vars->linked_moby;
            if (index != -1) {
                Cuboid *record = (Cuboid *)((u32)g_cuboids_l11[0] + index * sizeof(Cuboid));
                hero_reset_position_and_direction(record->position, record->rotation, 0, 1);
            }
            msg_box_show_short_text_id_us2(TEXT_YOU_GOT_THE_LEVITATOR, -1);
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
        if (distance < 8.0f && FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - object->position[0], g_hero.motion.body_center[1] - object->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer_114 = 120;
            else fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt(math_random_float_range(180.0f, 300.0f));
            yaw_offset = math_random_float_range(-90.0f, 90.0f);
            heading = FastAddRotations(object->rot[2], yaw_offset * DEG(1));
            pitch_offset = math_random_float_range(0, 30.0f);
            vec_build_spherical_offset(vars->look_target, 6.0f, heading, pitch_offset * DEG(1));
            FastVecAdd(vars->look_target, vars->look_target, object->position);
        }
        if (vars->timer_114) {
            qcopy(destination, g_hero.motion.body_center);
            rate = 0.04f;
        } else qcopy(destination, vars->look_target);
    }
    if (tracking) {
        qcopy(origin, object->position);
        origin[2] += 2.0f;
        FastVecSub(difference, destination, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(difference[0], difference[1]), object->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(difference), difference[2]);
        if (yaw > DEG(90)) yaw = DEG(90);
        else if (yaw < -DEG(90)) yaw = -DEG(90);
        if (pitch > DEG(30)) pitch = DEG(30);
        else if (pitch < -DEG(30)) pitch = -DEG(30);
        vars->head_turn.goal[1] = pitch;
        vars->head_turn.goal[2] = yaw * 0.6f;
        vars->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats) vars->head_turn.scale = 2.75f;
    for (index = 0; index < 2; index++)
        joint_turn_update(object, (u8 *)vars + index * 0x80, index, rate, 0.3f);
    return;
}
