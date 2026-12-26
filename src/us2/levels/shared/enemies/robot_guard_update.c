/* func_US2_L12_003E3838, the USA v2.00 copy of func_L12_003E2460: the same C, where rename func_002A6C58 becomes func_US2_002A7AA8; rename func_002AEB60 becomes func_US2_002AF9C8. */
/* func_US2_L12_003E3838: update of a path-following enemy (levels 12 and 17).
 * Own unit for its -G8 data, -ffast-math and jump tables.
 * The kill counter is read through two views of D_L12_001A79F0: the $gp view, and an incomplete
 * array whose unknown size gives the even arm its absolute lui/lw.
 */
#include "common.h"
#include "structs/moby.h"
#include "pvars/robot_guard.h"

typedef struct { float x, y, z, w; } L12Vector __attribute__((aligned(16)));


extern struct { u8 pad[0x464]; u8 flags[0]; } g_object_flags;
extern int D_L12_001A79F0_GP SDATA(D_L12_001A79F0);
extern u8 g_robot_guard_entry_flags[];
extern int g_hero_l12_control_mode[3] __attribute__((sda));
extern int g_robot_kill_counter[] __attribute__((sda));
extern u8 *g_path_zone_table[];
extern u8 g_robot_guard_effect_offset[8] __attribute__((sda));
extern float g_robot_guard_turn_speed __attribute__((sda));
extern float g_robot_guard_move_speed __attribute__((sda));
extern float g_robot_guard_state_value __attribute__((sda));
extern float g_robot_guard_time_limit __attribute__((sda));
extern float g_robot_guard_max_fall_speed __attribute__((sda));
extern float g_enemy_height_limit __attribute__((sda));
extern float g_robot_guard_height_offset __attribute__((sda));
extern float g_robot_guard_step_limit __attribute__((sda));
extern float g_robot_guard_climb_speed __attribute__((sda));
extern int g_robot_guard_effect_id __attribute__((sda));
extern float g_robot_guard_size_min __attribute__((sda));
extern float g_robot_guard_size_max __attribute__((sda));
extern float g_robot_guard_effect_type __attribute__((sda));
extern int g_robot_guard_effect_count __attribute__((sda));
extern char g_str_debug_ground_height[], g_str_debug_robot_guard[], g_str_debug_initial_distance[];
extern u8 g_zero_l12_vec[] __attribute__((sda));

