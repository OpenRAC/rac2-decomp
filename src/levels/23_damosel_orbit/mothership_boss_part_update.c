#include "names.h"
/* Level 23 boss state update: a 21-way state switch, shared cleanup and the
 * attached-object tables. "Boss" is inferred from its behaviour. It reads $gp
 * data (hence -G8) and has its own jump table and constants, so it lives in a
 * unit of its own.
 * NOTE REVIEW: four initial values at declarations are dead stores that flow
 * removes: jointPosition, enemy, mode and wasActive, all locals the function
 * really uses. All four are needed: with three or none, only the PRE spill
 * slots at 0x118-0x130 differ. They raise gcse's insn count, which sets the
 * PRE hash-table size and so the order of the reaching registers taking those
 * slots. No statement retail really has was identified to do this instead,
 * and no substitute wording was compiled.
 */
#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct {
    char prefix[0x18]; u8 enabled, count, kind;
    char reserved[0x65]; u8 payload[1];
} DispatchContext;
typedef struct LvlSlotNode { char prefix[0x1c]; struct LvlSlotNode *next; } LvlSlotNode;
typedef struct LvlSlotCtx { char prefix[0x50]; LvlSlotNode *head; } LvlSlotCtx;
extern u8 *g_mothership_crowd_mobys[];
extern float g_mothership_height_thresholds[] __attribute__((sda));
extern float g_mothership_surface_radius[] __attribute__((sda));
extern int g_enemy_relocate_count[] __attribute__((sda));
extern int g_boss_player_above_flag[] __attribute__((sda));
extern int g_boss_fight_timer[] __attribute__((sda));
extern int g_boss_camera_timer[] __attribute__((sda));
extern float g_player_target_point[4] __attribute__((sda));
extern float g_boss_hit_point[4] __attribute__((sda));
extern float g_boss_target_pos_a[4] __attribute__((sda));
extern float g_boss_target_pos_b[4] __attribute__((sda));
extern float g_boss_joint_world_pos[4] __attribute__((sda));
extern float g_boss_blended_world_pos[4] __attribute__((sda));
extern float g_camera_l23_position[];
extern VecQuad g_boss_part_transform_rows[] NOT_SDA;
extern VecQuad g_light_effect_table NOT_SDA;
extern VecQuad g_boss_part_zero_quad NOT_SDA;
extern float g_boss_part_back_offset_scale __attribute__((sda));
extern float g_boss_part_surface_radius_a __attribute__((sda));
extern float g_boss_part_back_offset_scale_b __attribute__((sda));
extern int g_boss_fade_duration_frames __attribute__((sda));
extern int g_boss_part_was_active __attribute__((sda));
extern int g_boss_part_mode_flag __attribute__((sda));
extern float g_boss_drift_active_flag __attribute__((sda));
extern float g_boss_part_third_position_scale __attribute__((sda));
extern int g_boss_part_age_counter __attribute__((sda));
extern int g_boss_part_timer_default __attribute__((sda));
extern int g_boss_part_timer __attribute__((sda));
extern int g_counter_effect_active __attribute__((sda));
extern u8 *g_mothership_boss_moby __attribute__((sda));
extern float g_boss_hero_offset_scale_a __attribute__((sda));
extern float g_boss_hero_offset_scale_b __attribute__((sda));
extern float g_boss_first_measure_a __attribute__((sda));
extern float g_boss_first_measure_b __attribute__((sda));
extern float g_boss_second_measure_a __attribute__((sda));
extern float g_boss_second_measure_b __attribute__((sda));
extern float g_boss_second_measure_limit __attribute__((sda));
extern float g_boss_surface_height __attribute__((sda));
extern float g_boss_second_measure_c __attribute__((sda));
extern int g_boss_part_enable_value __attribute__((sda));
extern float g_boss_timer_base_value __attribute__((sda));
extern float g_boss_timer_value __attribute__((sda));
extern int g_boss_part_phase_value __attribute__((sda));
extern int g_boss_part_age_limit __attribute__((sda));
extern float g_boss_arena_radius __attribute__((sda));
extern int g_boss_part_sound_voice __attribute__((sda));
extern float g_boss_joint_vec_scale __attribute__((sda));
extern float g_boss_blend_position_length __attribute__((sda));
extern float g_boss_timer_mode_limit __attribute__((sda));
extern int g_boss_part_cooldown_frames __attribute__((sda));
extern int g_boss_half_time_frames __attribute__((sda));
extern int g_boss_part_index __attribute__((sda));
extern float g_boss_blast_range __attribute__((sda));
extern int g_charged_l23_blast_timer __attribute__((sda));
extern float g_mothership_max_health __attribute__((sda));
extern int g_boss_part_hit_counter[] __attribute__((sda));
extern int g_boss_player_seen_flag __attribute__((sda));

