#include "names.h"
/* Snivelak boss update, alone in its unit for -g (statement-boundary nops) and its -G8 $gp reads.
 * The switch needs `case 1: break;` (retail's table starts at 1). math_approach_target_with_direction_mode returns the new
 * heading in $f0: as a call_value, each turn call's f0 set ends the earlier f0 reads, which is
 * what orders retail's a0 move before mov.s $f12 at the turn calls in cases 4 and 13. One local
 * per heading, slot and sound handle; g_snivelak_boss_state is g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN]; plain externs for the
 * level scalars the assembler reaches through $gp only in delay slots.
 */
#include "common.h"
#include "pvars/snivelak.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/hero.h"
#include "globals/request_queue_data.h"
#include "globals/camera_position_data.h"

/* Measured partial view of the boss's private record, through offset 0x36f. */

/* The same work area holds a bone matrix or two temporary vectors in disjoint states. */
typedef union {
    float bone[16];
    struct { float position[4], offset[4]; } vectors;
} BossWork;

/* These resident scalars/pointer are outside the GP-relative range. */
extern u8 g_game_flag_table[];
extern RequestQueue g_request_queue_l16;
extern int g_current_game_mode_l16;
extern Moby *g_snivelak_target __attribute__((sda));
extern float g_snivelak_path_speed_a __attribute__((sda));
extern float g_snivelak_path_speed_b __attribute__((sda));
extern float g_snivelak_path_slot_arg_a __attribute__((sda));
extern float g_snivelak_path_slot_arg_b __attribute__((sda));
extern float g_snivelak_aim_time __attribute__((sda));
extern float g_snivelak_aim_decay_rate __attribute__((sda));
extern unsigned int g_level_frame_count_l16;
extern float g_white_fade_l16;
extern CameraSystem g_camera_l16;

/* Current C interfaces and retail-observed register banks for assembly callees. */
extern void UpdateSnivelakBossDamage(Moby *);
extern void snivelak_finish_boss_intro_state(Moby *);
extern void snivelak_clean_up_boss_and_free(Moby *);
extern void anim_play_on_self_or_child(Moby *, int, int, float);
extern void snivelak_find_closest_path_point(Moby *, void *);
extern void snivelak_move_along_path(Moby *, float);
extern void RequestVoiceLine(Moby *, int);
extern void snivelak_fire_body_shots(Moby *);
extern float math_approach_target_with_direction_mode(float *, float, float *, float, float, float, int);
extern void snivelak_drop_falling_shot(Moby *);
extern void snivelak_fire_arm_shot(Moby *);
extern void path_pick_new_slot(Moby *, float, float);
extern void snivelak_switch_fly_hover_state(Moby *);
extern void snivelak_draw_laser_beam(void *);
extern int coll_sweep_from_object(Moby *, void *, float, int, float, float, int, int, int);
extern Moby *snivelak_spawn_rock_projectile(Moby *, int);
extern void snivelak_fire_lobbed_shot(Moby *);
extern int coll_is_behind_surface(Moby *);
extern void snivelak_attach_child_to_parent_pose(Moby *, Moby *);
extern void snivelak_launch_projectile(Moby *, void *, float);
extern void start_white_fade_l16(int, float, float);
extern void SetMobyAndGroupsEnabled(Moby *, int);
extern void snivelak_part_update(Moby *);
extern void snivelak_copy_bones_to_children(Moby *);

