#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "globals/scene_playback_state.h"
#include "globals/request_queue.h"
#include "globals/player_stats.h"
#include "units.h"
#include "enums/level.h"
#include "enums/cheat.h"
#include "pvars/hit_effect.h"
#include "pvars/item_trader_npc.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/save.h"
#include "globals/tabora_scene.h"
#include "globals/lock_on_targets.h"

extern void *SpawnDirectedEffectObject(void *, void *, void *, int);

/* family c459a266b43242d6 - 352 bytes, 2 placements
   levels/19_grelbin @0x00412F70, levels/8_tabora @0x0041E630

   Fills five output floats from two pinned tables and a resident flag word,
   then clamps the three still free outputs to [-1, 1]. */

/* 128-bit copies reach lq/sq only through TImode. */

/* A resident word: the same address and the same value in every program.  It is
   read as a symbol here (the `sda` declaration leaves the one- or two-instruction
   choice to the assembler) and as a literal in count_crystals_or_moonstones, whose two
   conditional loads the literal address form is what reproduces. */
extern s32 g_current_map_index __attribute__((sda));

/* shared callee, named by its catalogue row (08:003289D0, 19:00319288) */

extern LockOnTargets g_lock_on_targets[] __attribute__((sda));

/* One entity of the group: the kind word is at 0xAA. */
typedef struct UpdateNearestTargetThing {
    u8 pad[0xAA];
    s16 kind;
} UpdateNearestTargetThing;

extern ScenePlaybackState g_scene_playback_state_l08;
extern s32 g_current_game_mode_l08[] __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));
extern u8 g_cutscene_scratch_d_l08[] __attribute__((sda));
extern f32 g_effect_match_values_l08[] __attribute__((sda));

/* For UpdateItemTraderNpc. */
extern void text_print_localized_formatted(int, ...);
extern void STUB_printf(const char *, ...);

/* One 0x100-byte entity of the table at g_moby_pool_start_l08. */
extern Moby *g_moby_pool_start_l08 MACRO_ADDR;

/* Words retail never moves into a delay slot are fields read at an offset from
   an earlier symbol; bare names are loaded by $gp in a slot (docs/build/compiler-notes.md). */