extern int fast_dec_word_timer(char *);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecSub(char *, char *, char *);
extern float FastVecLength(char *);
extern float fast_vec_dist(char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern float gravity_get_center_distance(char *);
extern void moby_transform_joint_point(char *, int, char *);
extern void AttachManipulator(u8 *, unsigned int, u8 *);
extern void moby_set_state(u8 *, int, int);
extern float math_random_float_range(float, float);
extern int flag_set_first_pending(u8 *);
extern void mat_get_euler_angles(float *, float *);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int moby_dispatch_action_by_kind(void *, DispatchContext *);
extern void cancel_hero_item_animation(void);
extern void release_moby_animation_slot(LvlSlotCtx *, LvlSlotNode **);
extern void moby_store_position_private(u8 *, void *);
extern int player_slot_has_object(unsigned int);
extern int charged_shot_get_for_owner(int);
extern void charged_shot_release(int, int);
extern int actuator_play_pattern(unsigned int);
extern int moby_check_target_point_from_offset(char *, void *);
extern void boss_turn_gun_toward_target(char *);
extern void mothership_project_point_onto_surface(char *, float);
extern void mothership_update_gun_pick_target(char *);
extern void mothership_tick_timers(char *);
extern void mothership_relatch_first_measure(char *, float *);
extern void mothership_relatch_second_measure(char *, float *);
extern void mothership_mark_held(char *);
extern void mothership_set_timer_value(float);
extern void mothership_disable_part_flags(char *);
extern void mothership_free_effect_handles(void);
extern void mothership_spring_second_measure(char *);
extern void mothership_clear_measure_flags(char *);
extern void mothership_ease_value_to_target(char *);
extern void mothership_release_effect_handles(char *);
/* Action-helper inputs were checked against retail. Their discarded result
   declarations remain hypotheses where no deliberate result bank is observable. */
extern void mothership_update(u8 *);
extern void mothership_fire_gun_at_target(char *);
extern void FollowWaypointPath(char *, float);
extern void mothership_update_shield_fade(char *);
extern int UpdateAimTurn(char *, char *);
extern int mothership_fire_weapon(char *, char *);
extern void mothership_update_energy_barrier(char *);
extern void boss_drift_along_path(char *);
extern void mothership_update_charged_blast(char *);
extern void boss_update_effect_pools(char *);
extern void boss_update_damage_phases(char *);
extern void object_copy_vector_to_selected(char *);
extern void cam_set_state_rotation(char *);
extern void SetCamera5Pose(char *, char *, int, int, void *);
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern void FadeToBlack(int);
extern void moby_copy_joint_transform_to_object(u8 *, char *, int, int);
extern void hero_reset_position_and_direction(char *, char *, int, int);
extern int hero_l22_set_move_state(int, int);
extern char *effect_create_attached(char *, char *);
extern void build_axis_rotation_quaternion(char *, int, float);

typedef struct { char *value; } StatePointer;
/* The five attached objects listed at state + 0x358. */
typedef struct { char *entry[5]; } LinkTable;

/* Per-frame update of the Mothership Boss Part (moby class 3967): reads the hero, runs the state machine and keeps its attached parts in place. */
void mothership_boss_part_update(Moby *object)
{
    char direction[16] __attribute__((aligned(16)));
    float jointMatrix[16] __attribute__((aligned(16)));
    char jointOffset[16] __attribute__((aligned(16)));
    char blendedPosition[16] __attribute__((aligned(16)));
    char localPosition[16] __attribute__((aligned(16)));
    MothershipVars *state = object->pvars;
    char *jointPosition = 0;
    char *enemy = 0;
    float height, distance;
    unsigned int mode = 0;
    int wasActive = 0;

    mothership_update(object);
    if (g_boss_part_age_counter > 200)
        return;
    g_boss_drift_active_flag = 0.0f;
    fast_dec_word_timer((char *)g_boss_fight_timer);
    wasActive = (state->unk_604);
    g_boss_part_was_active = wasActive != 0;
    if (!wasActive && (state->unk_60C) != -1)
        g_counter_effect_active = 1;
    else
        g_counter_effect_active = 0;
    if (!g_mothership_boss_moby)
        return;
    boss_turn_gun_toward_target((char *)object);
    (state->unk_604) = 0;
    FastVecScale((char *)g_player_target_point, g_hero.moby->rot_rows[2], g_boss_hero_offset_scale_a);
    FastVecAdd((char *)g_player_target_point, (char *)g_player_target_point, ((char *)(&g_hero.motion)));
    FastVecScale((char *)g_boss_hit_point, g_hero.moby->rot_rows[2], g_boss_hero_offset_scale_b);
    FastVecAdd((char *)g_boss_hit_point, (char *)g_boss_hit_point, ((char *)(&g_hero.motion)));
    qcopy(state->unk_3F0,((char *)(&g_hero.motion)));
    mothership_project_point_onto_surface(state->unk_3F0, 0.0f);
    qcopy(state->unk_3E0,object->position);
    mothership_project_point_onto_surface(state->unk_3E0, 0.0f);
    {
        float playerHeight = gravity_get_center_distance(((char *)(&g_hero.motion))) - g_mothership_surface_radius[0];
        (state->unk_5C0) = playerHeight;
        g_boss_player_above_flag[0] = (state->height_offset) < playerHeight;
    }
    FastVecSub(direction, state->unk_3F0, state->unk_3E0);
    (state->unk_5B8) = FastVecLength(direction);
    mothership_update_gun_pick_target((char *)object);
    (*(float *)((u8 *)state + 0x5BC)) = fast_vec_dist(object->position, ((char *)(&g_hero.motion)));
    moby_transform_joint_to_world((char *)object, 0x2a, jointOffset);
    moby_transform_joint_point((char *)object, 0x27, (char *)jointMatrix);
    FastVecScale((char *)g_boss_joint_world_pos, (char *)jointMatrix, g_boss_joint_vec_scale);
    FastVecAdd((char *)g_boss_joint_world_pos, (char *)g_boss_joint_world_pos, jointOffset);
    jointPosition = (char *)jointMatrix + 0x30;
    FastVecSub(blendedPosition, (char *)g_player_target_point, jointPosition);
    vec_scale_to_length(blendedPosition, blendedPosition, g_boss_blend_position_length);
    FastVecAdd((char *)g_boss_blended_world_pos, jointPosition, blendedPosition);
    (state->unk_404) = 0;
    if ((*(float *)((u8 *)state + 0x5BC)) < g_boss_timer_mode_limit)
        (state->unk_404) = !CollLine(g_boss_blended_world_pos, g_player_target_point, 0x10, g_hero.moby, 0);
    if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0])) {
        fast_dec_word_timer((char *)&g_boss_part_timer);
        if (object->state == 7 &&
            (!(state->unk_404) || !object->in_view || g_boss_timer_base_value + 40.0f < (*(float *)((u8 *)state + 0x5BC))) &&
            !g_boss_part_timer && !(state->unk_590)) {
            g_boss_part_timer = g_boss_part_timer_default;
            moby_set_state(g_mothership_crowd_mobys[g_boss_part_index], 6, 0);
            g_boss_part_index = (g_boss_part_index + 1) % 25;
        }
    }
    (state->unk_405) = 0;
    mode = object->state;
    if (mode != 4 && ((*(float *)((u8 *)state + 0x5BC)) < g_boss_timer_mode_limit || mode == 16) &&
        ((state->unk_5B8) >= g_boss_blast_range || (state->unk_5C0) <= (state->height_offset)))
        (state->unk_405) = moby_check_target_point_from_offset((char *)object, &g_hero.motion);
    mode = object->state;
    switch (mode) {
    case 0: goto state_default;
    case 4: goto state4;
    case 2: goto state2;
    case 3: goto state3;
    case 1: goto state1;
    case 7: goto state7;
    case 8: goto state8;
    case 9: goto state9;
    case 10: goto state10;
    case 11: goto state11;
    case 13: goto state13;
    case 14: goto state14;
    case 15: goto state15;
    case 12: goto state12;
    case 19: goto state19;
    case 5: goto state5;
    case 6: goto state6;
    case 16: goto state16;
    case 20: goto state20;
    default: goto state_default;
    }
