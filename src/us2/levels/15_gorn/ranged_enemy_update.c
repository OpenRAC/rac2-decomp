#include "include_asm.h"

#include "common.h"
#include "pvars/ranged_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
struct L02NearObject;
struct L02GroupObject;
typedef struct { char pad[0x18]; char *hit; int count; } L02Collision;
extern L02Collision g_hit_l15_result;
extern char *g_path_l15_table[];
extern int g_gorn_challenge_count[] __attribute__((sda));
extern int linked_child_update(char *), moby_compute_aligned_direction(char *, void *);
extern void moby_update_glow_pulse_timers(char *), turret_l02_aim_at_hero(char *), moby_set_random_spread_velocity(char *, void *), linked_effect_update(char *);
extern void moby_delay_group_except_nearest(struct L02NearObject *), moby_randomize_group_timers(struct L02GroupObject *), moby_teleport_to_new_pose(char *, void *, void *);
extern u8 *moby_find_group_in_state_13(int);
extern void DeleteMoby(void *), moby_set_state(u8 *, int, int), anim_start_blended(char *, int, int, int), SetDeathBits_us2(char *, void *, int);
extern int flag_set_first_pending(u8 *), flag_set_second_pending(u8 *), math_random_int_below(int), math_random_int_range(int, int), FastDecTimer(short *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void part_queue_moby_for_glow(char *, int, void (*)(char *));
extern int moby_l01_turn_toward_target(char *, char *), moby_start_effect_from_entry(int, float), moby_move_to_target_temp_limits(void *, void *, int, float, float, float), moby_check_target_point_from_offset(char *, void *);
extern float fast_arc_tan(float, float), FastDiffRots(float, float), fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), math_fabs(float), FastVecDot(void *, void *), moby_get_anim_value(char *);
extern int CollLine(void *, void *, int, char *, void *), moby_is_in_special_class_range(char *), math_is_value_within_step_us2(char *, float), IsPointInCuboid(void *, int), path_follow_nodes(char *, char *), coll_check_object_inside_polygon(u8 *);
extern int coll_test_hit_at_bone(float, float, float, void *, void *, int, int, int, int);
extern void moby_transform_joint_point(char *, int, char *), FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float), FastVecScale(void *, void *, float);
extern void *part_spawn_trail_effect_moby(void *, void *, void *, float, float, float, int, int, int);

/* Ranged enemy on Gorn (USA v2.00): a state machine that idles, walks, aims at the hero and
   shoots, or bites up close, and can follow a path. */