extern PlayerStats g_player_stats __attribute__((sda));
extern u8 g_mystic_state[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l08[] __attribute__((sda));
extern int g_level_frame_count_l08 MACRO_ADDR;
extern int g_saved_entity_count MACRO_ADDR;
extern int g_player_bolts MACRO_ADDR;
extern u8 g_game_flag_table[];
extern int g_mystic_prices[];
extern RequestQueue g_request_queue_l08;
extern char g_str_mystic_debug[];

/* Measures the resident actor position against POS: a nearer POS replaces record [1]
   (owner, distance, position), and record [0] is refreshed when OWNER is its owner.
   The records are reached as `sda` offsets, so every access is one assembler macro. */
/* Offers a candidate lock-on target: keeps it if it is the closest one seen so far this frame. */
void UpdateNearestTarget(void *owner, void *pos)
{
    float distance = vec_distance_xy(g_hero.motion.pos, pos);

    if (distance < g_lock_on_targets[1].dist) {
        g_lock_on_targets[1].unk1_C = 0;
        g_lock_on_targets[1].owner = owner;
        g_lock_on_targets[1].unk_018 = 0;
        g_lock_on_targets[1].dist = distance;
        qcopy(&g_lock_on_targets[1].pos, pos);
        g_lock_on_targets[1].valid = 1;
    }
    if (g_lock_on_targets[0].owner == owner) {
        g_lock_on_targets[0].dist = distance;
        qcopy(&g_lock_on_targets[0].pos, pos);
        g_lock_on_targets[0].valid = 1;
    }
}

/* One resident word, two states, and a 16-byte table entry: hands the entry to
   moby_pulse_glow with an alpha of 0x3D7A35E0. */
/* Updates a Glider Pad (moby class 2440): draws its glow effect once it has its data. */
void glider_pad_update(Moby *moby)
{
    s32 effect_data = (s32)moby->pvars;

    if (effect_data == 0)
        return;
    moby_pulse_glow(moby, effect_data, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
}

/* Updates an effect object (moby class 2465): when its target is hit it plays an animation and
   throws a burst of sparks, and it removes itself when the target is gone. */
void hit_effect_update(Moby *moby)
{
    float direction[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float random_dir[4] __attribute__((aligned(16)));
    Moby *target = (u8 *)((HitEffectVars *)moby->pvars)->target;
    int sparks_left;
    if (!target || target->state == MOBY_FREE || target->state == MOBY_DELETED) {
        DeleteMoby(moby);
        return;
    }
    if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq)
        anim_start_blended(moby, 0, 0, 0);
    if (moby->command) {
        moby->command = 0;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 0);
        vec_build_spherical_offset(direction, 1.0f, moby->rot[2], -moby->rot[1]);
        moby_transform_joint_to_world(moby, 0, position);
        SpawnDirectedEffectObject(moby, position, direction, 0x5A);
        sparks_left = 4;
        do {
            *(VecQuad *)random_dir = 0;
            random_dir[0] = math_random_float_range(-1.0f, 1.0f);
            random_dir[1] = math_random_float_range(-1.0f, 1.0f);
            random_dir[2] = math_random_float_range(-1.0f, 1.0f);
            vec_copy(velocity, random_dir);
            vec_scale_to_length(velocity, velocity, FastVecLength(direction)*0.65f);
            FastVecAdd(velocity, direction, velocity);
            vec_scale_to_length(velocity, velocity, math_random_float_range(PER_SEC(3), PER_SEC(6)));
            part_spawn_velocity_particle(position, velocity, 0x5F2F4F6F, math_random_int_range(5,10), 50000.0f);
        } while (--sparks_left >= 0);
        vec_scale_to_length(direction, direction, PER_SEC_SQ(30));
        part_spawn_velocity_particle(position, direction, 0x2F4F7F7F, math_random_int_range(4,7), 500000.0f);
    }
}

/* Returns 2 in one special mode and 1 otherwise. */
/* The same resident word, but the 8 case falls through to a 1/2 selector. */
s32 mode_get_selector(void)
{
    s32 mode = g_current_map_index;
    s32 result = 1;

    if (mode == LEVEL_TABORA)
        return 1;
    if (mode == LEVEL_GRELBIN)
        result = 2;
    return result;
}

/* Reads the controller and gives back five movement values, each limited to the range -1 to 1. */
/* shared native body of family c459a266b43242d6 */
void vehicle_read_controls(float *stick_x, float *lift_axis, float *stick_y, float *throttle, float *turn_axis)
{
    float axis;
    float up_down;
    int buttons;

    *stick_x = -g_hero.stick_x;
    *stick_y = -g_hero.stick_y;
    buttons = g_pad_state.held;
    up_down = 0.0f;
    if (buttons & 0x40)
        up_down = 1.0f;
    axis = (buttons & 0x20) ? (up_down - 1.0f) : up_down;
    *lift_axis = axis;
    *throttle = g_pad_state.analog[11];
    buttons = g_pad_state.held;
    axis = 0.0f;
    if (buttons & 0x1)
        axis = 1.0f;
    if (buttons & 0x2)
        axis = axis - 1.0f;
    *turn_axis = axis;
    if (*stick_x > 1.0f)
        *stick_x = 1.0f;
    else if (*stick_x < -1.0f)
        *stick_x = -1.0f;
    if (*lift_axis > 1.0f)
        *lift_axis = 1.0f;
    else if (*lift_axis < -1.0f)
        *lift_axis = -1.0f;
    if (*turn_axis > 1.0f)
        *turn_axis = 1.0f;
    else if (*turn_axis < -1.0f)
        *turn_axis = -1.0f;
}

/* Copies a position value into the object's private data. */
/* Stores one 16-byte block through the pointer at 0x68 of the argument. */
void moby_store_position_in_pvars(Moby *moby, void *source)
{
    *(volatile VecQuad *)moby->pvars = *(VecQuad *)source;
}

/* Makes every other object of the same kind glow bright when the shop screen is open. */
/* For every listed entity of A0's kind, while the mode word is 2 and the resident
   flag is set, hands it to AttachManipulator with the level block at 0x001B22E0 unless its
   byte 1 is set, and sets the vector at 0x001B2300 to 2.3. */
void mystic_handle_entity_list(UpdateNearestTargetThing *sample)
{
    UpdateNearestTargetThing *other;
    s32 i;

    if (g_current_game_mode_l08[0] != 2)
        return;
    if (g_cheats[CHEAT_BIG_HEAD_NPCS] == 0)
        return;
    for (i = 0; i < g_scene_playback_state_l08.count; i++) {
        other = (s32)g_scene_playback_state_l08.objects[i];
        if (other->kind != sample->kind)
            continue;
        if (g_cutscene_scratch_d_l08[1] != 0)
            continue;
        AttachManipulator(other, 0, g_cutscene_scratch_d_l08);
        g_effect_match_values_l08[0] = 2.3f;
        g_effect_match_values_l08[1] = 2.3f;
        g_effect_match_values_l08[2] = 2.3f;
    }
}

#define PRICE (g_mystic_state[0xF] ? g_mystic_prices[3] : g_mystic_prices[2])

/* Updates The Mystic (moby class 3646), a shopkeeper that sells an item and buys back the
   player's collected bolts or Raritanium, and turns its head to watch the hero. */
/* An interaction state machine at byte 0x20: offers an item for its price while
   the quantity at g_player_stats+0x1A covers it, then buys the remaining quantity back
   at 1000 (10000 with the flag at g_player_stats+0xA) each; afterwards aims the head at the hero. */
void UpdateItemTraderNpc(Moby *mystic)
{
    float look_target[4] __attribute__((aligned(16)));
    float head_pos[4] __attribute__((aligned(16)));
    float to_target[4] __attribute__((aligned(16)));
    ItemTraderNpcVars *vars = mystic->pvars;
    int pay_multiplier, watching_hero;
    float blend_speed, yaw, pitch, angle;
    float blend_weight = 0.3f;

    mystic_handle_entity_list((UpdateNearestTargetThing *)mystic);
    if (g_current_game_mode_l08[0] == 6) {
        mystic->in_view = 0;
        mystic->flags |= MOBY_HIDDEN;
        mystic->rot[1] = -PI;
    } else {
        mystic->in_view = 1;
        mystic->rot[1] = 0;
        mystic->flags &= ~MOBY_HIDDEN;
    }
    if (g_level_frame_count_l08 == 5)
        level_get_saved_count();
    switch (mystic->state) {
    case 0:
        if (!g_game_flag_table[PROGRESS_CRYSTALS_RETURNED])
            moby_disable_object_list_flags();
        else if (vars->moby_to_delete != -1) {
            DeleteMoby(&g_moby_pool_start_l08[vars->moby_to_delete]);
            vars->moby_to_delete = -1;
        }
        level_get_saved_count();
        moby_reset_vars_defaults(mystic);
        if (g_game_flag_table[PROGRESS_CRYSTALS_RETURNED]) {
            if (g_player_stats.crystals <= 0)
                moby_set_state(mystic, MYSTIC_WANTS_CRYSTALS, -1);
            else
                moby_set_state(mystic, MYSTIC_BUYS_CRYSTALS, -1);
        } else if (g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND]) {
            if (g_player_stats.crystals < PRICE)
                moby_set_state(mystic, MYSTIC_WANTS_MORE_CRYSTALS, -1);
            else
                moby_set_state(mystic, MYSTIC_OFFERS_TRADE, -1);
        } else
            moby_set_state(mystic, MYSTIC_WAITS_TO_MEET, -1);
        break;
    case MYSTIC_WAITS_TO_MEET:
        if (hero_is_reachable_for_count(mystic, 10, 2.5f)) {
            level_apply_index_for_key(mystic);
            if (req_push_queue(&g_request_queue_l08, 0x59)) {
                g_game_flag_table[PROGRESS_TABORA_SHIP_FOUND] = 1;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(mystic, MYSTIC_FIRST_SCENE, -1);
            }
        }
        break;
    case MYSTIC_FIRST_SCENE:
        if (g_current_game_mode_l08[0] == 2) {
            mystic->in_view = 0;
            mystic->flags |= MOBY_HIDDEN;
        }
        if (vars->moby_to_delete != -1 && g_current_game_mode_l08[0] == 2) {
            g_moby_pool_start_l08[vars->moby_to_delete].flags |= 1;
            g_moby_pool_start_l08[vars->moby_to_delete].in_view = 0;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            mystic->in_view = 1;
            mystic->flags &= ~MOBY_HIDDEN;
            if (vars->moby_to_delete != -1) {
                g_moby_pool_start_l08[vars->moby_to_delete].flags &= 0xFFFE;
                g_moby_pool_start_l08[vars->moby_to_delete].in_view = 1;
            }
            if (g_player_stats.crystals < PRICE)
                moby_set_state(mystic, MYSTIC_WANTS_MORE_CRYSTALS, -1);
            else
                moby_set_state(mystic, MYSTIC_OFFERS_TRADE, -1);
        }
        break;
    case MYSTIC_WANTS_MORE_CRYSTALS:
        if (g_player_stats.crystals >= PRICE)
            moby_set_state(mystic, MYSTIC_OFFERS_TRADE, -1);
        else if (hero_is_reachable_for_count(mystic, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_10_CRYSTALS_TO_REPAIR_THE_SHIP, PRICE, -1);
            level_apply_index_for_key(mystic);
        }
        break;
    case MYSTIC_OFFERS_TRADE:
        if (g_player_stats.crystals < PRICE)
            moby_set_state(mystic, MYSTIC_WANTS_MORE_CRYSTALS, -1);
        else if (hero_is_reachable_for_count(mystic, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_10_CRYSTALS_TO_REPAIR_SHIP, PRICE, -1);
            level_apply_index_for_key(mystic);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                req_push_queue(&g_request_queue_l08, 0x5A);
                g_player_stats.crystals -= PRICE;
                req_launch_queued(&g_request_queue_l08);
                moby_set_state(mystic, MYSTIC_TRADE_SCENE, -1);
            }
        }
        break;
    case MYSTIC_TRADE_SCENE:
        if (g_current_game_mode_l08[0] == 2) {
            mystic->in_view = 0;
            mystic->flags |= MOBY_HIDDEN;
        }
        if (vars->moby_to_delete != -1 && g_current_game_mode_l08[0] == 2) {
            DeleteMoby(&g_moby_pool_start_l08[vars->moby_to_delete]);
            vars->moby_to_delete = -1;
        }
        g_weapon_wheel_slot_seven_l08[1] = 1;
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l08[1] = 0;
            mystic->in_view = 1;
            mystic->flags &= ~MOBY_HIDDEN;
            if (mystic->group != MOBY_NO_GROUP)
                moby_set_group_command(mystic->group, 1);
            g_game_flag_table[PROGRESS_CRYSTALS_RETURNED] = 1;
            moby_restore_object_list_flags();
            STUB_printf(g_str_mystic_debug);
            if (vars->moby_to_delete != -1) {
                DeleteMoby(&g_moby_pool_start_l08[vars->moby_to_delete]);
                vars->moby_to_delete = -1;
            }
            if (vars->moby_to_switch_on != -1)
                g_moby_pool_start_l08[vars->moby_to_switch_on].command = 1;
            MemcardSave(0, -1);
            if (g_player_stats.crystals <= 0)
                moby_set_state(mystic, MYSTIC_WANTS_CRYSTALS, -1);
            else
                moby_set_state(mystic, MYSTIC_BUYS_CRYSTALS, -1);
        }
        break;
    case MYSTIC_WANTS_CRYSTALS:
        if (g_player_stats.crystals > 0)
            moby_set_state(mystic, MYSTIC_BUYS_CRYSTALS, -1);
        else if (hero_is_reachable_for_count(mystic, 10, 2.5f)) {
            if (!g_saved_entity_count)
                text_print_localized_formatted(TEXT_THERE_ARE_CRYSTALS_REMAINING_IN_THE_DESERT, 0, -1);
            else
                text_print_localized_formatted(TEXT_YOU_NEED_CRYSTALS_TO_TRADE_FOR_BOLTS, -1);
            level_apply_index_for_key(mystic);
        }
        break;
    case MYSTIC_BUYS_CRYSTALS:
        if (g_player_stats.crystals <= 0)
            moby_set_state(mystic, MYSTIC_WANTS_CRYSTALS, -1);
        else {
            pay_multiplier = g_player_stats.challenge_mode_count ? 10 : 1;
            if (hero_is_reachable_for_count(mystic, 10, 2.5f)) {
                pay_multiplier *= 1000;
                text_print_localized_formatted(TEXT_TRADE_CRYSTALS_FOR_BOLTS, g_player_stats.crystals, g_player_stats.crystals * pay_multiplier, -1);
                level_apply_index_for_key(mystic);
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    level_get_saved_count();
                    g_player_bolts += g_player_stats.crystals * pay_multiplier;
                    snd_play_from_class_bank(0, 0, mystic, math_random_int_range(13, 17));
                    g_player_stats.crystals = 0;
                    hud_show_bolts_for_l00(180);
                    moby_set_state(mystic, MYSTIC_HAS_PAID, -1);
                }
            }
        }
        break;
    case MYSTIC_HAS_PAID:
        mystic->state_time++;
        if (mystic->state_time > 0x7FF8)
            mystic->state_time = 0x7FF8;
        if (mystic->state_time > 40 && mystic->state_time < 90 && mystic->state_time % 4 == 0)
            snd_play_from_class_bank(0, 0, mystic, math_random_int_range(13, 17));
        if (hero_is_reachable_for_count(mystic, 10, 2.5f))
            text_print_localized_formatted(TEXT_THERE_ARE_CRYSTALS_REMAINING_IN_THE_DESERT, g_saved_entity_count, -1);
        else
            moby_set_state(mystic, MYSTIC_WANTS_CRYSTALS, -1);
        break;
    }
    if (mystic->state) {
        if (mystic->next_seq == 1 && FastDecTimer(&vars->timer_11E)) {
            vars->timer_11E = FloatToInt(math_random_float_range(1200, 2400));
            if (mystic->next_seq != 2)
                anim_start_blended(mystic, 2, 0, 10);
        } else if ((mystic->anim_flags & MOBY_ANIM_ENDED) && mystic->next_seq != 1)
            anim_start_blended(mystic, 1, 0, 10);
    }
    blend_speed = 0.02f;
    watching_hero = 0;
    if (mystic->next_seq == 1) {
        watching_hero = 1;
        if (vec_distance_xy(mystic->position, g_hero.motion.pos) < 8 &&
            FastDiffRots(mystic->rot[2], fast_arc_tan(g_hero.motion.body_center[0] - mystic->position[0],
                                                       g_hero.motion.body_center[1] - mystic->position[1])) < DEG(90)) {
            if (FastVecLength(g_hero.motion.displacement) > 0.01f)
                vars->timer_114 = 120;
            else
                fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114 = 0;
            qcopy(vars->look_target, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            vars->timer_118 = FloatToInt(math_random_float_range(180, 300));
            angle = FastAddRotations(mystic->rot[2], math_random_float_range(-90, 90) * DEG(1));
            pitch = math_random_float_range(0, 30) * DEG(1);
            vec_build_spherical_offset(vars->look_target, 6, angle, pitch);
            FastVecAdd(vars->look_target, vars->look_target, mystic->position);
        }
        if (vars->timer_114) {
            qcopy(look_target, g_hero.motion.body_center);
            blend_speed = 0.04f;
        } else
            qcopy(look_target, vars->look_target);
    }
    if (watching_hero) {
        qcopy(head_pos, mystic->position);
        head_pos[2] += 2;
        FastVecSub(to_target, look_target, head_pos);
        yaw = fast_subtract_rotations(fast_arc_tan(to_target[0], to_target[1]), mystic->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(to_target), to_target[2]);
        if (yaw > DEG(90))
            yaw = DEG(90);
        else if (yaw < -DEG(90))
            yaw = -DEG(90);
        if (pitch > DEG(30))
            pitch = DEG(30);
        else if (pitch < -DEG(30))
            pitch = -DEG(30);
        vars->head_turn.goal[1] = pitch;
        vars->head_turn.goal[2] = yaw * 0.6f;
        vars->neck_turn.goal[2] = yaw * 0.4f;
    }
    if (g_cheats[CHEAT_BIG_HEAD_NPCS])
        vars->head_turn.scale = 2.75f;
    joint_turn_update(mystic, &vars->head_turn, 0, blend_speed, blend_weight);
    joint_turn_update(mystic, &vars->neck_turn, 1, blend_speed, blend_weight);
}

#undef PRICE