state4:
    mothership_disable_part_flags((char *)object);
    g_hero.move_lock_timer = 10;
    if (flag_set_first_pending(object)) {
        mothership_free_effect_handles();
        FadeToBlack(g_boss_fade_duration_frames);
    } else {
        char transform[64] __attribute__((aligned(16)));
        char secondPosition[16] __attribute__((aligned(16)));
        char thirdPosition[16] __attribute__((aligned(16)));

        if (g_boss_fade_duration_frames / 2 < (*(unsigned short *)((u8 *)object + 0x96))) {
            boss_update_damage_phases((char *)object);
        } else if ((*(unsigned short *)((u8 *)object + 0x96)) == g_boss_fade_duration_frames / 2 - 4) {
            FadeToBlack(1);
            qcopy(transform+0x00,g_boss_part_transform_rows);
            qcopy(transform+0x10,&g_boss_part_transform_rows[1]);
            qcopy(transform+0x20,&g_boss_part_transform_rows[2]);
            qzero_nc(transform + 0x30);
            mat_get_euler_angles((float *)transform, (float *)localPosition);
            SetCamera5Pose((char *)g_camera_l23_position, localPosition, 1, 0, 0);
        } else if (g_boss_fade_duration_frames / 2 - 4 < (*(unsigned short *)((u8 *)object + 0x96))) {
            FadeToBlack(1);
            qcopy((transform + 0x00) ,object->rot_rows);
            qcopy((transform + 0x10) ,object->rot_rows[1]);
            qcopy((transform + 0x20) ,object->rot_rows[2]);
            qzero_nc(transform + 0x30);
            mat_get_euler_angles((float *)transform, (float *)localPosition);
            FastVecScale(secondPosition, object->rot_rows, -g_boss_part_back_offset_scale_b);
            FastVecAdd(secondPosition, secondPosition, object->position);
            mothership_project_point_onto_surface(secondPosition, 0.0f);
            hero_reset_position_and_direction(secondPosition, localPosition, 0x6f, 0);
            cam_set_state_rotation(localPosition);
            FastVecScale(thirdPosition, object->rot_rows, -g_boss_part_back_offset_scale);
            FastVecAdd(thirdPosition, thirdPosition, object->position);
            mothership_project_point_onto_surface(thirdPosition, g_boss_part_surface_radius_a);
            object_copy_vector_to_selected(thirdPosition);
            qzero(&g_boss_part_zero_quad);
            qzero(&g_light_effect_table);
        } else {
            FadeToBlack(1);
        }
    }
    ++(*(unsigned short *)((u8 *)object + 0x96));
    return;