void ranged_l15_enemy_update_us2(Moby *moby) {
    /* One frame area, two layouts: the aiming states and the case-21 hand-off. */
    union {
        struct { Vec4 muzzle, velocity, acceleration, transform[4]; } aim;
        struct { Vec4 frame[4], direction, origin; } relay;
    } work;
    char *state = moby->pvars, *path, *other;
    L02Collision *col;
    int flags;
    float angle, time, power;

    int choice, animation, collision, contact;
    if (linked_child_update(moby)) { DeleteMoby(moby); return; }
    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending((u8 *)moby)) moby_set_controller_speed_limits((u8 *)moby, 0.0011111111380159855f, 0.050000004f, 0.0034906589426100254f, 0.41887909173965454f);
        if (((RangedEnemyVars *)state)->aim.found == 1) {
            if (((RangedEnemyVars *)state)->was_called) { ((RangedEnemyVars *)state)->was_called = 0; moby_set_state((u8 *)moby, 8, 2); }
            else moby_set_state((u8 *)moby, 10, 2);
        } else if (((RangedEnemyVars *)state)->idle_frames) {
            moby_set_state((u8 *)moby, 3, 1); ((RangedEnemyVars *)state)->idle_frames = 0; ((RangedEnemyVars *)state)->call_delay = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (flag_set_second_pending((u8 *)moby)) moby_set_controller_speed_limits((u8 *)moby, 0.002222222276031971f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f);
        if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state((u8 *)moby, 10, 2);
        else if (!((RangedEnemyVars *)state)->call_delay) {
            if (vec_distance_xy(moby->position, (Vec4 *)g_hero.motion.pos) > 26) moby_set_state((u8 *)moby, 1, 0);
            else ((RangedEnemyVars *)state)->call_delay = 120;
        }
        break;
    case 2:
        if (flag_set_second_pending((u8 *)moby)) {
            moby_delay_group_except_nearest((struct L02NearObject *)moby);
            moby_set_controller_speed_limits((u8 *)moby, 0.002222222276031971f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f);
        }
        if (((RangedEnemyVars *)state)->aim.found != 1 && (moby->anim_flags & 2) && moby->state != 11) {
            if (fast_vec_dist(moby->position, ((RangedEnemyVars *)state)->target) > 4) moby_set_state((u8 *)moby, 6, -1);
            else {
                switch (math_random_int_below(4)) {
                case 0: moby_set_state((u8 *)moby, 3, 1); break;
                case 1: moby_set_state((u8 *)moby, 4, 1); break;
                case 2: moby_set_state((u8 *)moby, 5, 1); break;
                case 3: moby_set_state((u8 *)moby, 7, 1); break;
                }
            }
            ((RangedEnemyVars *)state)->call_delay = math_random_int_range(580, 600);
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(moby, &((RangedEnemyVars *)state)->reaction.fade.timer);
        if (flags & 1) {
            *(u16 *)(((RangedEnemyVars *)state)->attached_moby + 0x34) |= 0x41; *(u16 *)(((RangedEnemyVars *)state)->attached_moby + 0x34) &= 0xEFFF; *(int *)(((RangedEnemyVars *)state)->attached_moby + 0x98) = 0;
            SetDeathBits_us2(moby, 0, 3); part_queue_moby_for_glow(moby, 0, linked_effect_update); return;
        }
        if (flags & 2) {
            ((RangedEnemyVars *)state)->was_called = 0;
            if (((RangedEnemyVars *)state)->path_2 != -1) moby_set_state((u8 *)moby, 18, 4);
            else if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state((u8 *)moby, 10, 2);
            else { moby_set_state((u8 *)moby, 3, 1); ((RangedEnemyVars *)state)->call_delay = math_random_int_range(580, 600); }

        }
        break;
    case 4:
        if (flag_set_second_pending((u8 *)moby)) {
            moby_set_controller_speed_limits((u8 *)moby, 0.0033333334140479565f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f); ((RangedEnemyVars *)state)->move.arrive_distance = 0.25f;
        }
        break;
    }
    switch (moby->state) {
    case 1:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (!(moby->anim_flags & 2)) break;
        if (!math_random_int_below(4)) { moby_set_state((u8 *)moby, 5, -1); break; }
        else if (!((RangedEnemyVars *)state)->was_called) { moby_set_state((u8 *)moby, 2, -1); break; }
        break;
    case 2:
        if (flag_set_first_pending((u8 *)moby)) {
            if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 20); moby_set_random_spread_velocity(moby, &((RangedEnemyVars *)state)->goal_x);
        }
        if ((moby_l01_turn_toward_target(moby, &((RangedEnemyVars *)state)->goal_x) & 0x80) || moby->state_time >= 181 || ((RangedEnemyVars *)state)->move.blocked_frames >= 21) { moby_set_state((u8 *)moby, 5, -1); break; }
        break;
    case 3:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > 0.26179942f) { moby_set_state((u8 *)moby, 9, -1); break; }
        else if ((moby->anim_flags & 2) && math_random_int_below(2)) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state((u8 *)moby, 4, -1); break;
            case 1: moby_set_state((u8 *)moby, 5, -1); break;
            case 2: moby_set_state((u8 *)moby, 7, -1); break;
            }

        }
        break;
    case 4:
        if (flag_set_first_pending((u8 *)moby)) {
            animation = moby_compute_aligned_direction(moby, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (moby->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 10);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - moby->position[0], ((RangedEnemyVars *)state)->goal_y - moby->position[1]);
        if ((moby_move_to_target_temp_limits(moby, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || moby->state_time >= 121) { moby_set_state((u8 *)moby, 3, -1); break; }
        break;
    case 5:
        if (flag_set_first_pending((u8 *)moby)) {
            if (moby->behavior) { if (moby->behavior == 1 && moby->next_seq != math_random_int_below(2) + 3) anim_start_blended(moby, math_random_int_below(2) + 3, 0, 20); }
            else if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 20);
        }
        if (moby->anim_flags & 2) { if (moby->behavior) { if (moby->behavior == 1) { moby_set_state((u8 *)moby, 3, -1); break; } } else { moby_set_state((u8 *)moby, 1, -1); break; } }

        break;
    case 7:
        if (flag_set_first_pending((u8 *)moby)) { animation = math_random_int_below(2) ? 20 : 21; if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 15); }
        if (moby->anim_flags & 2) { moby_set_state((u8 *)moby, 3, -1); break; }
        break;
    case 6:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 6) anim_start_blended(moby, 6, 0, 15);
        if ((moby_l01_turn_toward_target(moby, ((RangedEnemyVars *)state)->target) & 0x80) || moby->state_time >= 241) { moby_set_state((u8 *)moby, 3, -1); break; }
        break;
    case 9:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 5) anim_start_blended(moby, 5, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry((int)moby, angle); turret_l02_aim_at_hero(moby);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < 0.087266475f) {
            switch (moby->behavior) {
            case 2: moby_set_state((u8 *)moby, 10, -1); break;
            case 1: moby_set_state((u8 *)moby, 3, -1); break;
            }

        }

        break;
    case 8:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 2) anim_start_blended(moby, 2, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry((int)moby, angle); turret_l02_aim_at_hero(moby); if (moby->anim_flags & 2) { moby_set_state((u8 *)moby, 10, -1); break; }
        break;
    case 10:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
        turret_l02_aim_at_hero(moby);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > 0.52359885f) { { moby_set_state((u8 *)moby, 9, -1); break; } break; }
        if (!((RangedEnemyVars *)state)->timer_378 && moby->state_time > 15) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
            contact = CollLine(&work.aim.muzzle, (Vec4 *)g_hero.motion.near_ground_point, 16, moby, 0);
            if (contact && g_hit_l15_result.hit && *(short *)(g_hit_l15_result.hit + 0xAA) == 0xC1B) { { moby_set_state((u8 *)moby, 13, -1); break; } break; }
            if (contact && (col = &g_hit_l15_result)->hit != g_hero.moby && !((RangedEnemyVars *)state)->timer_386) {
                if (!col->hit || (!moby_is_in_special_class_range(col->hit) && (!*(char **)(col->hit + 0x24) || *(short *)(*(char **)(col->hit + 0x24) + 0x46) != 22))) break;
            }
            { moby_set_state((u8 *)moby, 11, -1); break; }
        } else {
            if (vec_distance_xy(moby->position, (Vec4 *)g_hero.motion.pos) < 3 && math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 0.5f) { { moby_set_state((u8 *)moby, 14, -1); break; } break; }
            if ((moby->anim_flags & 2) && !math_random_int_below(2)) { moby_set_state((u8 *)moby, 13, -1); break; }
        }
        break;
    case 13:
        if (flag_set_first_pending((u8 *)moby)) {
            animation = moby_compute_aligned_direction(moby, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (moby->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 10);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - moby->position[0], ((RangedEnemyVars *)state)->goal_y - moby->position[1]);
        if ((moby_move_to_target_temp_limits(moby, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || moby->state_time > 120 || ((RangedEnemyVars *)state)->move.blocked_frames >= 21) { moby_set_state((u8 *)moby, 10, -1); break; }
        break;
    case 11:
        if (flag_set_first_pending((u8 *)moby)) {
            if (moby->next_seq != 10) anim_start_blended(moby, 10, 0, 10);
            ((RangedEnemyVars *)state)->timer_380 = math_random_int_range(3, 5); moby_randomize_group_timers((struct L02GroupObject *)moby);
            qcopy(((RangedEnemyVars *)state)->shot_target,((RangedEnemyVars *)state)->aim.position); ((RangedEnemyVars *)state)->shot_target[2] += 0.5f;
        }
        turret_l02_aim_at_hero(moby);
        if ((g_gorn_challenge_count[0] & 15) == (((int)moby >> 8) & 15))
 moby_randomize_group_timers((struct L02GroupObject *)moby);
        if (math_is_value_within_step_us2(moby, 5)) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
            FastVecSub(&work.aim.velocity, ((RangedEnemyVars *)state)->shot_target, &work.aim.muzzle); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 0.23333334922790527f);
            FastVecScale(&work.aim.acceleration, &work.aim.velocity, 0.25f);
            power = (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.damage;
            if (((RangedEnemyVars *)state)->timer_380 >= 2)
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.0055555556900799274f, 10, 30, 1);
            else
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.0055555556900799274f, 30, 80, 1);
            break;
        }
        if (!(moby->anim_flags & 2)) break;
        moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
        collision = CollLine(&work.aim.muzzle, (Vec4 *)g_hero.motion.near_ground_point, 0, moby, 0);
        if (FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_380) || (collision && g_hit_l15_result.hit != g_hero.moby)) {
            ((RangedEnemyVars *)state)->timer_378 += 15; { if (!math_random_int_below(3)) moby_set_state((u8 *)moby, 12, -1); else moby_set_state((u8 *)moby, 13, -1); break; }
        } else {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) > 0.52359885f) { moby_set_state((u8 *)moby, 9, -1); break; }
            else if (g_hero.state.control_mode == HERO_MODE_HURT && g_hero.damage_source_moby && g_hero.damage_source_moby->oclass == 0xB5A) { moby_set_state((u8 *)moby, 12, -1); break; }
        }
        break;
    case 14:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 13) anim_start_blended(moby, 13, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry((int)moby, angle); time = moby_get_anim_value(moby);
        if (time >= 11 && time < 12.5f) coll_test_hit_at_bone(0.6f, (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.attack_damage[0], 3.0f, moby, (void *)3, 1, 0, 1, 0);
        if (moby->anim_flags & 2) { moby_set_state((u8 *)moby, 15, -1); break; }
        break;
    case 15:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 11) anim_start_blended(moby, 11, 10, 10);
        turret_l02_aim_at_hero(moby); if (!(moby->anim_flags & 2)) break;
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > 0.52359885f) moby_set_state((u8 *)moby, 9, -1); else moby_set_state((u8 *)moby, 11, -1);
        break;
    case 12:
        if (flag_set_first_pending((u8 *)moby)) {
            if (g_hero.state.control_mode == HERO_MODE_HURT) { if (moby->next_seq != 12) anim_start_blended(moby, 12, 0, 20); }
            else if (moby->next_seq != 11) anim_start_blended(moby, 11, 0, 20);
        }

        turret_l02_aim_at_hero(moby); if (moby->anim_flags & 2) { moby_set_state((u8 *)moby, 10, -1); break; }
        break;
    case 16:
        if (!(((RangedEnemyVars *)state)->info.health > 0)) {

            if (flag_set_first_pending((u8 *)moby)) { ((RangedEnemyVars *)state)->timer_378 = math_random_int_range(10, 15); ((RangedEnemyVars *)state)->can_attack = math_random_int_below(3) == 0; }
            if (((RangedEnemyVars *)state)->can_attack && FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_378)) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, (char *)work.aim.transform);
                vec_scale_to_length(&work.aim.muzzle, work.aim.transform, 0.23333334922790527f);
                FastVecSub(&work.aim.velocity, g_hero.motion.body_center, &work.aim.transform[3]); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 1);
                if (FastVecDot(&work.aim.velocity, work.aim.transform) < 0.2f) {
                part_spawn_trail_effect_moby(&work.aim.transform[3], &work.aim.muzzle, &work.aim.muzzle, 1.0f, 0.0f, 1.0f, 30, 80, 1);
                    ((RangedEnemyVars *)state)->timer_378 = math_random_int_range(15, 30);
                }
            }
        }
        break;
    case 17:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (IsPointInCuboid((Vec4 *)&g_hero.motion, ((RangedEnemyVars *)state)->cuboid_index_324) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state((u8 *)moby, 18, -1); break; }
        break;
    case 18:
        path = g_path_l15_table[((RangedEnemyVars *)state)->path_2];
        if (flag_set_first_pending((u8 *)moby)) { if (moby->next_seq != 6) anim_start_blended(moby, 6, 0, 20); coll_check_object_inside_polygon((u8 *)moby); }
        if (!(vec_distance_xy(moby->position, path + *(int *)path * 16) < ((RangedEnemyVars *)state)->move.arrive_distance) && !path_follow_nodes(moby, path)) break;

        if (moby->next_seq != 2) {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle > 0.3490659f ? 1.0f : 0.0f) != 0 && moby->next_seq != 2) anim_start_blended(moby, 2, 5, 10);
        }
        moby_check_target_point_from_offset(moby, ((RangedEnemyVars *)state)->aim.position);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < 0.087266475f && (moby->next_seq != 2 || (moby->anim_flags & 2))) {
            ((RangedEnemyVars *)state)->path_2 = -1; qcopy(((RangedEnemyVars *)state)->target,moby->position);
            if (((RangedEnemyVars *)state)->group != -1) moby_set_state((u8 *)moby, 19, 4); else moby_set_state((u8 *)moby, 1, 0);

        }
        break;
    case 22:
        if (flag_set_first_pending((u8 *)moby)) { if (moby->next_seq != 6) anim_start_blended(moby, 6, 0, 20); coll_check_object_inside_polygon((u8 *)moby); }
        if (moby_l01_turn_toward_target(moby, ((RangedEnemyVars *)state)->target) & 0x80) { moby_set_state((u8 *)moby, 1, 0); qcopy(((RangedEnemyVars *)state)->target,moby->position); }
        break;
    case 19:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (((RangedEnemyVars *)state)->cuboid_index_32C == -1 || IsPointInCuboid((Vec4 *)&g_hero.motion, ((RangedEnemyVars *)state)->cuboid_index_32C) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state((u8 *)moby, 20, -1); break; }
        break;
    case 20:
        if (flag_set_first_pending((u8 *)moby)) {
            if (moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
            if (((RangedEnemyVars *)state)->side_step == 0) ((RangedEnemyVars *)state)->side_step = math_random_int_below(2) ? 0.3490659f : -0.3490659f;
            else ((RangedEnemyVars *)state)->side_step = -((RangedEnemyVars *)state)->side_step;
        }
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (moby->state_time < 11) break;
        if (moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) moby_set_state((u8 *)moby, 21, -1); else moby_set_state((u8 *)moby, 3, 1);
        break;
    case 21:
        if (flag_set_first_pending((u8 *)moby) && moby->next_seq != 10) anim_start_blended(moby, 10, 0, 10);
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (math_is_value_within_step_us2(moby, 5)) {
            if ((other = (char *)moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) != 0) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, (char *)work.relay.frame);
                vec_scale_to_length(&work.relay.direction, work.relay.frame, 0.23333334922790527f);
                {
                    VecQuad q = *(VecQuad *)&work.relay.frame[3];
                    *(VecQuad *)&work.relay.origin = q;
                }
                moby_teleport_to_new_pose(other, &work.relay.origin, &work.relay.direction);
            }
        } else if (moby->anim_flags & 2) moby_set_state((u8 *)moby, 20, -1);

        break;
    }
    moby_update_glow_pulse_timers(moby);
}