/* Advances the boss's arena, animation, aiming and projectile phases. */
/* This is the per-frame update of the Snivelak boss (moby class 3961). */
void snivelak_update(Moby *moby)
{
    VoicePoolRow *slot1;
    VoicePoolRow *slot2;
    VoicePoolRow *slot3;
    VoicePoolRow *slot4;
    VoicePoolRow *slot5;
    VoicePoolRow *slot6;
    SnivelakVars *state = moby->pvars;
    BossWork work;
    float velocity[4] __attribute__((aligned(16)));
    float angle, distance, frame, frame2, gravity;
    u8 *flags;
    float *heading0, *heading1, *heading2, *heading3, *heading6, *heading7, *heading8;
    int next, sound1, sound2, sound3, sound4;
    UpdateSnivelakBossDamage(moby);
    if (!moby || moby->state == MOBY_FREE || moby->state == MOBY_DELETED) return;

    switch (moby->behavior) {
    case SNIVELAK_IS_NOT_STARTED:
        if (IsPointInCuboid(g_hero.motion.pos, state->entry_area) ||
            (IsPointInCuboid(g_hero.motion.pos, state->exit_area) && g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] == 1)) {
            flags = g_game_flag_table;
            if (!flags[0x83]) {
                if (req_push_queue(&g_request_queue_l16, 132)) {
                    req_launch_queued((RequestQueueData *)&g_request_queue_l16);
                    cutscene_set_end_callback((int)snivelak_finish_boss_intro_state, moby);
                    flags[0x83] = 1;
                    state->was_hit = 1;
                }
            } else if (!game_is_either_mode_two()) {
                snivelak_finish_boss_intro_state(moby);
            }
        } else if ((moby->flags & MOBY_HIDDEN) && g_hero.motion.pos[0] >= 610.0f) {
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
            if (state->body) {
                state->body->flags &= 0xffbe;
                state->body->flags |= 0x1000;
                state->body->collision = state->body->pclass->collision;
            }
            if (state->first_light) {
                state->first_light->flags &= 0xffbe;
                state->first_light->flags |= 0x1000;
                state->first_light->collision = state->first_light->pclass->collision;
            }
            if (state->second_light) {
                state->second_light->flags &= 0xffbe;
                state->second_light->flags |= 0x1000;
                state->second_light->collision = state->second_light->pclass->collision;
            }
        }
        break;
    case SNIVELAK_FIGHTS:
        if (g_snivelak_target) {
            state->target = g_snivelak_target;
            moby_set_state(moby, SNIVELAK_CHANGES_PLACE, SNIVELAK_HAS_TARGET);
        }
        break;
    case SNIVELAK_HAS_TARGET:
        if (!g_snivelak_target) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
        break;
    }
    if (g_current_game_mode_l16 == 2) return;

    switch (moby->state) {
    case SNIVELAK_WAITS:
        break;
    case SNIVELAK_WALKS:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 10, 15, 3.0f);
            if (!math_random_int_below(1)) {
                if (vec_distance_squared_xy(moby->position, g_hero.motion.pos) > 1600.0f)
                    snd_play_unplayed_voice_line(moby, 3, 6);
                else snd_play_unplayed_voice_line(moby, 7, 11);
            }
        }
        snivelak_find_closest_path_point(moby, g_hero.motion.pos);
        snivelak_move_along_path(moby, g_snivelak_path_speed_a * PER_SEC(1));
        if (vec_distance_xy(moby->position, state->point) < 32.0f) {
            frame = moby_get_anim_value(moby);
            if (math_fabs(frame - 5.0f) < 1.0f || math_fabs(frame - 21.0f) < 1.0f) {
                PlayMobySound(8, 0, moby);
                moby_set_state(moby, SNIVELAK_SHOOTS, -1);
            }
        }
        snivelak_switch_fly_hover_state(moby);
        break;
    case SNIVELAK_DROPS:
        if (moby_enters_state(moby)) state->rise_speed = 0.0f;
        state->rise_speed -= PER_SEC_SQ(30);
        moby->position[2] += state->rise_speed;
        if (moby->position[2] <= state->initial_height) {
            moby->position[2] = state->initial_height;
            PlayMobySound(9, 0, moby);
            moby_set_state(moby, state->last_state, state->last_behavior);
        }
        break;
    case SNIVELAK_SHOOTS:
        if (moby_enters_state(moby)) {
            PlayMobySound(9, 0, moby);
            anim_play_on_self_or_child(moby, 3, 15, 6.0f);
            if (!math_random_int_below(1)) snd_play_unplayed_voice_line(moby, 12, 15);
        }
        if (!state->taunted && !state->voice_delay && !math_random_int_below(2) &&
            g_hero.state.current == HERO_STATE_HURT && g_hero.state_timer == 1 && (g_hero.damage_source_moby) &&
            g_hero.damage_source_moby->oclass == MOBY_CLASS_FLYING_PROJECTILE) {
            state->taunted = 1;
            RequestVoiceLine(moby, 16);
        }
        if ((g_level_frame_count_l16 & 15) == (((int)moby >> 8) & 15)) snivelak_fire_body_shots(moby);
        snivelak_find_closest_path_point(moby, g_hero.motion.pos);
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) moby_set_state(moby, SNIVELAK_LOOKS_UP, -1);
        else if (vec_distance_xy(moby->position, state->point) > 48.0f) moby_set_state(moby, SNIVELAK_WALKS, -1);
        else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 12.0f &&
                 math_fabs(g_hero.motion.pos[2] - state->initial_height) < 10.0f) moby_set_state(moby, SNIVELAK_HOVERS, -1);
        else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) > DEG_PER_SEC(900)) moby_set_state(moby, SNIVELAK_TURNS, -1);
            else if (moby->state_time > 900) {
                moby_set_state(moby, SNIVELAK_AIMS_LASER, -1);
                state->target = 0;
                qcopy(state->last_player, g_hero.motion.near_ground_point);
            }
        }
        snivelak_switch_fly_hover_state(moby);
        break;
    case SNIVELAK_TURNS:
        if (moby_enters_state(moby)) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (fast_subtract_rotations(moby->rot[2], angle) > 0.0f)
                anim_play_on_self_or_child(moby, 10, 30, 1.0f);
            else
                anim_play_on_self_or_child(moby, 10, 30, 10.0f);
        }
        heading0 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading0, angle, &state->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(360)), 0);
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG(5) && moby->seq == moby->next_seq) moby_set_state(moby, SNIVELAK_SHOOTS, -1);
        break;
    case SNIVELAK_HOVERS:
        if (moby_enters_state(moby)) {
            state->rise_speed = 0.0f;
            state->has_started = 1;
            state->fire_timer = 30;
            anim_play_on_self_or_child(moby, 0, 30, state->rise_speed);
        }
        heading1 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading1, angle, &state->turn_velocity, DEG_PER_SEC(3), DEG_PER_SEC(3), PER_SEC(DEG(360)), 0);
        if (fast_dec_word_timer(&state->fire_timer)) {
            snivelak_drop_falling_shot(moby);
            snd_start_in_slot(17, 0, moby);
            state->fire_timer = math_random_int_range(45, 75);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 16.0f || math_fabs(g_hero.motion.pos[2] - state->initial_height) > 10.0f) moby_set_state(moby, SNIVELAK_WALKS, -1);
        break;
    case SNIVELAK_LOOKS_UP:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 16, 30, 0.0f);
            moby->anim_speed = 0.666f;
        }
        if (state->body->anim_flags & 2) moby_set_state(moby, SNIVELAK_WALKS, -1);
        break;
    case SNIVELAK_FIRES_ARMS:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, state->gun_side + 11, 20, 0.0f);
            if (!state->voice_delay) snd_play_unplayed_voice_line(moby, 17, 23);
            state->fired = 0;
            moby->anim_speed = 1.0f;
        }
        heading2 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading2, angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (!state->fired && state->body->seq == state->body->next_seq && moby_get_anim_value(state->body) >= 13.0f) {
            if (state->body->seq == 11) PlayMobySound(7, 0, moby);
            snivelak_fire_arm_shot(moby);
            state->fired = 1;
        } else if (moby_get_anim_value(state->body) > 20.0f) {
            anim_play_on_self_or_child(moby, state->gun_side + 11, 20, 0.0f);
            state->fired = 0;
        }
        if (moby->state_time > 300) moby_set_state(moby, SNIVELAK_CHANGES_PLACE, -1);
        break;
    case SNIVELAK_CHANGES_PLACE:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 10, 30, 6.0f);
            path_pick_new_slot(moby, g_snivelak_path_slot_arg_a, g_snivelak_path_slot_arg_b);
        }
        snivelak_move_along_path(moby, g_snivelak_path_speed_b * PER_SEC(1));
        if (vec_distance_xy(moby->position, state->point) < 1.0f) moby_set_state(moby, SNIVELAK_FIRES_ARMS, -1);
        snivelak_switch_fly_hover_state(moby);
        break;
    case SNIVELAK_IS_HURT:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 16, 30, 6.0f);
        heading3 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading3, angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (state->body->anim_flags & 2) {
            if ((float)state->info.max_health * 0.55f <= state->info.health) moby_set_state(moby, SNIVELAK_GOES_TO_TARGET, -1);
            else if (math_random_int_below(2) || !state->left_used || !state->right_used) moby_set_state(moby, SNIVELAK_TAKES_OFF, -1);
            else moby_set_state(moby, SNIVELAK_GOES_TO_TARGET, -1);
        }
        break;
    case SNIVELAK_GOES_TO_TARGET:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 10, 30, 6.0f);
            snivelak_find_closest_path_point(moby, state->target->position);
        }
        snivelak_move_along_path(moby, g_snivelak_path_speed_b * PER_SEC(1));
        if (vec_distance_xy(moby->position, state->point) < 1.0f) {
            if (math_fabs(state->target->position[2] - 120.0f) < 1.0f) moby_set_state(moby, SNIVELAK_SMASHES_TARGET, -1);
            else moby_set_state(moby, SNIVELAK_AIMS_LASER, -1);
        }
        break;
    case SNIVELAK_AIMS_LASER:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 22) anim_start_blended(moby, 22, 0, 20);
            anim_start_blended(state->body, 3, 0, 30);
            state->aim_timeout = 120;
            state->aim_time = g_snivelak_aim_time;
            state->aim_blend = 0.0f;
            state->rise_speed = 0.0f;
        }
        if (state->target) {
            angle = fast_arc_tan(state->target->position[0] - moby->position[0], state->target->position[1] - moby->position[1]);
        } else {
            angle = fast_arc_tan(state->last_player[0] - moby->position[0], state->last_player[1] - moby->position[1]);
        }
        math_approach_target_with_direction_mode(&moby->rot[2], angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (FastDiffRots(angle, moby->rot[2]) < DEG(5)) {
            ApproachValue(&state->aim_time, 0.0f, g_snivelak_aim_decay_rate * PER_SEC(1));
            ApproachValue(&state->aim_blend, 1.0f, PER_SEC(4));
            slot1 = VOICE_ROW(state->sound);
            if (slot1->voice.moby != state->body || !slot1->voice.state)
                state->sound = PlayMobySound(2, 4, state->body);
            gfx_add_draw_callback_first(snivelak_draw_laser_beam, moby);
        }
        if ((state->target && (state->target->flags & 1) && fast_dec_word_timer(&state->aim_timeout)) || (!state->target && state->aim_time <= 0.0f)) {
            moby_set_state(moby, SNIVELAK_SHOOTS, SNIVELAK_FIGHTS);
            sound1 = state->sound;
            if (sound1 != -1) {
                slot2 = VOICE_ROW(sound1);
                if (slot2->voice.moby == state->body && slot2->voice.state) snd_stop_voice(sound1);
            }
            state->sound = -1;
        }
        break;
    case SNIVELAK_SMASHES_TARGET:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 1, 30, 0.0f);
            moby->anim_speed = 0.5f;
        }
        angle = fast_arc_tan(state->target->position[0] - moby->position[0], state->target->position[1] - moby->position[1]);
        math_approach_target_with_direction_mode(&moby->rot[2], angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        frame2 = moby_get_anim_value(moby);
        if (frame2 > 30.0f) ApproachValue(&moby->anim_speed, 1.0f, PER_SEC(8));
        if (frame2 > 40.0f && frame2 < 42.0f) coll_sweep_from_object(moby, state->target->position, 4.0f, 0x10001, (float)state->info.attack_damage[0], 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
        else if (g_hero.state.current == HERO_STATE_HURT && g_hero.state_timer == 1 && (g_hero.damage_source_moby) == moby) snd_play_unplayed_voice_line(moby, 24, 27);
        break;
    case SNIVELAK_TAKES_OFF:
        if (moby_enters_state(moby)) {
            state->rise_speed = 0.0f;
            state->has_started = 1;
            anim_play_on_self_or_child(moby, 0, 30, state->rise_speed);
            if (state->left_used == state->right_used) {
                state->projectile = !math_random_int_below(2) ? 0 : snivelak_spawn_rock_projectile(moby, 1);
            } else if (!state->left_used) state->projectile = snivelak_spawn_rock_projectile(moby, 1);
            else state->projectile = 0;
        }
        heading6 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading6, angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (moby->position[2] > state->initial_height + 20.0f) {
            if (state->projectile) { moby_set_state(moby, SNIVELAK_THROWS_ROCK, -1);
            state->left_used = 1; }
            else { moby_set_state(moby, SNIVELAK_FIRES_LOBBED_SHOTS, -1);
            state->right_used = 1; }
        }
        break;
    case SNIVELAK_FIRES_LOBBED_SHOTS:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 14, 30, 0.0f);
        heading7 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading7, angle, &state->turn_velocity, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(720)), 0);
        if (state->body->seq == state->body->next_seq && (g_level_frame_count_l16 & 15) == (((int)moby >> 8) & 15)) snivelak_fire_lobbed_shot(moby);
        if (moby->state_time > 180) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
        break;
    case SNIVELAK_THROWS_ROCK:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 6, 30, 0.0f);
        moby_transform_joint_point(state->body, 3, work.bone);
        switch (state->body->next_seq) {
        case 6:
            if (coll_is_behind_surface(state->projectile)) {
                snivelak_attach_child_to_parent_pose(state->projectile, work.bone);
                anim_play_on_self_or_child(moby, 7, 5, 0.0f);
            }
            break;
        case 7:
            snivelak_attach_child_to_parent_pose(state->projectile, work.bone);
            if (state->body->anim_flags & 2) anim_play_on_self_or_child(moby, 9, 5, 0.0f);
            break;
        case 9:
            if (state->projectile) {
                snivelak_attach_child_to_parent_pose(state->projectile, work.bone);
                if (state->body->seq == 9 && moby_get_anim_value(state->body) > 16.0f) {
                    gravity = PER_SEC_SQ(5);
                    distance = vec_distance_xy(state->projectile->position, state->target->position) * PER_SEC_SQ(30);
                    FastVecSub(velocity, state->target->position, state->projectile->position);
                    velocity[2] = 0.0f;
                    vec_scale_to_length(velocity, velocity, distance);
                    velocity[2] = weapon_compute_shot_launch_speed(state->projectile->position, state->target->position, 0, distance, -gravity);
                    snivelak_launch_projectile(state->projectile, velocity, gravity);
                    state->projectile = 0;
                }
            }
            if (state->body->anim_flags & 2) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
            break;
        }
        break;
    case SNIVELAK_EXPLODES:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 16, 30, 0.0f);
            moby->anim_speed = 0.5f;
            state->has_started = 1;
            if (state->rise_speed < 0.0f) state->rise_speed = 0.0f;
            sound2 = state->sound;
            if (sound2 != -1) {
                slot3 = VOICE_ROW(sound2);
                if (slot3->voice.moby == state->body && slot3->voice.state) snd_stop_voice(sound2);
            }
            state->sound = -1;
            sound3 = state->body_sound;
            if (sound3 != -1) {
                slot4 = VOICE_ROW(sound3);
                if (slot4->voice.moby == moby && slot4->voice.state) snd_stop_voice(sound3);
            }
            state->body_sound = -1;
        }
        heading8 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading8, angle, &state->turn_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(360)), 0);
        if ((g_level_frame_count_l16 & 15) == (((int)moby >> 8) & 15)) {
            *(VecQuad *)work.vectors.offset = 0;
            work.vectors.offset[0] = math_random_signed_float_range(0.0f, 6.0f);
            work.vectors.offset[1] = math_random_signed_float_range(0.0f, 6.0f);
            work.vectors.offset[2] = math_random_float_range(5.0f, 20.0f);
            {
                VecQuad q = *(VecQuad *)work.vectors.offset;
                *(VecQuad *)work.vectors.position = q;
            }
            FastVecAdd(work.vectors.position, work.vectors.position, moby->position);
            FastVecSub(work.vectors.offset, g_camera_l16.pos, work.vectors.position);
            vec_scale_to_length(work.vectors.offset, work.vectors.offset, 1.0f);
            part_spawn_blast_effect_moby(moby, work.vectors.position, work.vectors.offset, 0.0f);
            snd_play_from_class_bank(6, 0, moby, 0xf78);
        }
        if (state->body->seq == state->body->next_seq && state->body->next_frame > 29) start_white_fade_l16(5, 5.0f, 15.0f);
        if (g_white_fade_l16 >= 1.0f) {
            moby_set_state(moby, SNIVELAK_FALLS, -1);
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
            state->has_started = 0;
        }
        break;
    case SNIVELAK_FALLS:
        moby->anim_speed = 0.1f;
        state->body->anim_speed = 0.1f;
        state->has_started = 0;
        state->rise_speed -= PER_SEC_SQ(20);
        moby->position[2] += state->rise_speed;
        if (moby->state_time > 90 && g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] != 2 && req_push_queue(&g_request_queue_l16, 133)) {
            moby_set_state(moby, SNIVELAK_IS_GONE, -1);
            req_push_queue(&g_request_queue_l16, 17);
            req_push_queue(&g_request_queue_l16, 134);
            req_launch_queued((RequestQueueData *)&g_request_queue_l16);
            cutscene_set_end_callback((int)snivelak_clean_up_boss_and_free, moby);
        }
        break;
    case SNIVELAK_IS_GONE:
        if (moby_enters_state(moby)) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
            state->body->flags |= 0x41;
            state->body->flags &= 0xefff;
            state->body->collision = 0;
            state->first_light->flags |= 0x41;
            state->first_light->flags &= 0xefff;
            state->first_light->collision = 0;
            state->second_light->flags |= 0x41;
            state->second_light->flags &= 0xefff;
            state->second_light->collision = 0;
        }
        if (g_current_game_mode_l16 == 2) SetMobyAndGroupsEnabled(moby, 0);
        break;
    }
    snivelak_part_update(moby);
    snivelak_copy_bones_to_children(moby);
    if (state->has_started) {
        slot5 = VOICE_ROW(state->body_sound);
        if (slot5->voice.moby != moby || !slot5->voice.state)
            state->body_sound = PlayMobySound(10, 4, moby);
    } else {
        sound4 = state->body_sound;
        if (sound4 != -1) {
            slot6 = VOICE_ROW(sound4);
            if (slot6->voice.moby == moby && slot6->voice.state)
                snd_stop_voice(sound4);
        }
        state->body_sound = -1;
    }
}