state2:
    if (flag_set_first_pending(object)) {
        mothership_relatch_first_measure((char *)object, &g_boss_first_measure_b);
        mothership_relatch_second_measure((char *)object, &g_boss_surface_height);
        if (!(state->unk_4B1))
            AttachManipulator(object, 0x27, (u8 *)state + 0x4b0);
        (state->unk_578) = 1.4726215600967407f;
        build_axis_rotation_quaternion((char *)state + 0x4c0, 1, 1.4726215600967407f);
    }
    goto state_default;
state3:
    qcopy(state->unk_3D0,g_boss_target_pos_a);
    (state->unk_400) = ((char *)state->unk_3D0);
    FollowWaypointPath((char *)object, (state->height_offset));
    mothership_release_effect_handles((char *)object);
    moby_set_state(object, 7, 1);
    goto state_default;
state1:
    mothership_mark_held((char *)object);
    if (flag_set_first_pending(object)) {
        (state->unk_400) = (char *)g_boss_target_pos_a;
        mothership_relatch_first_measure((char *)object, &g_boss_first_measure_b);
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
    }
    if (fast_vec_dist(state->unk_3E0, (char *)g_boss_target_pos_a) < 10.0f)
        moby_set_state(object, 3, 0);
    else
        FollowWaypointPath((char *)object, (state->height_offset));
    goto state_default;
