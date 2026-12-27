#include "common.h"
#include "pvars/snivelak.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/hero.h"
#include "moby_classes.h"
#include "globals/request_queue_data.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "globals/camera_position_data.h"
typedef union {
    float bone[16];
    struct { float position[4], offset[4]; } vectors;
} BossWork;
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
extern void UpdateSnivelakBossDamage_pal(Moby *);
extern void snivelak_finish_boss_intro_state_pal(Moby *);
extern void snivelak_clean_up_boss_and_free_pal(Moby *);
extern void anim_play_on_self_or_child(Moby *, int, int, float);
extern void snd_play_unplayed_voice_line_pal(Moby *, int, int);
extern void snivelak_find_closest_path_point(Moby *, void *);
extern void snivelak_move_along_path_pal(Moby *, float);
extern void RequestVoiceLine_pal(Moby *, int);
extern void snivelak_fire_body_shots_pal(Moby *);
extern float math_approach_target_with_direction_mode(float *, float, float, float, float, float *, int);
extern void snivelak_drop_falling_shot_pal(Moby *);
extern void snivelak_fire_arm_shot_pal(Moby *);
extern void path_pick_new_slot(Moby *, float, float);
extern void snivelak_switch_fly_hover_state_pal(Moby *);
extern void anim_start_blended_pal(Moby *, int, int, int);
extern void snivelak_draw_laser_beam_pal(void *);
extern int coll_sweep_from_object(Moby *, void *, int, int, int, int, float, float, float);
extern u8 *snivelak_spawn_rock_projectile_pal(Moby *, int);
extern void snivelak_fire_lobbed_shot_pal(Moby *);
extern int coll_is_behind_surface(Moby *);
extern void snivelak_attach_child_to_parent_pose(Moby *, Moby *);
extern void snivelak_launch_projectile_pal(Moby *, void *, float);
extern char *part_spawn_blast_effect_moby_pal(Moby *, void *, void *, float);
extern void start_white_fade_l16(int, float, float);
extern void SetMobyAndGroupsEnabled(Moby *, int);
extern void snivelak_part_update(Moby *);
extern void snivelak_copy_bones_to_children(Moby *);

