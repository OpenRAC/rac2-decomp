#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/collision.h"

#include "pvars/ranged_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

struct L02NearObject;
struct L02GroupObject;
extern CollisionHit g_collision_hit_l15;
extern LevelPath *g_paths_l15[];
extern int g_level_frame_count_l15[] __attribute__((sda));
extern int linked_child_update(char *), moby_compute_aligned_direction(char *, void *);
extern void moby_update_glow_pulse_timers(char *), turret_aim_at_hero_l02(char *), moby_set_random_spread_velocity(char *, void *), linked_effect_update(char *);
extern void moby_delay_group_except_nearest(struct L02NearObject *), moby_randomize_group_timers(struct L02GroupObject *);
extern void SetDeathBits_us2(char *, void *, int);
extern int math_is_value_within_step_us2(char *, float);
extern int coll_test_hit_at_bone(float, float, float, void *, void *, int, int, int, int);

/* Ranged enemy on Gorn (USA v2.00): a state machine that idles, walks, aims at the hero and
   shoots, or bites up close, and can follow a path. */
void ranged_enemy_update_l15_us2(Moby *moby) {
    /* One frame area, two layouts: the aiming states and the case-21 hand-off. */
    union {
        struct { Vec4 muzzle, velocity, acceleration, transform[4]; } aim;
        struct { Vec4 frame[4], direction, origin; } relay;
    } work;
    char *state = moby->pvars;
    LevelPath *path;
    char *other;
    CollisionHit *col;
    int flags;
    float angle, time, power;

    int choice, animation, collision, contact;
    if (linked_child_update(moby)) { DeleteMoby(moby); return; }
    switch (moby->behavior) {
    case BRUTE_IS_CALM:
        if (flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby, PER_SEC_SQ(4), PER_SEC(3), DEG(0.2f), PER_SEC(DEG(1440)));
        if (((RangedEnemyVars *)state)->aim.found == 1) {
            if (((RangedEnemyVars *)state)->was_called) { ((RangedEnemyVars *)state)->was_called = 0; moby_set_state(moby, BRUTE_NOTICES, BRUTE_FIGHTS); }
            else moby_set_state(moby, BRUTE_AIMS, BRUTE_FIGHTS);
        } else if (((RangedEnemyVars *)state)->idle_frames) {
            moby_set_state(moby, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); ((RangedEnemyVars *)state)->idle_frames = 0; ((RangedEnemyVars *)state)->call_delay = math_random_int_range(480, 600);
        }
        break;
    case BRUTE_IS_ALERT:
        if (flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(6), DEG(0.2f), PER_SEC(DEG(1440)));
        if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state(moby, BRUTE_AIMS, BRUTE_FIGHTS);
        else if (!((RangedEnemyVars *)state)->call_delay) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 26) moby_set_state(moby, BRUTE_STANDS, BRUTE_IS_CALM);
            else ((RangedEnemyVars *)state)->call_delay = 120;
        }
        break;
    case BRUTE_FIGHTS:
        if (flag_set_second_pending(moby)) {
            moby_delay_group_except_nearest((struct L02NearObject *)moby);
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(6), DEG(0.2f), PER_SEC(DEG(1440)));
        }
        if (((RangedEnemyVars *)state)->aim.found != 1 && (moby->anim_flags & 2) && moby->state != BRUTE_SHOOTS) {
            if (fast_vec_dist(moby->position, ((RangedEnemyVars *)state)->target) > 4) moby_set_state(moby, BRUTE_WALKS_BACK, -1);
            else {
                switch (math_random_int_below(4)) {
                case 0: moby_set_state(moby, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); break;
                case 1: moby_set_state(moby, BRUTE_STEPS_ASIDE_ALERT, BRUTE_IS_ALERT); break;
                case 2: moby_set_state(moby, BRUTE_LOOKS_AROUND, BRUTE_IS_ALERT); break;
                case 3: moby_set_state(moby, BRUTE_WAITS_ALERT, BRUTE_IS_ALERT); break;
                }
            }
            ((RangedEnemyVars *)state)->call_delay = math_random_int_range(580, 600);
        }
        break;
    case BRUTE_WAS_HIT:
        flags = moby_dispatch_action_by_kind(moby, &((RangedEnemyVars *)state)->reaction.fade.timer);
        if (flags & 1) {
            ((RangedEnemyVars *)state)->attached_moby->flags |= 0x41; ((RangedEnemyVars *)state)->attached_moby->flags &= 0xEFFF; ((RangedEnemyVars *)state)->attached_moby->collision = 0;
            SetDeathBits_us2(moby, 0, 3); part_queue_moby_for_glow(moby, 0, linked_effect_update); return;
        }
        if (flags & 2) {
            ((RangedEnemyVars *)state)->was_called = 0;
            if (((RangedEnemyVars *)state)->path_2 != -1) moby_set_state(moby, BRUTE_FOLLOWS_PATH, BRUTE_ARRIVES);
            else if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state(moby, BRUTE_AIMS, BRUTE_FIGHTS);
            else { moby_set_state(moby, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); ((RangedEnemyVars *)state)->call_delay = math_random_int_range(580, 600); }

        }
        break;
    case BRUTE_ARRIVES:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG(0.2f), PER_SEC(DEG(1440))); ((RangedEnemyVars *)state)->move.arrive_distance = 0.25f;
        }
        break;
    }
    switch (moby->state) {
    case BRUTE_STANDS:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (!(moby->anim_flags & 2)) break;
        if (!math_random_int_below(4)) { moby_set_state(moby, BRUTE_LOOKS_AROUND, -1); break; }
        else if (!((RangedEnemyVars *)state)->was_called) { moby_set_state(moby, BRUTE_WANDERS, -1); break; }
        break;
    case BRUTE_WANDERS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 20); moby_set_random_spread_velocity(moby, &((RangedEnemyVars *)state)->goal_x);
        }
        if ((moby_turn_toward_target_l01(moby, &((RangedEnemyVars *)state)->goal_x) & 0x80) || moby->state_time >= 181 || ((RangedEnemyVars *)state)->move.blocked_frames >= 21) { moby_set_state(moby, BRUTE_LOOKS_AROUND, -1); break; }
        break;
    case BRUTE_STANDS_ALERT:
        if (flag_set_first_pending(moby) && moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > DEG_PER_SEC(900)) { moby_set_state(moby, BRUTE_TURNS, -1); break; }
        else if ((moby->anim_flags & 2) && math_random_int_below(2)) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state(moby, BRUTE_STEPS_ASIDE_ALERT, -1); break;
            case 1: moby_set_state(moby, BRUTE_LOOKS_AROUND, -1); break;
            case 2: moby_set_state(moby, BRUTE_WAITS_ALERT, -1); break;
            }

        }
        break;
    case BRUTE_STEPS_ASIDE_ALERT:
        if (flag_set_first_pending(moby)) {
            animation = moby_compute_aligned_direction(moby, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (moby->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 10);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - moby->position[0], ((RangedEnemyVars *)state)->goal_y - moby->position[1]);
        if ((moby_move_to_target_temp_limits(moby, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || moby->state_time >= 121) { moby_set_state(moby, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_LOOKS_AROUND:
        if (flag_set_first_pending(moby)) {
            if (moby->behavior) { if (moby->behavior == BRUTE_IS_ALERT && moby->next_seq != math_random_int_below(2) + 3) anim_start_blended(moby, math_random_int_below(2) + 3, 0, 20); }
            else if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 20);
        }
        if (moby->anim_flags & 2) { if (moby->behavior) { if (moby->behavior == BRUTE_IS_ALERT) { moby_set_state(moby, BRUTE_STANDS_ALERT, -1); break; } } else { moby_set_state(moby, BRUTE_STANDS, -1); break; } }

        break;
    case BRUTE_WAITS_ALERT:
        if (flag_set_first_pending(moby)) { animation = math_random_int_below(2) ? 20 : 21; if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 15); }
        if (moby->anim_flags & 2) { moby_set_state(moby, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_WALKS_BACK:
        if (flag_set_first_pending(moby) && moby->next_seq != 6) anim_start_blended(moby, 6, 0, 15);
        if ((moby_turn_toward_target_l01(moby, ((RangedEnemyVars *)state)->target) & 0x80) || moby->state_time >= 241) { moby_set_state(moby, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_TURNS:
        if (flag_set_first_pending(moby) && moby->next_seq != 5) anim_start_blended(moby, 5, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry(moby, angle); turret_aim_at_hero_l02(moby);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG(5)) {
            switch (moby->behavior) {
            case BRUTE_FIGHTS: moby_set_state(moby, BRUTE_AIMS, -1); break;
            case BRUTE_IS_ALERT: moby_set_state(moby, BRUTE_STANDS_ALERT, -1); break;
            }

        }

        break;
    case BRUTE_NOTICES:
        if (flag_set_first_pending(moby) && moby->next_seq != 2) anim_start_blended(moby, 2, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry(moby, angle); turret_aim_at_hero_l02(moby); if (moby->anim_flags & 2) { moby_set_state(moby, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_AIMS:
        if (flag_set_first_pending(moby) && moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
        turret_aim_at_hero_l02(moby);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > DEG(30)) { { moby_set_state(moby, BRUTE_TURNS, -1); break; } break; }
        if (!((RangedEnemyVars *)state)->timer_378 && moby->state_time > 15) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
            contact = CollLine(&work.aim.muzzle, g_hero.motion.near_ground_point, 16, moby, 0);
            if (contact && g_collision_hit_l15.moby && ((Moby *)g_collision_hit_l15.moby)->oclass == MOBY_CLASS_BREAKABLE_2) { { moby_set_state(moby, BRUTE_STEPS_ASIDE, -1); break; } break; }
            if (contact && (col = &g_collision_hit_l15)->moby != g_hero.moby && !((RangedEnemyVars *)state)->timer_386) {
                if (!col->moby || (!moby_is_in_special_class_range(col->moby) && (!((Moby *)col->moby)->pclass || ((Moby *)col->moby)->pclass->type != 22))) break;
            }
            { moby_set_state(moby, BRUTE_SHOOTS, -1); break; }
        } else {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3 && math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 0.5f) { { moby_set_state(moby, BRUTE_HITS, -1); break; } break; }
            if ((moby->anim_flags & 2) && !math_random_int_below(2)) { moby_set_state(moby, BRUTE_STEPS_ASIDE, -1); break; }
        }
        break;
    case BRUTE_STEPS_ASIDE:
        if (flag_set_first_pending(moby)) {
            animation = moby_compute_aligned_direction(moby, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (moby->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (moby->next_seq != animation) anim_start_blended(moby, animation, 0, 10);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - moby->position[0], ((RangedEnemyVars *)state)->goal_y - moby->position[1]);
        if ((moby_move_to_target_temp_limits(moby, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || moby->state_time > 120 || ((RangedEnemyVars *)state)->move.blocked_frames >= 21) { moby_set_state(moby, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_SHOOTS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 10) anim_start_blended(moby, 10, 0, 10);
            ((RangedEnemyVars *)state)->timer_380 = math_random_int_range(3, 5); moby_randomize_group_timers((struct L02GroupObject *)moby);
            qcopy(((RangedEnemyVars *)state)->shot_target,((RangedEnemyVars *)state)->aim.position); ((RangedEnemyVars *)state)->shot_target[2] += 0.5f;
        }
        turret_aim_at_hero_l02(moby);
        if ((g_level_frame_count_l15[0] & 15) == (((int)moby >> 8) & 15))
 moby_randomize_group_timers((struct L02GroupObject *)moby);
        if (math_is_value_within_step_us2(moby, 5)) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
            FastVecSub(&work.aim.velocity, ((RangedEnemyVars *)state)->shot_target, &work.aim.muzzle); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, PER_SEC(14));
            FastVecScale(&work.aim.acceleration, &work.aim.velocity, 0.25f);
            power = (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.damage;
            if (((RangedEnemyVars *)state)->timer_380 >= 2)
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, PER_SEC_SQ(20), 10, 30, 1);
            else
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, PER_SEC_SQ(20), 30, 80, 1);
            break;
        }
        if (!(moby->anim_flags & 2)) break;
        moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
        collision = CollLine(&work.aim.muzzle, g_hero.motion.near_ground_point, 0, moby, 0);
        if (FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_380) || (collision && g_collision_hit_l15.moby != g_hero.moby)) {
            ((RangedEnemyVars *)state)->timer_378 += 15; { if (!math_random_int_below(3)) moby_set_state(moby, BRUTE_PAUSES, -1); else moby_set_state(moby, BRUTE_STEPS_ASIDE, -1); break; }
        } else {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) > DEG(30)) { moby_set_state(moby, BRUTE_TURNS, -1); break; }
            else if (g_hero.state.control_mode == HERO_MODE_HURT && g_hero.damage_source_moby && g_hero.damage_source_moby->oclass == MOBY_CLASS_PROJECTILE_2) { moby_set_state(moby, BRUTE_PAUSES, -1); break; }
        }
        break;
    case BRUTE_HITS:
        if (flag_set_first_pending(moby) && moby->next_seq != 13) anim_start_blended(moby, 13, 0, 10);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        moby_start_effect_from_entry(moby, angle); time = moby_get_anim_value(moby);
        if (time >= 11 && time < 12.5f) coll_test_hit_at_bone(0.6f, (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.attack_damage[0], 3.0f, moby, 3, 1, 0, 1, 0);
        if (moby->anim_flags & 2) { moby_set_state(moby, BRUTE_LOADS, -1); break; }
        break;
    case BRUTE_LOADS:
        if (flag_set_first_pending(moby) && moby->next_seq != 11) anim_start_blended(moby, 11, 10, 10);
        turret_aim_at_hero_l02(moby); if (!(moby->anim_flags & 2)) break;
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) > DEG(30)) moby_set_state(moby, BRUTE_TURNS, -1); else moby_set_state(moby, BRUTE_SHOOTS, -1);
        break;
    case BRUTE_PAUSES:
        if (flag_set_first_pending(moby)) {
            if (g_hero.state.control_mode == HERO_MODE_HURT) { if (moby->next_seq != 12) anim_start_blended(moby, 12, 0, 20); }
            else if (moby->next_seq != 11) anim_start_blended(moby, 11, 0, 20);
        }

        turret_aim_at_hero_l02(moby); if (moby->anim_flags & 2) { moby_set_state(moby, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_IS_HIT:
        if (!(((RangedEnemyVars *)state)->info.health > 0)) {

            if (flag_set_first_pending(moby)) { ((RangedEnemyVars *)state)->timer_378 = math_random_int_range(10, 15); ((RangedEnemyVars *)state)->can_attack = math_random_int_below(3) == 0; }
            if (((RangedEnemyVars *)state)->can_attack && FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_378)) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, work.aim.transform);
                vec_scale_to_length(&work.aim.muzzle, work.aim.transform, PER_SEC(14));
                FastVecSub(&work.aim.velocity, g_hero.motion.body_center, &work.aim.transform[3]); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 1);
                if (FastVecDot(&work.aim.velocity, work.aim.transform) < 0.2f) {
                part_spawn_trail_effect_moby(&work.aim.transform[3], &work.aim.muzzle, &work.aim.muzzle, 1.0f, 0.0f, 1.0f, 30, 80, 1);
                    ((RangedEnemyVars *)state)->timer_378 = math_random_int_range(15, 30);
                }
            }
        }
        break;
    case BRUTE_WAITS_FOR_PATH:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (IsPointInCuboid(g_hero.motion.pos, ((RangedEnemyVars *)state)->cuboid_index_324) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state(moby, BRUTE_FOLLOWS_PATH, -1); break; }
        break;
    case BRUTE_FOLLOWS_PATH:
        path = (char *)g_paths_l15[((RangedEnemyVars *)state)->path_2];
        if (flag_set_first_pending(moby)) { if (moby->next_seq != 6) anim_start_blended(moby, 6, 0, 20); coll_check_object_inside_polygon(moby); }
        if (!(vec_distance_xy(moby->position, (char *)((u8 *)path + (path->count) * 16)) < ((RangedEnemyVars *)state)->move.arrive_distance) && !path_follow_nodes(moby, path)) break;

        if (moby->next_seq != 2) {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle > DEG(20) ? 1.0f : 0.0f) != 0 && moby->next_seq != 2) anim_start_blended(moby, 2, 5, 10);
        }
        moby_check_target_point_from_offset(moby, ((RangedEnemyVars *)state)->aim.position);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - moby->position[0], ((RangedEnemyVars *)state)->aim.position[1] - moby->position[1]);
        if (FastDiffRots(moby->rot[2], angle) < DEG(5) && (moby->next_seq != 2 || (moby->anim_flags & 2))) {
            ((RangedEnemyVars *)state)->path_2 = -1; qcopy(((RangedEnemyVars *)state)->target,moby->position);
            if (((RangedEnemyVars *)state)->group != -1) moby_set_state(moby, BRUTE_GROUP_WAITS, BRUTE_ARRIVES); else moby_set_state(moby, BRUTE_STANDS, BRUTE_IS_CALM);

        }
        break;
    case BRUTE_RUNS_BACK:
        if (flag_set_first_pending(moby)) { if (moby->next_seq != 6) anim_start_blended(moby, 6, 0, 20); coll_check_object_inside_polygon(moby); }
        if (moby_turn_toward_target_l01(moby, ((RangedEnemyVars *)state)->target) & 0x80) { moby_set_state(moby, BRUTE_STANDS, BRUTE_IS_CALM); qcopy(((RangedEnemyVars *)state)->target,moby->position); }
        break;
    case BRUTE_GROUP_WAITS:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended(moby, 0, 0, 20);
        if (((RangedEnemyVars *)state)->cuboid_index_32C == -1 || IsPointInCuboid(g_hero.motion.pos, ((RangedEnemyVars *)state)->cuboid_index_32C) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state(moby, BRUTE_GROUP_AIMS, -1); break; }
        break;
    case BRUTE_GROUP_AIMS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 9) anim_start_blended(moby, 9, 0, 20);
            if (((RangedEnemyVars *)state)->side_step == 0) ((RangedEnemyVars *)state)->side_step = math_random_int_below(2) ? DEG(20) : -DEG(20);
            else ((RangedEnemyVars *)state)->side_step = -((RangedEnemyVars *)state)->side_step;
        }
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (moby->state_time < 11) break;
        if (moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) moby_set_state(moby, BRUTE_GROUP_SHOOTS, -1); else moby_set_state(moby, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT);
        break;
    case BRUTE_GROUP_SHOOTS:
        if (flag_set_first_pending(moby) && moby->next_seq != 10) anim_start_blended(moby, 10, 0, 10);
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (math_is_value_within_step_us2(moby, 5)) {
            if ((other = (char *)moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) != 0) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, work.relay.frame);
                vec_scale_to_length(&work.relay.direction, work.relay.frame, PER_SEC(14));
                {
                    VecQuad q = (&work.relay.frame[3])->q;
                    (&work.relay.origin)->q = q;
                }
                moby_teleport_to_new_pose(other, &work.relay.origin, &work.relay.direction);
            }
        } else if (moby->anim_flags & 2) moby_set_state(moby, BRUTE_GROUP_AIMS, -1);

        break;
    }
    moby_update_glow_pulse_timers(moby);
}