state7:
    mothership_mark_held((char *)object);
    fast_dec_word_timer((char *)state + 0x608);
    if (flag_set_first_pending(object)) {
        mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
        mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(5.0f, 45.0f));
    }
    if ((state->unk_60C) == -1) {
        moby_set_state(object, 6, 1);
        goto state_default;
    }
    if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !(*(int *)((u8 *)state + 0x608))) {
        if (g_boss_part_hit_counter[0] % 3 == 2)
            mothership_set_timer_value(g_boss_timer_base_value);
        else
            mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(25.0f, 55.0f));
        moby_set_state(object, 8, 1);
        ++g_boss_part_hit_counter[0];
    } else {
        boss_drift_along_path((char *)object);
        if ((*(unsigned short *)((u8 *)object + 0x96)) % 480 == 0) {
            if (g_enemy_relocate_count[0] < 4)
                mothership_set_timer_value(g_boss_timer_base_value + 60.0f);
            else
                mothership_set_timer_value(g_boss_timer_base_value + math_random_float_range(-4.0f, 80.0f));
        }
    }
    goto state_default;
state8:
    mothership_mark_held((char *)object);
    flag_set_first_pending(object);
    if (g_boss_timer_value - 6.0f <= (state->unk_5B8) && (state->unk_5B8) <= g_boss_timer_value + 6.0f)
        moby_set_state(object, 9, 1);
    else
        boss_drift_along_path((char *)object);
    goto state_default;
state9:
    if (flag_set_first_pending(object)) {
        boss_drift_along_path((char *)object);
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_b);
        (state->timer_598) = g_boss_part_phase_value;
        PlayMobySound(6, 0, (char *)object);
    } else if ((state->unk_5D8)) {
        if ((state->timer_598) <= 0) {
            moby_set_state(object, 10, 1);
        } else {
            if ((state->timer_598) == g_boss_part_phase_value) {
                int next;
                int i;
                PlayMobySound(0, 0, (char *)object);
                next = g_boss_part_index;
                for (i = 0; i < 4; ++i) {
                    char jointVector[16] __attribute__((aligned(16)));
                    float matrix[16] __attribute__((aligned(16)));
                    char thirdPosition[16] __attribute__((aligned(16)));
                    char extraPosition[16] __attribute__((aligned(16)));

                    enemy = (char *)g_mothership_crowd_mobys[next];
                    moby_set_state((u8 *)enemy, 2, 0);
                    next = (next + 1) % 25;
                    moby_transform_joint_to_world((char *)object, i + 30, jointVector);
                    moby_transform_joint_point((char *)object, i + 30, (char *)matrix);
                    FastVecScale(localPosition, (char *)matrix + 0x20, -16.0f);
                    qcopy_nc(extraPosition, jointVector);
                    mothership_project_point_onto_surface(extraPosition, 0.0f);
                    FastVecSub(thirdPosition, extraPosition, state->unk_3E0);
                    FastVecScale(thirdPosition, thirdPosition, g_boss_part_third_position_scale);
                    FastVecAdd(localPosition, localPosition, thirdPosition);
                    FastVecAdd(jointVector, state->unk_3E0, localPosition);
                    mothership_project_point_onto_surface(jointVector, 0.0f);
                    qcopy((enemy + 0xc0) ,object->rot_rows);
                    qcopy((enemy + 0xd0) ,object->rot_rows[1]);
                    qcopy((enemy + 0xe0) ,object->rot_rows[2]);
                    qcopy((enemy + 0x10) ,jointVector);
                }
            }
            fast_dec_word_timer(&state->timer_598);
        }
    }
    goto state_default;
