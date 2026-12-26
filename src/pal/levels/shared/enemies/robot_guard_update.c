/* func_PAL_L12_003E6730, the PAL copy of func_L12_003E2460 (levels 12 and 17): the same C at 50 Hz.
 * Timers scale by ((x) * 5 + 2) / 6, per-frame rates by 6/5, and the speed values read from data go through
 * the float form of the same scale, written out where it happens.
 * The kill counter is read through two views of D_L12_001A79F0, as in the template.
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

extern void robot_guard_init_update_state_pal(void *);
extern void group_try_claim_attack_slot_pal(void *);
extern void group_release_attack_slot(void *);
extern void moby_init_state_byte_pal(void *);
extern void enemy_choose_nearest_visible_path_point(void *);
extern void enemy_move_along_path_keep_height_pal(void *);
extern int AdvanceAlongPath_pal(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_vec_dist(void *, void *);
extern int PlayMobySound(int, int, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void STUB_printf(char *, ...);
extern void SetDeathBits_pal(void *, int, int);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
/* Keeps state 21's transition from cross-jumping into state 23's call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeModeL12Patrol(void *, int, int) __asm__("func_002A7750");
extern void anim_start_blended_pal(void *, int, int, int);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern int FastDecTimer(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_transform_joint_point(void *, int, void *);
extern void transform_vector(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern float fast_arc_tan(float, float);
extern void StepAngleTowardTarget(void *, int, float, float);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float fast_subtract_rotations(float, float);
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_is_value_within_step_pal(void *, float);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, int, float);
extern void FastVecSub(void *, void *, void *);
extern u8 *blast_projectile_spawn_pal(void *, void *, void *, int, float);

/* Updates the robot guard enemy that walks a path (levels 12 and 17): it checks whether it is already destroyed, aims, shoots at the hero, takes hits and dies. */
void robot_guard_update_pal(Moby *obj) {
    RobotGuardVars *state = obj->pvars;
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
        u16 id = (u16)obj->uid;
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
        obj->collision = 0;
        obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (obj->behavior != ROBOT_GUARD_IS_ABSENT) {
        obj->flags = (obj->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        obj->collision = obj->pclass->collision;
    }
    robot_guard_init_update_state_pal(obj);
    distance = vec_distance_xy(state->target->position, obj->position);
    if (distance < 8.0f && !state->hit_kind) {
        state->hit_kind = ROBOT_GUARD_HIT_HERO_NEAR;
        state->hit_timer = 42;
    }
    if (state->hit_kind == ROBOT_GUARD_HIT_DEAD) {
        PlayMobySound(3, 0, obj);
        SpawnExplosion_pal(obj->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        if (state->saves_death) {
            u16 id = (u16)obj->uid;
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
        float oldAngle = obj->rot[2];
        qcopy(&pos, obj->position);
        damage = moby_dispatch_action_by_kind(obj, &state->reaction);
        if (state->move.velocity[2] >= g_robot_guard_time_limit * 0.020000001f) {
            STUB_printf(g_str_debug_robot_guard);
            state->move.velocity[2] = 0;
        }
        if (damage & 1) {
            PlayMobySound(3, 0, obj);
            SpawnExplosion_pal(obj->position, 1, 25, 20, 20, 20, 45, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            if (state->saves_death) {
                u16 id = (u16)obj->uid;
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
            SetDeathBits_pal(obj, 0, 3);
destroy:
            DeleteMoby(obj);
            return;
        }
        if (damage & 2)
            state->hit_kind = ROBOT_GUARD_HIT_OVER;
        qcopy(obj->position, &pos);
        obj->rot[2] = oldAngle;
    }
    switch (obj->behavior) {
    case ROBOT_GUARD_IS_CALM:
        if (state->sees_hero == 1 || state->hit_kind == ROBOT_GUARD_HIT_REACTS || state->hit_kind == ROBOT_GUARD_HIT_OVER) {
            state->goal_point = state->next_point = -1;
            if (!state->takes_turns) {
                moby_set_state(obj, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            } else {
                group_try_claim_attack_slot_pal(obj);
                if (obj->state != ROBOT_GUARD_CHARGES) {
                    moby_set_state(obj, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
                    state->wait_timer = 667;
                }
            }
        }
        break;
    case ROBOT_GUARD_IS_ABSENT:
        i = state->sees_hero;
        if (i == 1) {
            moby_set_state(obj, ROBOT_GUARD_FOLLOWS_ENTRY_PATH, ROBOT_GUARD_COMES);
            obj->in_view = i;
            obj->flags &= ~MOBY_HIDDEN;
        } else {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        break;
    case ROBOT_GUARD_LOSES_TURN:
        flag_set_second_pending(obj);
        if (obj->state == ROBOT_GUARD_RELOADS && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(obj, ROBOT_GUARD_STANDS_READY, -1);
            if (obj->next_seq != 3)
                anim_start_blended_pal(obj, 3, 0, 17);
        }
        if (FastDecTimer(&state->wait_timer)) {
            group_release_attack_slot(obj);
            moby_set_state(obj, ROBOT_GUARD_STANDS_READY, ROBOT_GUARD_WAITS_FOR_TURN);
            if (obj->next_seq != 3)
                anim_start_blended_pal(obj, 3, 0, 17);
        } else if (state->hit_kind == ROBOT_GUARD_HIT_REACTS && obj->state == ROBOT_GUARD_STANDS_READY) {
            moby_set_state(obj, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 125;
        }
        break;
    case ROBOT_GUARD_WAITS_FOR_TURN:
        if (flag_set_second_pending(obj))
            enemy_choose_nearest_visible_path_point(obj);
        if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->seq != 2 && obj->next_seq != 2)
            anim_start_blended_pal(obj, 2, 0, 17);
        group_try_claim_attack_slot_pal(obj);
        if (state->hit_kind == ROBOT_GUARD_HIT_REACTS) {
            moby_set_state(obj, ROBOT_GUARD_CHARGES, ROBOT_GUARD_FIGHTS);
            state->attack_turn_timer = 125;
        } else {
            if (state->sees_hero == 1 || state->hit_kind)
                state->alert_timer = 208;
            if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
                if (obj->next_seq != 0)
                    anim_start_blended_pal(obj, 0, 0, 17);
                moby_set_state(obj, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            }
        }
        break;
    case ROBOT_GUARD_FIGHTS:
        if (flag_set_second_pending(obj)) {
            float turn = g_robot_guard_turn_speed * 0.00040000002f;
            float speed = g_robot_guard_move_speed * 0.020000001f;
            state->move.max_speed = (g_robot_guard_state_value * 5.0f + 2.0f) / 6.0f;
            moby_set_controller_speed_limits(obj, turn, speed, 0.0025132746f, 0.25132746f);
            state->move.flags |= 0x10;
        }
        if (state->hit_kind == ROBOT_GUARD_HIT_HERO_NEAR) {
            if (obj->behavior != 15)
                moby_set_state(obj, obj->state, 6);
            flag_set_first_pending(obj);
        }
        if (state->takes_turns && FastDecTimer((u8 *)state + 0x29C) && state->hit_kind != ROBOT_GUARD_HIT_REACTS) {
            moby_init_state_byte_pal(obj);
            break;
        }
        moby_transform_joint_point(obj, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        if (obj->behavior != 15 && CollLine(&pos, state->aim.position, 2, obj, 0)) {
            moby_set_state(obj, obj->state, 6);
            flag_set_first_pending(obj);
        }
        if (state->sees_hero == 1 || state->hit_kind)
            state->alert_timer = 208;
        if (state->sees_hero == 0 && state->hit_kind == ROBOT_GUARD_NOT_HIT && FastDecTimer(&state->alert_timer)) {
            if (obj->next_seq != 0)
                anim_start_blended_pal(obj, 0, 0, 17);
            moby_set_state(obj, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            break;
        }
        {
            u8 *other = state->target;
            angle = fast_arc_tan(*(float *)(other + 0x10) - obj->position[0],
                                  *(float *)(other + 0x14) - obj->position[1]);
            StepAngleTowardTarget(&obj->rot[2], 0, angle, 0.12566373f);
        }
        break;
    case ROBOT_GUARD_GOES_TO_POINT: {
        u8 *path;
        int flags;
        float oldZ, ground, angle;
        if (flag_set_second_pending(obj)) {
            u8 *initialPath;
            float initialDistance;
            state->goal_point = -1;
            initialPath = g_path_zone_table[state->path];
            enemy_choose_nearest_visible_path_point(obj);
            initialDistance = fast_vec_dist(obj->position, initialPath + 0x10 + (state->path_point << 4));
            if (initialDistance > 0.5f)
                STUB_printf(g_str_debug_initial_distance, (double)initialDistance);
        }
        if (state->returns_to_path) {
            enemy_move_along_path_keep_height_pal(obj);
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
                            moby_set_state(obj, obj->state, 5);
                            flag_set_first_pending(obj);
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
            angle = fast_arc_tan(*(float *)(other + 0x10) - obj->position[0],
                                  *(float *)(other + 0x14) - obj->position[1]);
            StepAngleTowardTarget(&obj->rot[2], 0, angle, 7.2000003f);
        }
        oldZ = obj->position[2];
        state->move.velocity[2] = 0;
        flags = moby_l01_turn_toward_target_pal(obj, path + 0x10 + (state->next_point << 4));
        ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || obj->position[2] - ground > g_enemy_height_limit)
                obj->position[2] = oldZ;
            else if (obj->position[2] < state->min_height)
                obj->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(obj->position[2] - coll_probe_ground_height_below(obj->position, 0, 0.5f)), obj->uid);
        }
        if (obj->position[2] < *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - obj->position[2] > 0.8f) {
            obj->position[2] += g_robot_guard_climb_speed * 0.020000001f;
            if (obj->position[2] < ground)
                obj->position[2] = ground;
        }
        if (obj->position[2] > *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - obj->position[2] < -0.8f) {
            obj->position[2] -= g_robot_guard_climb_speed * 0.020000001f;
            if (obj->position[2] < ground)
                obj->position[2] = ground;
        }
        if (flags & 0x80) {
            if (state->goal_point == state->next_point) {
                state->path_point = state->next_point;
                state->next_point = -1;
                moby_set_state(obj, obj->state, 5);
                flag_set_first_pending(obj);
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
    switch (obj->state) {
    case ROBOT_GUARD_RESTS:
        if (flag_set_first_pending(obj)) {
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->move.max_speed = (g_robot_guard_state_value * 0.5f * 5.0f + 2.0f) / 6.0f;
            if (obj->next_seq != 0)
                anim_start_blended_pal(obj, 0, 0, 17);
            state->state_timer = 125;
        }
        if (FastDecTimer(&state->state_timer)) {
            if (obj->next_seq != 1)
                anim_start_blended_pal(obj, 1, 0, 17);
            moby_set_state(obj, ROBOT_GUARD_PATROLS, -1);
        }
        break;
    case ROBOT_GUARD_FOLLOWS_ENTRY_PATH:
        if (flag_set_first_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.012800001f, 0.64000005f, 0.12566373f, 0.12566373f);
            state->move.flags = (state->move.flags & ~0x10) | 1;
            state->entry_point = 1;
        }
        if (AdvanceAlongPath_pal(obj, g_path_zone_table[state->entry_path])) {
            moby_set_state(obj, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
            if (obj->next_seq != 0)
                anim_start_blended_pal(obj, 0, 0, 0);
            state->move.flags |= 0x10;
        }
        break;
    case ROBOT_GUARD_PATROLS: {
        u8 *path;
        int flags;
        float oldZ, ground, heightLimit;
        path = g_path_zone_table[state->path];
        if (flag_set_first_pending(obj)) {
            int nextIndex = state->path_point + 1;
            if (nextIndex == *(int *)path)
                state->next_point = 0;
            else
                state->next_point = nextIndex;
            enemy_choose_nearest_visible_path_point(obj);
        }
        if (state->returns_to_path)
            enemy_move_along_path_keep_height_pal(obj);
        oldZ = obj->position[2];
        state->move.velocity[2] = 0;
        flags = moby_l01_turn_toward_target_pal(obj, path + 0x10 + (state->next_point << 4));
        ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        if (flags & 0x20) {
            if (!state->move.ground_material || obj->position[2] - ground > g_enemy_height_limit)
                obj->position[2] = oldZ;
            else if (obj->position[2] < state->min_height)
                obj->position[2] = state->min_height;
            else
                STUB_printf(g_str_debug_ground_height, (double)(obj->position[2] - coll_probe_ground_height_below(obj->position, 0, 0.5f)), obj->uid);
            heightLimit = *(float *)(path + (state->next_point << 4) + 0x18) < oldZ ? *(float *)(path + (state->next_point << 4) + 0x18) : oldZ;
            if (obj->position[2] < heightLimit)
                obj->position[2] = heightLimit;
        }
        if (obj->position[2] < *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - obj->position[2] > 0.8f) {
            obj->position[2] += g_robot_guard_climb_speed * 0.020000001f;
            if (obj->position[2] < ground)
                obj->position[2] = ground;
        }
        if (obj->position[2] > *(float *)(path + (state->next_point << 4) + 0x18) &&
            *(float *)(path + (state->next_point << 4) + 0x18) - obj->position[2] < -0.8f) {
            obj->position[2] -= g_robot_guard_climb_speed * 0.020000001f;
            if (obj->position[2] < ground)
                obj->position[2] = ground;
        }
        if (flags & 0x80) {
            state->state_timer = 167;
            state->path_point = state->next_point;
            if (obj->next_seq != 0)
                anim_start_blended_pal(obj, 0, 0, 17);
            changeModeL12Patrol(obj, 5, -1);
        }
        break;
    }
    case ROBOT_GUARD_CHARGES:
        if (flag_set_first_pending(obj)) {
            state->state_timer = 33;
            if (obj->next_seq != 8)
                anim_start_blended_pal(obj, 8, 0, 17);
            moby_set_controller_speed_limits(obj, g_robot_guard_turn_speed * 5.0000002e-05f,
                          g_robot_guard_move_speed * 0.0025000002f,
                          0.12566373f, 0.12566373f);
            state->move.max_speed = (g_robot_guard_state_value * 0.25f * 5.0f + 2.0f) / 6.0f;
        }
        if (FastDecTimer((u8 *)state + 0x262) || (distance < 4.0f && state->state_timer < 17)) {
            float turn = g_robot_guard_turn_speed * 0.00040000002f;
            float speed = g_robot_guard_move_speed * 0.020000001f;
            state->move.max_speed = (g_robot_guard_state_value * 5.0f + 2.0f) / 6.0f;
            moby_set_controller_speed_limits(obj, turn, speed, 0.0025132746f, 0.25132746f);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 17);
            state->state_timer = 17;
            moby_set_state(obj, ROBOT_GUARD_SHOOTS, -1);
        } else {
            moby_transform_joint_point(obj, 2, matrix);
            transform_vector(&pos, g_robot_guard_effect_offset, matrix);
            goto smoke;
        }
        break;
    case ROBOT_GUARD_SHOOTS:
        if (flag_set_first_pending(obj))
            PlayMobySound(3, 0, obj);
        moby_transform_joint_point(obj, 2, matrix);
        transform_vector(&pos, g_robot_guard_effect_offset, matrix);
        angle = fast_arc_tan(state->aim.position[0] - obj->position[0],
                              state->aim.position[1] - obj->position[1]);
        if (math_fabs(fast_subtract_rotations(obj->rot[2], angle)) > 0.174532949924469f) {
            float speed = vec_distance_xy(&pos, obj->position);
            vec_scale_to_length(&velocity, obj->rot_rows, speed * 0.02f);
            velocity.z = (state->aim.position[2] - pos.z) * 0.02f;
        }
        if (!math_is_value_within_step_pal(obj, g_robot_guard_step_limit)) {
smoke:
            limit = math_random_float_range(g_robot_guard_size_min, g_robot_guard_size_max);
            i = math_random_int_below(g_robot_guard_effect_count);
            part_spawn_ground_effect(&pos, (int)((g_robot_guard_effect_type * 5.0f + 2.0f) / 6.0f), limit * 0.3f, limit,
                         g_robot_guard_effect_id, 0, i, g_zero_l12_vec, 0, 0.0f);
            break;
        }
        if (math_fabs(fast_subtract_rotations(obj->rot[2], angle)) > 0.174532949924469f) {
            vec_scale_to_length(&velocity, obj->rot_rows, 0.64000005f);
            velocity.z = (state->aim.position[2] - pos.z + g_robot_guard_height_offset) * 0.02f;
        } else {
            qcopy(&target, state->aim.position);
            target.z += g_robot_guard_height_offset;
            FastVecSub(&velocity, &target, &pos);
            vec_scale_to_length(&velocity, &velocity, 0.64000005f);
        }
        if (velocity.z > g_robot_guard_max_fall_speed * 0.020000001f)
            velocity.z = g_robot_guard_max_fall_speed * 0.020000001f;
        else if (velocity.z < -100.0f)
            velocity.z = -100.0f;
        blast_projectile_spawn_pal(obj, &velocity, &pos, 0, (float)state->info.damage);
        state->state_timer = 42;
        moby_set_state(obj, ROBOT_GUARD_RELOADS, -1);
        break;
    case ROBOT_GUARD_RELOADS:
        if (FastDecTimer(&state->state_timer))
            moby_set_state(obj, ROBOT_GUARD_CHARGES, -1);
        if (state->state_timer < 25 && obj->seq != 3 && obj->next_seq != 3)
            anim_start_blended_pal(obj, 3, 0, 17);
        if (vec_distance_xy(state->aim.position, obj->position) < 8.0f && state->state_timer < 29) {
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 17);
            moby_set_state(obj, ROBOT_GUARD_SHOOTS, -1);
        }
        break;
    case ROBOT_GUARD_SWITCHES_OFF:
        if (flag_set_first_pending(obj) && obj->next_seq != 9)
            anim_start_blended_pal(obj, 9, 0, 17);
        if (math_is_value_within_step_pal(obj, 12.5f))
            obj->anim_speed = 0;
        break;
    }
}