extern void robot_guard_init_update_state(void *);
extern void group_try_claim_attack_slot(void *);
extern void group_release_attack_slot(void *);
extern void moby_init_state_byte(void *);
extern void enemy_choose_nearest_visible_path_point(void *);
extern void enemy_move_along_path_keep_height(void *);
extern int AdvanceAlongPath(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern int PlayMobySound(int, int, void *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void STUB_printf(char *, ...);
extern void SetDeathBits_us2(void *, int, int);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
/* Keeps state 21's transition from cross-jumping into state 23's call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeModeL12Patrol(void *, int, int) __asm__("func_002A7750");
extern void anim_start_blended(void *, int, int, int);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern int FastDecTimer(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_transform_joint_point(void *, int, void *);
extern void transform_vector(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern float fast_arc_tan(float, float);
extern void StepAngleTowardTarget(void *, int, float, float);
extern int moby_l01_turn_toward_target(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float fast_subtract_rotations(float, float);
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_is_value_within_step_us2(void *, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, int, float);
extern void FastVecSub(void *, void *, void *);
extern u8 *blast_projectile_spawn(void *, void *, void *, int, float);

/* Updates a path-following robot guard (levels 12 and 17): patrols, spots the hero, attacks and explodes when destroyed (v2.00 copy). */
void robot_guard_update_us2(Moby *moby) {
    RobotGuardVars *state = moby->pvars;
    L12Vector pos;
    u8 matrix[64] __attribute__((aligned(16)));
    L12Vector velocity;
    L12Vector target;
    float distance;
    float angle;
    float limit;
    int i, next;
    int forward, backward;

    if (state->saves_death) {
        u16 id = (u16)moby->uid;
        int value;
        if (g_object_flags.flags[(s16)id])
            goto destroy;
        value = g_robot_guard_entry_flags[((s16)id >> 1) + (D_L12_001A79F0_GP << 10)];
        if (id & 1)
            value = (value >> 4) & 7;
        else
            value &= 7;
        if (value)
            goto destroy;
    }
    if (g_hero_l12_control_mode[0] == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (moby->behavior != ROBOT_GUARD_IS_ABSENT) {
        moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        moby->collision = moby->pclass->collision;
    }
    robot_guard_init_update_state(moby);
    distance = vec_distance_xy(state->target->position, moby->position);
    if (distance < 8.0f && !state->hit_kind) {
        state->hit_kind = ROBOT_GUARD_HIT_HERO_NEAR;
        state->hit_timer = 50;
    }
    if (state->hit_kind == ROBOT_GUARD_HIT_DEAD) {
        PlayMobySound(3, 0, moby);
        SpawnExplosion(moby->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        if (state->saves_death) {
            u16 id = (u16)moby->uid;
            if (id & 1) {
                if (((g_robot_guard_entry_flags[((s16)id >> 1) + (D_L12_001A79F0_GP << 10)] >> 4) & 7) != 7)
                    g_robot_guard_entry_flags[((s16)id >> 1) + (D_L12_001A79F0_GP << 10)] += 0x10;
            } else {
                if ((g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter[0] << 10)] & 7) != 7)
                    g_robot_guard_entry_flags[((s16)id >> 1) + (g_robot_kill_counter[0] << 10)]++;
            }
        }
        goto deathFinish;
    } else if (state->hit_kind == ROBOT_GUARD_HIT_REACTS || state->hit_kind == ROBOT_GUARD_HIT_DEAD) {
        int damage;
        float oldAngle = moby->rot[2];
        qcopy(&pos, moby->position);
        damage = moby_dispatch_action_by_kind(moby, &state->reaction);
        if (state->move.velocity[2] >= g_robot_guard_time_limit * 0.01666666753590107f) {
            STUB_printf(g_str_debug_robot_guard);
            state->move.velocity[2] = 0;
        }
        if (damage & 1) {
            PlayMobySound(3, 0, moby);
            SpawnExplosion(moby->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            if (state->saves_death) {
                u16 id = (u16)moby->uid;
                if (id & 1) {
                    u8 *entry = g_robot_guard_entry_flags + (((s16)id >> 1) + (D_L12_001A79F0_GP << 10));
                    if (((*entry >> 4) & 7) != 7)
                        *entry += 0x10;
                } else {
                    u8 *entry = g_robot_guard_entry_flags + (((s16)id >> 1) + (g_robot_kill_counter[0] << 10));
                    if ((*entry & 7) != 7)
                        ++*entry;
                }
            }
deathFinish:
            SetDeathBits_us2(moby, 0, 3);
destroy:
            DeleteMoby(moby);
            return;
        }
        if (damage & 2)
            state->hit_kind = ROBOT_GUARD_HIT_OVER;
        qcopy(moby->position, &pos);
        moby->rot[2] = oldAngle;
    }
    switch (moby->behavior) {
    case ROBOT_GUARD_IS_CALM:
        if (state->sees_hero == 1 || state->hit_kind == ROBOT_GUARD_HIT_REACTS || state->hit_kind == ROBOT_GUARD_HIT_OVER) {
            state->goal_point = state->next_point = -1;
            if (!state->takes_turns) {
                moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            } else {
                group_try_claim_attack_slot(moby);
                if (moby->state != ROBOT_GUARD_CHARGES) {
                    moby_set_state(moby, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
                    state->wait_timer = 800;
                }
            }
        }
        break;
    case ROBOT_GUARD_IS_ABSENT:
        i = state->sees_hero;
        if (i == 1) {
            moby_set_state(moby, ROBOT_GUARD_FOLLOWS_ENTRY_PATH, ROBOT_GUARD_COMES);
            moby->in_view = i;
            moby->flags &= ~MOBY_HIDDEN;
        } else {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        break;
    case ROBOT_GUARD_LOSES_TURN:
        flag_set_second_pending(moby);
        if (moby->state == ROBOT_GUARD_RELOADS && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(moby, ROBOT_GUARD_STANDS_READY, -1);
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 20);
        }
        if (FastDecTimer(&state->wait_timer)) {
            group_release_attack_slot(moby);
            moby_set_state(moby, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 20);
        } else if (state->hit_kind == ROBOT_GUARD_HIT_REACTS && moby->state == ROBOT_GUARD_STANDS_READY) {
            moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 150;
        }
        break;
    case ROBOT_GUARD_WAITS_FOR_TURN:
        if (flag_set_second_pending(moby))
            enemy_choose_nearest_visible_path_point(moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->seq != 2 && moby->next_seq != 2)
            anim_start_blended(moby, 2, 0, 20);
        group_try_claim_attack_slot(moby);
        if (state->hit_kind == ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(moby, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 150;
        } else {
            if (state->sees_hero == 1 || state->hit_kind)
                state->alert_timer = 250;
            if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
                if (moby->next_seq != 0)
                    anim_start_blended(moby, 0, 0, 20);
                moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            }
        }
        break;
    case ROBOT_GUARD_FIGHTS:
        if (flag_set_second_pending(moby)) {
            float turn = g_robot_guard_turn_speed * 0.00027777778450399637f;
            float speed = g_robot_guard_move_speed * 0.01666666753590107f;
            state->move.max_speed = g_robot_guard_state_value;
            moby_set_controller_speed_limits(moby, turn, speed, 0.0017453294713050127f, 0.20943954586982727f);
            state->move.flags |= 0x10;
        }
        if (state->hit_kind == ROBOT_GUARD_HIT_HERO_NEAR) {
            if (moby->behavior != 15)
                moby_set_state(moby, moby->state, 6);
            flag_set_first_pending(moby);
        }
        if (state->takes_turns && FastDecTimer((u8 *)state + 0x29C) && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_init_state_byte(moby);
            break;
        }
        moby_transform_joint_point(moby, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        if (moby->behavior != 15 && CollLine(&pos, state->aim.position, 2, moby, 0)) {
            moby_set_state(moby, moby->state, 6);
            flag_set_first_pending(moby);
        }
        if (state->sees_hero == 1 || state->hit_kind)
            state->alert_timer = 250;
        if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
            if (moby->next_seq != 0)
                anim_start_blended(moby, 0, 0, 20);
            moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            break;
        }
        {
            u8 *other = state->target;
            angle = fast_arc_tan(*(float *)(other + 0x10) - moby->position[0],
                                  *(float *)(other + 0x14) - moby->position[1]);
            StepAngleTowardTarget(&moby->rot[2], 0, angle, 0.10471977293491364f);
        }
        break;
    case ROBOT_GUARD_GOES_TO_POINT: {
        u8 *path;
        int flags;
        float oldZ, ground, angle;
        if (flag_set_second_pending(moby)) {
            u8 *initialPath;
            float initialDistance;
            state->goal_point = -1;
            initialPath = g_path_zone_table[state->path];
            enemy_choose_nearest_visible_path_point(moby);
            initialDistance = fast_vec_dist(moby->position, initialPath + 0x10 + (state->path_point << 4));
            if (initialDistance > 0.5f)
                STUB_printf(g_str_debug_initial_distance, (double)initialDistance);
        }
        if (state->returns_to_path) {
            enemy_move_along_path_keep_height(moby);
            break;
        }
        path = g_path_zone_table[state->path];
        if (*(long long *)&state->next_point == -1) {
            state->next_point = -1;
            i = state->path_point - 1;
            next = state->path_point + 1;
            if (i < 0)
                i = *(int *)path - 1;
            if (next == *(int *)path)
                next = 0;
            if (i >= 0 && !CollLine(path + 0x10 + i * 16, state->aim.position, 2, 0, 0))
                state->goal_point = i;
            if (state->goal_point == -1) {
                if (next < *(int *)path && !CollLine(path + 0x10 + next * 16, state->aim.position, 2, 0, 0))
                    state->goal_point = next;
                if (state->goal_point == -1) {
                    int j;
                    for (j = i - 1; j >= 0; j--) {
                        if (!CollLine(path + 0x10 + j * 16, state->aim.position, 2, 0, 0)) {
                            state->goal_point = j;
                            break;
                        }
                    }
                    if (state->goal_point == -1) {
                        for (i = next + 1; i < *(int *)path; i++) {
                            if (!CollLine(path + 0x10 + i * 16, state->aim.position, 2, 0, 0)) {
                                state->goal_point = i;
                                break;
                            }
                        }
                        if (state->goal_point == -1) {
                            moby_set_state(moby, moby->state, 5);
                            flag_set_first_pending(moby);
                            break;
                        }
                    }
                }
            }
            forward = state->goal_point - state->path_point;
            if (forward < 0)
                { int t = forward - 1; forward = t + *(int *)path; }
            backward = state->path_point - state->goal_point;
            if (backward < 0)
                { int t = backward - 1; backward = t + *(int *)path; }
            state->next_point = forward < backward ? state->path_point + 1 : state->path_point - 1;
            if (state->next_point < 0)
                state->next_point = *(int *)path - 1;
            if (state->next_point == *(int *)path)
                state->next_point = 0;
        }
        {
            u8 *other = state->target;
            angle = fast_arc_tan(*(float *)(other + 0x10) - moby->position[0],
                                  *(float *)(other + 0x14) - moby->position[1]);
            StepAngleTowardTarget(&moby->rot[2], 0, angle, 6.000000476837158f);
        }
        oldZ = moby->position[2];
        state->move.velocity[2] = 0;
        flags = moby_l01_turn_toward_target(moby, path + 0x10 + (state->next_point << 4));
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || moby->position[2] - ground > g_enemy_height_limit)
                moby->position[2] = oldZ;
            else if (moby->position[2] < state->min_height)
                moby->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(moby->position[2] - coll_probe_ground_height_below(moby->position, 0, 0.5f)), moby->uid);
        }
        if (moby->position[2] < *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - moby->position[2] > 0.8f) {
            moby->position[2] += g_robot_guard_climb_speed * 0.01666666753590107f;
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (moby->position[2] > *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - moby->position[2] < -0.8f) {
            moby->position[2] -= g_robot_guard_climb_speed * 0.01666666753590107f;
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (flags & 0x80) {
            if (state->goal_point == state->next_point) {
                state->path_point = state->next_point;
                state->next_point = -1;
                moby_set_state(moby, moby->state, 5);
                flag_set_first_pending(moby);
            } else {
                forward = state->goal_point - state->next_point;
                state->path_point = state->next_point;
                if (forward < 0)
                    { int t = forward - 1; forward = t + *(int *)path; }
                backward = state->next_point - state->goal_point;
                if (backward < 0)
                    { int t = backward - 1; backward = t + *(int *)path; }
                state->next_point = forward < backward ? state->next_point + 1 : state->next_point - 1;
                if (state->next_point < 0)
                    state->next_point = *(int *)path - 1;
                if (state->next_point == *(int *)path)
                    state->next_point = 0;
            }
        }
        break;
    }
    }
    switch (moby->state) {
    case ROBOT_GUARD_RESTS:
        if (flag_set_first_pending(moby)) {
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->move.max_speed = g_robot_guard_state_value * 0.5f;
            if (moby->next_seq != 0)
                anim_start_blended(moby, 0, 0, 20);
            state->state_timer = 150;
        }
        if (FastDecTimer(&state->state_timer)) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 20);
            moby_set_state(moby, ROBOT_GUARD_PATROLS, -1);
        }
        break;
    case ROBOT_GUARD_FOLLOWS_ENTRY_PATH:
        if (flag_set_first_pending(moby)) {
            moby_set_controller_speed_limits(moby, 0.008888889104127884f, 0.5333333611488342f, 0.10471977293491364f, 0.10471977293491364f);
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->entry_point = 1;
        }
        if (AdvanceAlongPath(moby, g_path_zone_table[state->entry_path])) {
            moby_set_state(moby, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            if (moby->next_seq != 0)
                anim_start_blended(moby, 0, 0, 0);
            state->move.flags |= 0x10;
        }
        break;
    case ROBOT_GUARD_PATROLS: {
        u8 *path;
        int flags;
        float oldZ, ground, heightLimit;
        path = g_path_zone_table[state->path];
        if (flag_set_first_pending(moby)) {
            int nextIndex = state->path_point + 1;
            if (nextIndex == *(int *)path)
                state->next_point = 0;
            else
                state->next_point = nextIndex;
            enemy_choose_nearest_visible_path_point(moby);
        }
        if (state->returns_to_path)
            enemy_move_along_path_keep_height(moby);
        oldZ = moby->position[2];
        state->move.velocity[2] = 0;
        flags = moby_l01_turn_toward_target(moby, path + 0x10 + (state->next_point << 4));
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || moby->position[2] - ground > g_enemy_height_limit)
                moby->position[2] = oldZ;
            else if (moby->position[2] < state->min_height)
                moby->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(moby->position[2] - coll_probe_ground_height_below(moby->position, 0, 0.5f)), moby->uid);
            heightLimit = *(float *)(path + (state->next_point << 4) + 0x18) < oldZ ? *(float *)(path + (state->next_point << 4) + 0x18) : oldZ;
            if (moby->position[2] < heightLimit)
                moby->position[2] = heightLimit;
        }
        if (moby->position[2] < *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - moby->position[2] > 0.8f) {
            moby->position[2] += g_robot_guard_climb_speed * 0.01666666753590107f;
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (moby->position[2] > *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - moby->position[2] < -0.8f) {
            moby->position[2] -= g_robot_guard_climb_speed * 0.01666666753590107f;
            if (moby->position[2] < ground)
                moby->position[2] = ground;
        }
        if (flags & 0x80) {
            state->state_timer = 200;
            state->path_point = state->next_point;
            if (moby->next_seq != 0)
                anim_start_blended(moby, 0, 0, 20);
            changeModeL12Patrol(moby, 5, -1);
        }
        break;
    }
    case ROBOT_GUARD_CHARGES:
        if (flag_set_first_pending(moby)) {
            state->state_timer = 40;
            if (moby->next_seq != 8)
                anim_start_blended(moby, 8, 0, 20);
            moby_set_controller_speed_limits(moby, g_robot_guard_turn_speed * 0.000034722223062999546f,
                          g_robot_guard_move_speed * 0.0020833334419876337f,
                          0.10471977293491364f, 0.10471977293491364f);
            state->move.max_speed = g_robot_guard_state_value * 0.25f;
        }
        if (FastDecTimer((u8 *)state + 0x262) || (distance < 4.0f && state->state_timer < 20)) {
            float turn = g_robot_guard_turn_speed * 0.00027777778450399637f;
            float speed = g_robot_guard_move_speed * 0.01666666753590107f;
            state->move.max_speed = g_robot_guard_state_value;
            moby_set_controller_speed_limits(moby, turn, speed, 0.0017453294713050127f, 0.20943954586982727f);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 20);
            state->state_timer = 20;
            moby_set_state(moby, ROBOT_GUARD_SHOOTS, -1);
        } else {
            moby_transform_joint_point(moby, 2, matrix);
            transform_vector(&pos, g_robot_guard_effect_offset, matrix);
            goto smoke;
        }
        break;
    case ROBOT_GUARD_SHOOTS:
        if (flag_set_first_pending(moby))
            PlayMobySound(3, 0, moby);
        moby_transform_joint_point(moby, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        angle = fast_arc_tan(state->aim.position[0] - moby->position[0],
                              state->aim.position[1] - moby->position[1]);
        if (math_fabs(fast_subtract_rotations(moby->rot[2], angle)) > 0.174532949924469f) {
            float speed = vec_distance_xy(&pos, moby->position);
            vec_scale_to_length(&velocity, moby->rot_rows, speed * 0.01666666753590107f);
            velocity.z = (state->aim.position[2] - pos.z) * 0.01666666753590107f;
        }
        if (!math_is_value_within_step_us2(moby, g_robot_guard_step_limit)) {
smoke:
            limit = math_random_float_range(g_robot_guard_size_min, g_robot_guard_size_max);
            i = math_random_int_below(g_robot_guard_effect_count);
            part_spawn_ground_effect(&pos, (int)g_robot_guard_effect_type, limit * 0.3f, limit,
                         g_robot_guard_effect_id, 0, i, g_zero_l12_vec, 0, 0.0f);
            break;
        }
        if (math_fabs(fast_subtract_rotations(moby->rot[2], angle)) > 0.174532949924469f) {
            vec_scale_to_length(&velocity, moby->rot_rows, 0.5333333611488342f);
            velocity.z = (state->aim.position[2] - pos.z + g_robot_guard_height_offset) * 0.01666666753590107f;
        } else {
            qcopy(&target, state->aim.position);
            target.z += g_robot_guard_height_offset;
            FastVecSub(&velocity, &target, &pos);
            vec_scale_to_length(&velocity, &velocity, 0.5333333611488342f);
        }
        if (velocity.z > g_robot_guard_max_fall_speed * 0.01666666753590107f)
            velocity.z = g_robot_guard_max_fall_speed * 0.01666666753590107f;
        else if (velocity.z < -100.0f)
            velocity.z = -100.0f;
        blast_projectile_spawn(moby, &velocity, &pos, 0, (float)state->info.damage);
        state->state_timer = 50;
        moby_set_state(moby, ROBOT_GUARD_RELOADS, -1);
        break;
    case ROBOT_GUARD_RELOADS:
        if (FastDecTimer(&state->state_timer))
            moby_set_state(moby, ROBOT_GUARD_CHARGES, -1);
        if (state->state_timer < 30 && moby->seq != 3 && moby->next_seq != 3)
            anim_start_blended(moby, 3, 0, 20);
        if (vec_distance_xy(state->aim.position, moby->position) < 8.0f && state->state_timer < 35) {
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 20);
            moby_set_state(moby, ROBOT_GUARD_SHOOTS, -1);
        }
        break;
    case ROBOT_GUARD_SWITCHES_OFF:
        if (flag_set_first_pending(moby) && moby->next_seq != 9)
            anim_start_blended(moby, 9, 0, 20);
        if (math_is_value_within_step_us2(moby, 12.5f))
            moby->anim_speed = 0;
        break;
    }
}