state10:
    if ((state->unk_60C) == -1)
        mothership_mark_held((char *)object);
    if (flag_set_first_pending(object))
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
    if ((state->height_offset) > g_boss_second_measure_limit) {
        int enable;
        int i;
        char **children;
        char **links;
        (state->timer_598) = 0;
        (state->unk_590) = 4;
        moby_set_state(object, 11, 1);
        enable = g_boss_part_enable_value;
        links = (char **)((char *)state + 0x358);
        children = (char **)((char *)state + 0x36c);
        for (i = 0; i < 5; ++i) {
            if (*children) {
                qcopy_nc(*children + 0xc0, *links + 0xc0);
                qcopy_nc(*children + 0xd0, *links + 0xd0);
                qcopy_nc(*children + 0xe0, *links + 0xe0);
                qcopy_nc(*children + 0x10, *links + 0x10);
                (*(unsigned short *)((*children) + 0x34)) &= 0xbff9;
                *(int *)(*children + 0x98) = *(int *)(*(char **)(*children + 0x24) + 0x10);
                if (enable)
                    (*(unsigned short *)((*children) + 0x34)) &= 0xffbe;
            }
            ++links;
            ++children;
        }
    }
    goto state_default;
state11:
    if (flag_set_first_pending(object))
        mothership_set_timer_value(g_boss_timer_base_value);
    if ((state->unk_60C) == -1)
        mothership_mark_held((char *)object);
    if ((state->unk_5D8) && !(state->timer_598) && !(state->unk_590)) {
        int i;
        char **children = (char **)((char *)state + 0x36c);
        for (i = 0; i < 5; ++i, ++children) {
            if (*children) {
                *(int *)(*children + 0x98) = 0;
                (*(unsigned short *)((*children) + 0x34)) |= 0x41;
            }
        }
        (*(int *)((u8 *)state + 0x608)) = g_boss_part_cooldown_frames;
        if (object->in_view && (state->unk_404)) {
            moby_set_state(object, 13, 2);
            g_boss_part_sound_voice = PlayMobySound(8, 4, (char *)object);
            g_boss_part_mode_flag = 0;
        } else {
            moby_set_state(object, 7, 1);
        }
    } else if ((state->unk_590) && !(state->timer_598)) {
        mothership_fire_gun_at_target((char *)object);
    }
    boss_drift_along_path((char *)object);
    goto state_default;
state13:
    mothership_mark_held((char *)object);
    if ((*(unsigned short *)((u8 *)object + 0x96)))
        moby_set_state(object, 14, 2);
    boss_drift_along_path((char *)object);
    goto state_default;
state14:
    mothership_mark_held((char *)object);
    if ((*(unsigned short *)((u8 *)object + 0x96)) >= 40)
        moby_set_state(object, 15, 2);
    boss_drift_along_path((char *)object);
    goto state_default;
state15:
    mothership_mark_held((char *)object);
    flag_set_first_pending(object);
    if ((*(unsigned short *)((u8 *)object + 0x96)) >= 40) {
        if (g_boss_part_sound_voice != -1) {
            snd_stop_voice(g_boss_part_sound_voice);
            g_boss_part_sound_voice = -1;
        }
        moby_set_state(object, 7, 1);
    }
    goto state_default;