/* Advances the boss's arena, animation, aiming and projectile phases. */
void snivelak_update_pal(Moby *moby)
{
    VoicePoolRow *slot1;
    VoicePoolRow *death_attack_rec;
    VoicePoolRow *death_body_rec;
    VoicePoolRow *body_stop_rec;
    VoicePoolRow *slot5;
    VoicePoolRow *attack_end_rec;
    SnivelakVars *state = moby->pvars;
    BossWork work;
    float velocity[4] __attribute__((aligned(16)));
    float angle, distance, frame, frame2, gravity;
    u8 *flags;
    float *heading0, *heading1, *heading2, *heading3, *heading6, *heading7, *heading8;
    int next, sound1, sound2, sound3, sound4;
    UpdateSnivelakBossDamage_pal(moby);
    if (!moby || moby->state == MOBY_FREE || moby->state == MOBY_DELETED) return;

    switch (moby->behavior) {
    case SNIVELAK_IS_NOT_STARTED:
        if (IsPointInCuboid(g_hero.motion.pos, state->entry_area) ||
            (IsPointInCuboid(g_hero.motion.pos, state->exit_area) && g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] == 1)) {
            flags = g_game_flag_table;
            if (!flags[0x83]) {
                if (req_push_queue(&g_request_queue_l16, 132)) {
                    req_launch_queued((RequestQueueData *)&g_request_queue_l16);
                    cutscene_set_end_callback((int)snivelak_finish_boss_intro_state_pal, moby);
                    flags[0x83] = 1;
                    state->was_hit = 1;
                }
            } else if (!game_is_either_mode_two()) {
                snivelak_finish_boss_intro_state_pal(moby);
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
            anim_play_on_self_or_child(moby, 10, 12, 3.0f);
            if (!math_random_int_below(1)) {
                if (vec_distance_squared_xy(moby->position, g_hero.motion.pos) > 1600.0f)
                    snd_play_unplayed_voice_line_pal(moby, 3, 6);
                else snd_play_unplayed_voice_line_pal(moby, 7, 11);
            }
        }
        snivelak_find_closest_path_point(moby, g_hero.motion.pos);
        snivelak_move_along_path_pal(moby, g_snivelak_path_speed_a * PAL_SPEED(PER_SEC(1)));
        if (vec_distance_xy(moby->position, state->point) < 32.0f) {
            frame = moby_get_anim_value(moby);
            if (math_fabs(frame - 5.0f) < 1.0f || math_fabs(frame - 21.0f) < 1.0f) {
                PlayMobySound(8, 0, moby);
                moby_set_state(moby, SNIVELAK_SHOOTS, -1);
            }
        }
        snivelak_switch_fly_hover_state_pal(moby);
        break;
    case SNIVELAK_DROPS:
        if (moby_enters_state(moby)) state->rise_speed = 0.0f;
        state->rise_speed -= 0.012f;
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
            anim_play_on_self_or_child(moby, 3, PAL_FRAMES(15), 6.0f);
            if (!math_random_int_below(1)) snd_play_unplayed_voice_line_pal(moby, 12, 15);
        }
        if (!state->taunted && !state->voice_delay && !math_random_int_below(2) &&
            g_hero.state.current == HERO_STATE_HURT && g_hero.state_timer == 1 && (g_hero.damage_source_moby) &&
            g_hero.damage_source_moby->oclass == MOBY_CLASS_FLYING_PROJECTILE) {
            state->taunted = 1;
            RequestVoiceLine_pal(moby, 16);
        }
        if ((g_level_frame_count_l16 & 15) == (((int)moby >> 8) & 15)) snivelak_fire_body_shots_pal(moby);
        snivelak_find_closest_path_point(moby, g_hero.motion.pos);
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) moby_set_state(moby, SNIVELAK_LOOKS_UP, -1);
        else if (vec_distance_xy(moby->position, state->point) > 48.0f) moby_set_state(moby, SNIVELAK_WALKS, -1);
        else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 12.0f &&
                 math_fabs(g_hero.motion.pos[2] - state->initial_height) < 10.0f) moby_set_state(moby, SNIVELAK_HOVERS, -1);
        else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) > DEG_PER_SEC(900)) moby_set_state(moby, SNIVELAK_TURNS, -1);
            else if (moby->state_time > PAL_FRAMES(900)) {
                moby_set_state(moby, SNIVELAK_AIMS_LASER, -1);
                state->target = 0;
                qcopy(state->last_player, g_hero.motion.near_ground_point);
            }
        }
        snivelak_switch_fly_hover_state_pal(moby);
        break;
    case SNIVELAK_TURNS:
        if (moby_enters_state(moby)) {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
            if (fast_subtract_rotations(moby->rot[2], angle) > 0.0f)
                anim_play_on_self_or_child(moby, 10, 25, 1.0f);
            else
                anim_play_on_self_or_child(moby, 10, 25, 10.0f);
        }
        heading0 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading0, angle, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), &state->turn_velocity, 0);
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG(5) && moby->seq == moby->next_seq) moby_set_state(moby, SNIVELAK_SHOOTS, -1);
        break;
    case SNIVELAK_HOVERS:
        if (moby_enters_state(moby)) {
            state->rise_speed = 0.0f;
            state->has_started = 1;
            state->fire_timer = 25;
            anim_play_on_self_or_child(moby, 0, 25, state->rise_speed);
        }
        heading1 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading1, angle, PAL_ACCEL(DEG_PER_SEC(3)), PAL_ACCEL(DEG_PER_SEC(3)), PAL_SPEED(PER_SEC(DEG(360))), &state->turn_velocity, 0);
        if (fast_dec_word_timer(&state->fire_timer)) {
            snivelak_drop_falling_shot_pal(moby);
            snd_start_in_slot(17, 0, moby);
            state->fire_timer = PAL_FRAMES(math_random_int_range(45, 75));
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 16.0f || math_fabs(g_hero.motion.pos[2] - state->initial_height) > 10.0f) moby_set_state(moby, SNIVELAK_WALKS, -1);
        break;
    case SNIVELAK_LOOKS_UP:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 16, 25, 0.0f);
            moby->anim_speed = 0.666f;
        }
        if (state->body->anim_flags & 2) moby_set_state(moby, SNIVELAK_WALKS, -1);
        break;
    case SNIVELAK_FIRES_ARMS:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, state->gun_side + 11, 17, 0.0f);
            if (!state->voice_delay) snd_play_unplayed_voice_line_pal(moby, 17, 23);
            state->fired = 0;
            moby->anim_speed = 1.0f;
        }
        heading2 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading2, angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        if (!state->fired && state->body->seq == state->body->next_seq && moby_get_anim_value(state->body) >= 13.0f) {
            if (state->body->seq == 11) PlayMobySound(7, 0, moby);
            snivelak_fire_arm_shot_pal(moby);
            state->fired = 1;
        } else if (moby_get_anim_value(state->body) > 20.0f) {
            anim_play_on_self_or_child(moby, state->gun_side + 11, 17, 0.0f);
            state->fired = 0;
        }
        if (moby->state_time > PAL_FRAMES(300)) moby_set_state(moby, SNIVELAK_CHANGES_PLACE, -1);
        break;
    case SNIVELAK_CHANGES_PLACE:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 10, 25, 6.0f);
            path_pick_new_slot(moby, g_snivelak_path_slot_arg_a, g_snivelak_path_slot_arg_b);
        }
        snivelak_move_along_path_pal(moby, g_snivelak_path_speed_b * PAL_SPEED(PER_SEC(1)));
        if (vec_distance_xy(moby->position, state->point) < 1.0f) moby_set_state(moby, SNIVELAK_FIRES_ARMS, -1);
        snivelak_switch_fly_hover_state_pal(moby);
        break;
    case SNIVELAK_IS_HURT:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 16, 25, 6.0f);
        heading3 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading3, angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        if (state->body->anim_flags & 2) {
            if ((float)state->info.max_health * 0.55f <= state->info.health) moby_set_state(moby, SNIVELAK_GOES_TO_TARGET, -1);
            else if (math_random_int_below(2) || !state->left_used || !state->right_used) moby_set_state(moby, SNIVELAK_TAKES_OFF, -1);
            else moby_set_state(moby, SNIVELAK_GOES_TO_TARGET, -1);
        }
        break;
    case SNIVELAK_GOES_TO_TARGET:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 10, 25, 6.0f);
            snivelak_find_closest_path_point(moby, state->target->position);
        }
        snivelak_move_along_path_pal(moby, g_snivelak_path_speed_b * PAL_SPEED(PER_SEC(1)));
        if (vec_distance_xy(moby->position, state->point) < 1.0f) {
            if (math_fabs(state->target->position[2] - 120.0f) < 1.0f) moby_set_state(moby, SNIVELAK_SMASHES_TARGET, -1);
            else moby_set_state(moby, SNIVELAK_AIMS_LASER, -1);
        }
        break;
    case SNIVELAK_AIMS_LASER:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 22) anim_start_blended_pal(moby, 22, 0, 17);
            anim_start_blended_pal(state->body, 3, 0, 25);
            state->aim_timeout = 100;
            state->aim_time = g_snivelak_aim_time;
            state->aim_blend = 0.0f;
            state->rise_speed = 0.0f;
        }
        if (state->target) {
            angle = fast_arc_tan(state->target->position[0] - moby->position[0], state->target->position[1] - moby->position[1]);
        } else {
            angle = fast_arc_tan(state->last_player[0] - moby->position[0], state->last_player[1] - moby->position[1]);
        }
        math_approach_target_with_direction_mode(&moby->rot[2], angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        if (FastDiffRots(angle, moby->rot[2]) < DEG(5)) {
            ApproachValue(&state->aim_time, 0.0f, g_snivelak_aim_decay_rate * PAL_SPEED(PER_SEC(1)));
            ApproachValue(&state->aim_blend, 1.0f, PAL_SPEED(PER_SEC(4)));
            slot1 = VOICE_ROW(state->sound);
            if (slot1->voice.moby != state->body || !slot1->voice.state)
                state->sound = PlayMobySound(2, 4, state->body);
            gfx_add_draw_callback_first(snivelak_draw_laser_beam_pal, moby);
        }
        if ((state->target && (state->target->flags & 1) && fast_dec_word_timer(&state->aim_timeout)) || (!state->target && state->aim_time <= 0.0f)) {
            moby_set_state(moby, SNIVELAK_SHOOTS, SNIVELAK_FIGHTS);
            sound1 = state->sound;
            if (sound1 != -1) {
                attack_end_rec = VOICE_ROW(sound1);
                if (attack_end_rec->voice.moby == state->body && attack_end_rec->voice.state) snd_stop_voice(sound1);
            }
            state->sound = -1;
        }
        break;
    case SNIVELAK_SMASHES_TARGET:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 1, PAL_FRAMES(30), 0.0f);
            moby->anim_speed = 0.5f;
        }
        angle = fast_arc_tan(state->target->position[0] - moby->position[0], state->target->position[1] - moby->position[1]);
        math_approach_target_with_direction_mode(&moby->rot[2], angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        frame2 = moby_get_anim_value(moby);
        if (frame2 > 30.0f) ApproachValue(&moby->anim_speed, 1.0f, PAL_SPEED(PER_SEC(8)));
        if (frame2 > 40.0f && frame2 < 42.0f) coll_sweep_from_object(moby, state->target->position, 0x10001, 0, 1, 0, 4.0f, (float)state->info.attack_damage[0], 1.0f);
        if (moby->anim_flags & MOBY_ANIM_ENDED) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
        else if (g_hero.state.current == HERO_STATE_HURT && g_hero.state_timer == 1 && (g_hero.damage_source_moby) == moby) snd_play_unplayed_voice_line_pal(moby, 24, 27);
        break;
    case SNIVELAK_TAKES_OFF:
        if (moby_enters_state(moby)) {
            state->rise_speed = 0.0f;
            state->has_started = 1;
            anim_play_on_self_or_child(moby, 0, 25, state->rise_speed);
            if (state->left_used == state->right_used) {
                state->projectile = !math_random_int_below(2) ? 0 : snivelak_spawn_rock_projectile_pal(moby, 1);
            } else if (!state->left_used) state->projectile = snivelak_spawn_rock_projectile_pal(moby, 1);
            else state->projectile = 0;
        }
        heading6 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading6, angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        if (moby->position[2] > state->initial_height + 20.0f) {
            if (state->projectile) { moby_set_state(moby, SNIVELAK_THROWS_ROCK, -1);
            state->left_used = 1; }
            else { moby_set_state(moby, SNIVELAK_FIRES_LOBBED_SHOTS, -1);
            state->right_used = 1; }
        }
        break;
    case SNIVELAK_FIRES_LOBBED_SHOTS:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 14, 25, 0.0f);
        heading7 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading7, angle, PAL_ACCEL(DEG(0.2f)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))), &state->turn_velocity, 0);
        if (state->body->seq == state->body->next_seq && (g_level_frame_count_l16 & 15) == (((int)moby >> 8) & 15)) snivelak_fire_lobbed_shot_pal(moby);
        if (moby->state_time > PAL_FRAMES(180)) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
        break;
    case SNIVELAK_THROWS_ROCK:
        if (moby_enters_state(moby)) anim_play_on_self_or_child(moby, 6, PAL_FRAMES(30), 0.0f);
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
                    gravity = PAL_ACCEL(PER_SEC_SQ(5));
                    distance = vec_distance_xy(state->projectile->position, state->target->position) * 0.01f;
                    FastVecSub(velocity, state->target->position, state->projectile->position);
                    velocity[2] = 0.0f;
                    vec_scale_to_length(velocity, velocity, distance);
                    velocity[2] = weapon_compute_shot_launch_speed(state->projectile->position, state->target->position, 0, distance, -gravity);
                    snivelak_launch_projectile_pal(state->projectile, velocity, gravity);
                    state->projectile = 0;
                }
            }
            if (state->body->anim_flags & 2) moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
            break;
        }
        break;
    case SNIVELAK_EXPLODES:
        if (moby_enters_state(moby)) {
            anim_play_on_self_or_child(moby, 16, 25, 0.0f);
            moby->anim_speed = 0.5f;
            state->has_started = 1;
            if (state->rise_speed < 0.0f) state->rise_speed = 0.0f;
            sound2 = state->sound;
            if (sound2 != -1) {
                death_attack_rec = VOICE_ROW(sound2);
                if (death_attack_rec->voice.moby == state->body && death_attack_rec->voice.state) snd_stop_voice(sound2);
            }
            state->sound = -1;
            sound3 = state->body_sound;
            if (sound3 != -1) {
                death_body_rec = VOICE_ROW(sound3);
                if (death_body_rec->voice.moby == moby && death_body_rec->voice.state) snd_stop_voice(sound3);
            }
            state->body_sound = -1;
        }
        heading8 = &moby->rot[2];
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading8, angle, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), &state->turn_velocity, 0);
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
            part_spawn_blast_effect_moby_pal(moby, work.vectors.position, work.vectors.offset, 0.0f);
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
        state->rise_speed -= 0.008f;
        moby->position[2] += state->rise_speed;
        if (moby->state_time > 75 && g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] != 2 && req_push_queue(&g_request_queue_l16, 133)) {
            moby_set_state(moby, SNIVELAK_IS_GONE, -1);
            req_push_queue(&g_request_queue_l16, 17);
            req_push_queue(&g_request_queue_l16, 134);
            req_launch_queued((RequestQueueData *)&g_request_queue_l16);
            cutscene_set_end_callback((int)snivelak_clean_up_boss_and_free_pal, moby);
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
            body_stop_rec = VOICE_ROW(sound4);
            if (body_stop_rec->voice.moby == moby && body_stop_rec->voice.state)
                snd_stop_voice(sound4);
        }
        state->body_sound = -1;
    }
}
