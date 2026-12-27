#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/pad.h"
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
#include "globals/arena_camera_entry.h"
/* UpdateJobaPurchaseController_pal, the PAL copy of UpdateJobaPurchaseController: the same C with 50 Hz timers, sound ids and
   both look rates scaled by 1.44 (1.2 squared), which the two calls at the end share. */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "pvars/joba_purchase.h"
#include "pal_units.h"
#include "pal_frames.h"

typedef struct BarlowUtilityQueueView BarlowUtilityQueueView;
extern u8 g_has_levitator, g_cheats;
extern u32 g_object_state_flags_d NOT_SDA;
extern int g_player_bolts MACRO_ADDR;
extern RequestQueue g_request_queue_l11;
extern Cuboid *g_cuboids_l11[] MACRO_ADDR;
extern WeaponRow g_weapon_table_l11[];
extern int g_level_state_flags[] __attribute__((sda));
extern int g_current_game_mode_l11[] MACRO_ADDR;
extern void hero_reset_position_and_direction_pal(float *, float *, int, int);
extern void msg_box_show_short_text_id_pal(int, int);
extern void anim_start_blended_pal(u8 *, int, int, int);

/* Per-frame update of the Joba vendor: it waits for the player, runs the purchase flow (price check, prompts, bolts and unlock) and keeps its head turned toward the player (PAL: 50 Hz timings). */
void UpdateJobaPurchaseController_pal(Moby *moby) {
    float destination[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    JobaPurchaseVars *vars = moby->pvars;
    int record_index, tracking;
    float rate, blend;
    float yaw, pitch, distance, yaw_jitter, pitch_jitter, heading;
    moby_reset_matching_effects_alt(moby);
    switch (moby->state) {
    case 0:
        if (g_has_levitator) { DeleteMoby(moby); return; }
        if (g_object_state_flags_d & 0x800) moby_set_state(moby, 2, -1);
        else moby_set_state(moby, 1, -1);
        moby_reset_vars_defaults(moby);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) && req_push_queue(&g_request_queue_l11, 0x6B)) {
            level_apply_index_for_key(moby);
            req_launch_queued((BarlowUtilityQueueView *)&g_request_queue_l11);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        g_level_state_flags[2] = 1;
        if (g_current_game_mode_l11[0] == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            Cuboid *record;
            g_level_state_flags[2] = 0;
            record = (Cuboid *)((u32)g_cuboids_l11[0] + vars->cuboid_index * sizeof(Cuboid));
            hero_reset_position_and_direction_pal(record->position, record->rotation, 0, 1);
            moby->in_view = 1;
            *(u16 *)((char *)moby + 0x34) &= 0xFFFE;
            if (g_player_bolts < (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price) moby_set_state(moby, 3, -1);
            else moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if ((&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price < g_player_bolts) {
            moby_set_state(moby, 4, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            hud_show_bolts_for_l00(150);
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_FOR_THE_LEVITATOR, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key(moby);
        }
        break;
    case 4:
        if (g_player_bolts < (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price) {
            hud_show_bolts_for_l00(150);
            moby_set_state(moby, 3, -1);
        } else if (hero_is_reachable_for_count(moby, 10, 2.5f)) {
            hud_show_bolts_for_l00(150);
            text_print_localized_formatted(TEXT_BUY_LEVITATOR_FOR_BOLTS, (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price, -1);
            level_apply_index_for_key(moby);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l11, 0x6C)) {
                req_launch_queued((BarlowUtilityQueueView *)&g_request_queue_l11);
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 5:
        g_level_state_flags[2] = 1;
        if (g_current_game_mode_l11[0] == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_level_state_flags[2] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            if (moby->group != 0xFF) moby_set_group_command(moby->group, 1);
            if (!g_has_levitator) {
                g_player_bolts = g_player_bolts - (&g_weapon_table_l11[g_item_slot_to_record[ITEM_LEVITATOR]])->price;
                hud_show_bolts_for_l00(PAL_FRAMES(180));
                give_item(ITEM_LEVITATOR);
            }
            record_index = vars->linked_moby;
            if (record_index != -1) {
                Cuboid *record = (Cuboid *)((u32)g_cuboids_l11[0] + record_index * sizeof(Cuboid));
                hero_reset_position_and_direction_pal(record->position, record->rotation, 0, 1);
            }
            msg_box_show_short_text_id_pal(TEXT_YOU_GOT_THE_LEVITATOR, -1);
            MemcardSave(0, -1);
            DeleteMoby(moby);
            return;
        }
        break;
    }
    if (moby->state != 0) {
        if (moby->next_seq == 0 && FastDecTimer((u8 *)vars + 0x11E)) {
            vars->timer_11E = FloatToInt(((math_random_float_range(1200.0f, 2400.0f)) * 5.0f + 2.0f) * 0.16666667f);
            if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 0) {
            anim_start_blended_pal(moby, 0, 0, 8);
        }
    }
    tracking = 0;
    rate = 0.02f;
    blend = 0.3f;
    if (moby->next_seq == 0) {
        tracking = 1;
        distance = vec_distance_xy(moby->position, g_hero.motion.pos);
        if (distance < 8.0f && FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - moby->position[0], g_hero.motion.body_center[1] - moby->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer_114 = 100;
            else fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt(((math_random_float_range(180.0f, 300.0f)) * 5.0f + 2.0f) * 0.16666667f);
            yaw_jitter = math_random_float_range(-90.0f, 90.0f);
            heading = FastAddRotations(moby->rot[2], yaw_jitter * 0.017453294f);
            pitch_jitter = math_random_float_range(0, 30.0f);
            vec_build_spherical_offset((float *)(vars->look_target), 6.0f, heading, pitch_jitter * 0.017453294f);
            FastVecAdd((float *)(vars->look_target), (float *)(vars->look_target), (float *)moby->position);
        }
        if (vars->timer_114) {
            qcopy(destination, g_hero.motion.body_center);
            rate = 0.04f;
            blend = 0.3f;
        } else qcopy(destination, vars->look_target);
    }
    if (tracking) {
        qcopy(origin, moby->position);
        origin[2] += 2.0f;
        FastVecSub(difference, destination, origin);
        yaw = fast_subtract_rotations(fast_arc_tan(difference[0], difference[1]), moby->rot[2]);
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
    joint_turn_update(moby, vars, 0, rate * 1.44f, blend * 1.44f);
    joint_turn_update(moby, &vars->neck_turn.manip, 1, rate * 1.44f, blend * 1.44f);
    return;
}