state12:
    if (!(state->timer_598) && !(state->unk_590)) {
        moby_set_state(object, 16, 2);
        (*(int *)((u8 *)state + 0x608)) = g_boss_part_cooldown_frames;
    } else if ((state->unk_590) && !(state->timer_598)) {
        mothership_fire_gun_at_target((char *)object);
    }
    goto state_default;
state19:
    if (flag_set_first_pending(object)) {
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_c);
    } else if (g_boss_part_age_limit < (*(unsigned short *)((u8 *)object + 0x96))) {
        moby_set_state(object, 7, 0);
    }
    if ((state->height_offset) > g_mothership_height_thresholds[0])
        boss_drift_along_path((char *)object);
    goto state_default;
state5:
    if (flag_set_first_pending(object)) {
        (state->unk_400) = (char *)g_boss_target_pos_b;
        mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
    } else if (fast_vec_dist(state->unk_3E0, (char *)g_boss_target_pos_b) > 1.0f) {
        FollowWaypointPath((char *)object, (state->height_offset));
    } else {
        moby_set_state(object, 17, 2);
    }
    goto state_default;
state6:
    mothership_mark_held((char *)object);
    if (flag_set_first_pending(object)) {
        (state->unk_400) = (char *)g_boss_target_pos_a;
        mothership_relatch_first_measure((char *)object, &g_boss_first_measure_a);
        mothership_relatch_second_measure((char *)object, &g_boss_second_measure_a);
    } else if (fast_vec_dist(state->unk_3E0, (char *)g_boss_target_pos_a) > 1.0f) {
        FollowWaypointPath((char *)object, (state->height_offset));
    } else {
        moby_set_state(object, 16, 2);
    }
    goto state_default;
state16:
    if (flag_set_first_pending(object))
        mothership_relatch_second_measure((char *)object, &g_boss_surface_height);
    if (g_boss_arena_radius + g_boss_arena_radius * 0.6200000047683716f < (state->unk_5B8)) {
        mothership_release_effect_handles((char *)object);
        if (!(state->unk_5B0)) {
            fast_dec_word_timer((char *)state + 0x608);
            if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !(*(int *)((u8 *)state + 0x608))) {
                moby_set_state(object, 12, 2);
                (state->timer_598) = 0;
                (state->unk_590) = 4;
            }
        }
    } else if (!g_boss_player_seen_flag) {
        if (*(float *)(*(char **)((*(char **)((u8 *)state + 0x610)) + 0x68) + 0x20) < g_mothership_max_health ||
            (state->unk_5B8) < g_boss_arena_radius * 0.5f) {
            mothership_update_energy_barrier((char *)object);
            g_boss_player_seen_flag = 1;
        } else {
            fast_dec_word_timer((char *)state + 0x608);
            if (!(g_boss_half_time_frames / 2 < g_enemy_relocate_count[0]) && !(*(int *)((u8 *)state + 0x608))) {
                moby_set_state(object, 12, 2);
                (state->timer_598) = 0;
                (state->unk_590) = 4;
            }
        }
    } else {
        mothership_update_energy_barrier((char *)object);
    }
    goto state_default;
state20:
    mothership_release_effect_handles((char *)object);
    if (moby_dispatch_action_by_kind(object, (DispatchContext *)&state->reaction.fade.timer) & 1) {
        moby_set_state(object, 4, 0);
        g_hero.state.current = HERO_STATE_IDLE;
        cancel_hero_item_animation();
        release_moby_animation_slot((LvlSlotCtx *)(g_hero.moby), (struct LvlSlotNode **)&g_hero.vehicle_hp);
        g_hero.unk_187C = 0;
        hero_l22_set_move_state(HERO_STATE_IDLE, 1);
        g_charged_l23_blast_timer = 0;
        return;
    }
state_default:
    (*(int *)((u8 *)state + 0x5A8)) = 0;
    {
        int i;
        for (i = 0; i < 5; ++i) {
            char *child = (((StatePointer *)((char *)state + (0x36c + i * 4)))->value);
            if (child && !*(unsigned short *)(child + 0x7c))
                *(unsigned short *)(child + 0x7c) = 0x3ff;
        }
    }
    boss_update_effect_pools((char *)object);
    mothership_tick_timers((char *)object);
    {
        int i;
        LinkTable *links = (LinkTable *)((char *)state + 0x358);
        for (i = 0; i < 5; ++i) {
            if (links->entry[i]) {
                moby_copy_joint_transform_to_object(object, links->entry[i], i + 1, 0);
                (*(unsigned short *)((links->entry[i]) + 0x34)) &= 0xfff9;
                (*(unsigned short *)((links->entry[i]) + 0x34)) |= 0x4000;
            }
        }
    }
    if ((*(char **)((u8 *)state + 0x610))) {
        moby_copy_joint_transform_to_object(object, (*(char **)((u8 *)state + 0x610)), 0x22, 0);
        (*(unsigned short *)(((*(char **)((u8 *)state + 0x610))) + 0x34)) &= 0xfff9;
        (*(unsigned short *)(((*(char **)((u8 *)state + 0x610))) + 0x34)) |= 0x800;
        if ((state->unk_60C) == -1 && (object->state == 16 || object->state == 12))
            (*(unsigned short *)(((*(char **)((u8 *)state + 0x610))) + 0x34)) |= 0x4000;
        else
            (*(unsigned short *)(((*(char **)((u8 *)state + 0x610))) + 0x34)) &= 0xbfff;
    } else {
        (*(unsigned short *)(((u8 *)object) + 0x34)) |= 0x4000;
    }
    if ((*(char **)((u8 *)state + 0x614))) {
        moby_copy_joint_transform_to_object(object, (*(char **)((u8 *)state + 0x614)), 0x22, 0);
        (*(unsigned short *)(((*(char **)((u8 *)state + 0x614))) + 0x34)) &= 0xfff9;
        (*(unsigned short *)(((*(char **)((u8 *)state + 0x614))) + 0x34)) &= 0xbfff;
        (*(unsigned short *)(((*(char **)((u8 *)state + 0x614))) + 0x34)) |= 0x100;
    }
    mothership_update_shield_fade((char *)object);
    qcopy(localPosition ,g_player_target_point);
    UpdateAimTurn((char *)object, localPosition);
    mothership_fire_weapon((char *)object, localPosition);
    mothership_update_charged_blast((char *)object);
    if (!(*(char **)((u8 *)state + 0x40C)))
        (*(char **)((u8 *)state + 0x40C)) = effect_create_attached((char *)object, object->position);
    else
        moby_store_position_private((u8 *)(*(char **)((u8 *)state + 0x40C)), object->position);
    mothership_spring_second_measure((char *)object);
    if (g_boss_drift_active_flag != 0.0f)
        mothership_ease_value_to_target((char *)object);
    else
        mothership_clear_measure_flags((char *)object);
    if (player_slot_has_object((unsigned int)(g_hero.moby)) && g_boss_player_seen_flag &&
        (object->state == 16 || object->state == 12) && g_boss_arena_radius < (*(float *)((u8 *)state + 0x5BC))) {
        char *attachment = (char *)charged_shot_get_for_owner((int)(g_hero.moby)) + 0x10;
        height = gravity_get_center_distance(attachment) - g_mothership_surface_radius[0];
        distance = fast_vec_dist(attachment, (char *)g_boss_target_pos_a);
        if (distance < g_boss_arena_radius * 0.6f && height < g_boss_surface_height - 2.0f) {
            SpawnExplosion(attachment, 0, 15, 10, 15, 15, 15, 1, 2.0f, 20.0f, 0, 0, 0, 0);
            charged_shot_release((int)(g_hero.moby), 1);
        }
    }
    fast_dec_word_timer((char *)g_boss_camera_timer);
    if (g_boss_camera_timer[0])
        actuator_play_pattern(0x2b);
}
