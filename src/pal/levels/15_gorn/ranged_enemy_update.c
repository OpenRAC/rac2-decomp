#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/collision.h"
/* ranged_enemy_update_l15_pal, the PAL copy of ranged_enemy_update_l15: the same C at 50 Hz: frame counts and rates
 * rescaled, and the math_random_int_range timers written ((s32)(x) * 5 + 2) / 6. */
#include "pvars/ranged_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

struct L02NearObject;
struct L02GroupObject;
extern CollisionHit g_collision_hit_l15;
extern LevelPath *g_paths_l15[];
extern int g_level_frame_count_l15[] __attribute__((sda));
extern int linked_child_update_pal(char *), moby_compute_aligned_direction(char *, void *);
extern void moby_update_glow_pulse_timers_pal(char *), turret_aim_at_hero_l02(char *), moby_set_random_spread_velocity(char *, void *), linked_effect_update(char *);
extern void moby_delay_group_except_nearest(struct L02NearObject *), moby_randomize_group_timers_pal(struct L02GroupObject *);
extern void anim_start_blended_pal(char *, int, int, int), SetDeathBits_pal(char *, void *, int);
/* The retail wrapper forwards B50E0's GPR flags. */
extern int moby_turn_toward_target_l01_pal(char *, char *), moby_move_to_target_temp_limits_pal(void *, void *, int, float, float, float);
extern int math_is_value_within_step_pal(char *, float), path_follow_nodes_pal(char *, char *);
extern int coll_test_hit_at_bone(float, float, float, void *, void *, int, int, int, int);
extern void *part_spawn_trail_effect_moby_pal(void *, void *, void *, float, float, float, int, int, int);
/* Runs a ranged enemy's patrol, attack, group coordination and projectile states. */
/* Updates a ranged enemy: patrols, aims and fires at the hero, coordinates with its group and handles hits. (PAL: 50 Hz timings) */
void ranged_enemy_update_l15_pal(Moby *self) {
    /* One frame area, two layouts: the aiming states and the case-21 hand-off. */
    union {
        struct { Vec4 muzzle, velocity, acceleration, transform[4]; } aim;
        struct { Vec4 frame[4], direction, origin; } relay;
    } work;
    char *state = self->pvars;
    LevelPath *path;
    char *other;
    CollisionHit *col;
    int flags;
    float angle, time, power;

    int choice, animation, collision, contact;
    if (linked_child_update_pal(self)) { DeleteMoby(self); return; }
    switch (self->behavior) {
    case BRUTE_IS_CALM:
        if (flag_set_second_pending(self)) moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(4)), 0.060000002f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
        if (((RangedEnemyVars *)state)->aim.found == 1) {
            if (((RangedEnemyVars *)state)->was_called) { ((RangedEnemyVars *)state)->was_called = 0; moby_set_state(self, BRUTE_NOTICES, BRUTE_FIGHTS); }
            else moby_set_state(self, BRUTE_AIMS, BRUTE_FIGHTS);
        } else if (((RangedEnemyVars *)state)->idle_frames) {
            moby_set_state(self, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); ((RangedEnemyVars *)state)->idle_frames = 0; ((RangedEnemyVars *)state)->call_delay = PAL_FRAMES(math_random_int_range(480, 600));
        }
        break;
    case BRUTE_IS_ALERT:
        if (flag_set_second_pending(self)) moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), 0.120000005f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
        if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state(self, BRUTE_AIMS, BRUTE_FIGHTS);
        else if (!((RangedEnemyVars *)state)->call_delay) {
            if (vec_distance_xy(self->position, g_hero.motion.pos) > 26) moby_set_state(self, BRUTE_STANDS, BRUTE_IS_CALM);
            else ((RangedEnemyVars *)state)->call_delay = 100;
        }
        break;
    case BRUTE_FIGHTS:
        if (flag_set_second_pending(self)) {
            moby_delay_group_except_nearest((struct L02NearObject *)self);
            moby_set_controller_speed_limits(self, PAL_ACCEL(PER_SEC_SQ(8)), 0.120000005f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
        }
        if (((RangedEnemyVars *)state)->aim.found != 1 && (self->anim_flags & 2) && self->state != BRUTE_SHOOTS) {
            if (fast_vec_dist(self->position, ((RangedEnemyVars *)state)->target) > 4) moby_set_state(self, BRUTE_WALKS_BACK, -1);
            else {
                switch (math_random_int_below(4)) {
                case 0: moby_set_state(self, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); break;
                case 1: moby_set_state(self, BRUTE_STEPS_ASIDE_ALERT, BRUTE_IS_ALERT); break;
                case 2: moby_set_state(self, BRUTE_LOOKS_AROUND, BRUTE_IS_ALERT); break;
                case 3: moby_set_state(self, BRUTE_WAITS_ALERT, BRUTE_IS_ALERT); break;
                }
            }
            ((RangedEnemyVars *)state)->call_delay = PAL_FRAMES(math_random_int_range(580, 600));
        }
        break;
    case BRUTE_WAS_HIT:
        flags = moby_dispatch_action_by_kind(self, &((RangedEnemyVars *)state)->reaction.fade.timer);
        if (flags & 1) {
            ((RangedEnemyVars *)state)->attached_moby->flags |= 0x41; ((RangedEnemyVars *)state)->attached_moby->flags &= 0xEFFF; ((RangedEnemyVars *)state)->attached_moby->collision = 0;
            SetDeathBits_pal(self, 0, 3); part_queue_moby_for_glow(self, 0, linked_effect_update); return;
        }
        if (flags & 2) {
            ((RangedEnemyVars *)state)->was_called = 0;
            if (((RangedEnemyVars *)state)->path_2 != -1) moby_set_state(self, BRUTE_FOLLOWS_PATH, BRUTE_ARRIVES);
            else if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state(self, BRUTE_AIMS, BRUTE_FIGHTS);
            else { moby_set_state(self, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT); ((RangedEnemyVars *)state)->call_delay = PAL_FRAMES(math_random_int_range(580, 600)); }

        }
        break;
    case BRUTE_ARRIVES:
        if (flag_set_second_pending(self)) {
            moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440)))); ((RangedEnemyVars *)state)->move.arrive_distance = 0.25f;
        }
        break;
    }
    switch (self->state) {
    case BRUTE_STANDS:
        if (flag_set_first_pending(self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (!(self->anim_flags & 2)) break;
        if (!math_random_int_below(4)) { moby_set_state(self, BRUTE_LOOKS_AROUND, -1); break; }
        else if (!((RangedEnemyVars *)state)->was_called) { moby_set_state(self, BRUTE_WANDERS, -1); break; }
        break;
    case BRUTE_WANDERS:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 5) anim_start_blended_pal(self, 5, 0, 17); moby_set_random_spread_velocity(self, &((RangedEnemyVars *)state)->goal_x);
        }
        if ((moby_turn_toward_target_l01_pal(self, &((RangedEnemyVars *)state)->goal_x) & 0x80) || self->state_time >= 151 || ((RangedEnemyVars *)state)->move.blocked_frames >= 18) { moby_set_state(self, BRUTE_LOOKS_AROUND, -1); break; }
        break;
    case BRUTE_STANDS_ALERT:
        if (flag_set_first_pending(self) && self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > DEG_PER_SEC(900)) { moby_set_state(self, BRUTE_TURNS, -1); break; }
        else if ((self->anim_flags & 2) && math_random_int_below(2)) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state(self, BRUTE_STEPS_ASIDE_ALERT, -1); break;
            case 1: moby_set_state(self, BRUTE_LOOKS_AROUND, -1); break;
            case 2: moby_set_state(self, BRUTE_WAITS_ALERT, -1); break;
            }

        }
        break;
    case BRUTE_STEPS_ASIDE_ALERT:
        if (flag_set_first_pending(self)) {
            animation = moby_compute_aligned_direction(self, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (self->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 8);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - self->position[0], ((RangedEnemyVars *)state)->goal_y - self->position[1]);
        if ((moby_move_to_target_temp_limits_pal(self, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || self->state_time >= 101) { moby_set_state(self, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_LOOKS_AROUND:
        if (flag_set_first_pending(self)) {
            if (self->behavior) { if (self->behavior == BRUTE_IS_ALERT && self->next_seq != math_random_int_below(2) + 3) anim_start_blended_pal(self, math_random_int_below(2) + 3, 0, 17); }
            else if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 17);
        }
        if (self->anim_flags & 2) { if (self->behavior) { if (self->behavior == BRUTE_IS_ALERT) { moby_set_state(self, BRUTE_STANDS_ALERT, -1); break; } } else { moby_set_state(self, BRUTE_STANDS, -1); break; } }

        break;
    case BRUTE_WAITS_ALERT:
        if (flag_set_first_pending(self)) { animation = math_random_int_below(2) ? 20 : 21; if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 12); }
        if (self->anim_flags & 2) { moby_set_state(self, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_WALKS_BACK:
        if (flag_set_first_pending(self) && self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 12);
        if ((moby_turn_toward_target_l01_pal(self, ((RangedEnemyVars *)state)->target) & 0x80) || self->state_time >= 201) { moby_set_state(self, BRUTE_STANDS_ALERT, -1); break; }
        break;
    case BRUTE_TURNS:
        if (flag_set_first_pending(self) && self->next_seq != 5) anim_start_blended_pal(self, 5, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry(self, angle); turret_aim_at_hero_l02(self);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < DEG(5)) {
            switch (self->behavior) {
            case BRUTE_FIGHTS: moby_set_state(self, BRUTE_AIMS, -1); break;
            case BRUTE_IS_ALERT: moby_set_state(self, BRUTE_STANDS_ALERT, -1); break;
            }

        }

        break;
    case BRUTE_NOTICES:
        if (flag_set_first_pending(self) && self->next_seq != 2) anim_start_blended_pal(self, 2, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry(self, angle); turret_aim_at_hero_l02(self); if (self->anim_flags & 2) { moby_set_state(self, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_AIMS:
        if (flag_set_first_pending(self) && self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
        turret_aim_at_hero_l02(self);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > DEG(30)) { { moby_set_state(self, BRUTE_TURNS, -1); break; } break; }
        if (!((RangedEnemyVars *)state)->timer_378 && self->state_time > 12) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
            contact = CollLine(&work.aim.muzzle, g_hero.motion.near_ground_point, 16, self, 0);
            if (contact && g_collision_hit_l15.moby && g_collision_hit_l15.moby->oclass == MOBY_CLASS_BREAKABLE_2) { { moby_set_state(self, BRUTE_STEPS_ASIDE, -1); break; } break; }
            if (contact && (col = &g_collision_hit_l15)->moby != g_hero.moby && !((RangedEnemyVars *)state)->timer_386) {
                if (!col->moby || (!moby_is_in_special_class_range(col->moby) && (!((Moby *)col->moby)->pclass || ((Moby *)col->moby)->pclass->type != 22))) break;
            }
            { moby_set_state(self, BRUTE_SHOOTS, -1); break; }
        } else {
            if (vec_distance_xy(self->position, g_hero.motion.pos) < 3 && math_fabs(self->position[2] - g_hero.motion.pos[2]) < 0.5f) { { moby_set_state(self, BRUTE_HITS, -1); break; } break; }
            if ((self->anim_flags & 2) && !math_random_int_below(2)) { moby_set_state(self, BRUTE_STEPS_ASIDE, -1); break; }
        }
        break;
    case BRUTE_STEPS_ASIDE:
        if (flag_set_first_pending(self)) {
            animation = moby_compute_aligned_direction(self, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (self->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 8);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - self->position[0], ((RangedEnemyVars *)state)->goal_y - self->position[1]);
        if ((moby_move_to_target_temp_limits_pal(self, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || self->state_time > 100 || ((RangedEnemyVars *)state)->move.blocked_frames >= 18) { moby_set_state(self, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_SHOOTS:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 10) anim_start_blended_pal(self, 10, 0, 8);
            ((RangedEnemyVars *)state)->timer_380 = math_random_int_range(3, 5); moby_randomize_group_timers_pal((struct L02GroupObject *)self);
            qcopy(((RangedEnemyVars *)state)->shot_target,((RangedEnemyVars *)state)->aim.position); ((RangedEnemyVars *)state)->shot_target[2] += 0.5f;
        }
        turret_aim_at_hero_l02(self);
        if ((g_level_frame_count_l15[0] & 15) == (((int)self >> 8) & 15))
 moby_randomize_group_timers_pal((struct L02GroupObject *)self);
        if (math_is_value_within_step_pal(self, 5)) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
            FastVecSub(&work.aim.velocity, ((RangedEnemyVars *)state)->shot_target, &work.aim.muzzle); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, PAL_SPEED(PER_SEC(14)));
            FastVecScale(&work.aim.acceleration, &work.aim.velocity, 0.25f);
            power = (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.damage;
            if (((RangedEnemyVars *)state)->timer_380 >= 2)
                part_spawn_trail_effect_moby_pal(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, PAL_ACCEL(PER_SEC_SQ(20)), 10, 30, 1);
            else
                part_spawn_trail_effect_moby_pal(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, PAL_ACCEL(PER_SEC_SQ(20)), 30, 80, 1);
            break;
        }
        if (!(self->anim_flags & 2)) break;
        moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, &work.aim.muzzle);
        collision = CollLine(&work.aim.muzzle, g_hero.motion.near_ground_point, 0, self, 0);
        if (FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_380) || (collision && g_collision_hit_l15.moby != g_hero.moby)) {
            ((RangedEnemyVars *)state)->timer_378 += 12; { if (!math_random_int_below(3)) moby_set_state(self, BRUTE_PAUSES, -1); else moby_set_state(self, BRUTE_STEPS_ASIDE, -1); break; }
        } else {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle) > DEG(30)) { moby_set_state(self, BRUTE_TURNS, -1); break; }
            else if (g_hero.state.control_mode == HERO_MODE_HURT && g_hero.damage_source_moby && g_hero.damage_source_moby->oclass == MOBY_CLASS_PROJECTILE_2) { moby_set_state(self, BRUTE_PAUSES, -1); break; }
        }
        break;
    case BRUTE_HITS:
        if (flag_set_first_pending(self) && self->next_seq != 13) anim_start_blended_pal(self, 13, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry(self, angle); time = moby_get_anim_value(self);
        if (time >= 11 && time < 12.5f) coll_test_hit_at_bone(0.6f, (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.attack_damage[0], 3.0f, self, 3, 1, 0, 1, 0);
        if (self->anim_flags & 2) { moby_set_state(self, BRUTE_LOADS, -1); break; }
        break;
    case BRUTE_LOADS:
        if (flag_set_first_pending(self) && self->next_seq != 11) anim_start_blended_pal(self, 11, 10, 8);
        turret_aim_at_hero_l02(self); if (!(self->anim_flags & 2)) break;
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > DEG(30)) moby_set_state(self, BRUTE_TURNS, -1); else moby_set_state(self, BRUTE_SHOOTS, -1);
        break;
    case BRUTE_PAUSES:
        if (flag_set_first_pending(self)) {
            if (g_hero.state.control_mode == HERO_MODE_HURT) { if (self->next_seq != 12) anim_start_blended_pal(self, 12, 0, 17); }
            else if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 17);
        }

        turret_aim_at_hero_l02(self); if (self->anim_flags & 2) { moby_set_state(self, BRUTE_AIMS, -1); break; }
        break;
    case BRUTE_IS_HIT:
        if (!(((RangedEnemyVars *)state)->info.health > 0)) {

            if (flag_set_first_pending(self)) { ((RangedEnemyVars *)state)->timer_378 = PAL_FRAMES(math_random_int_range(10, 15)); ((RangedEnemyVars *)state)->can_attack = math_random_int_below(3) == 0; }
            if (((RangedEnemyVars *)state)->can_attack && FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_378)) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, work.aim.transform);
                vec_scale_to_length(&work.aim.muzzle, work.aim.transform, PAL_SPEED(PER_SEC(14)));
                FastVecSub(&work.aim.velocity, g_hero.motion.body_center, &work.aim.transform[3]); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 1);
                if (FastVecDot(&work.aim.velocity, work.aim.transform) < 0.2f) {
                part_spawn_trail_effect_moby_pal(&work.aim.transform[3], &work.aim.muzzle, &work.aim.muzzle, 1.0f, 0.0f, 1.0f, 30, 80, 1);
                    ((RangedEnemyVars *)state)->timer_378 = PAL_FRAMES(math_random_int_range(15, 30));
                }
            }
        }
        break;
    case BRUTE_WAITS_FOR_PATH:
        if (flag_set_first_pending(self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (IsPointInCuboid(g_hero.motion.pos, ((RangedEnemyVars *)state)->cuboid_index_324) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state(self, BRUTE_FOLLOWS_PATH, -1); break; }
        break;
    case BRUTE_FOLLOWS_PATH:
        path = (char *)g_paths_l15[((RangedEnemyVars *)state)->path_2];
        if (flag_set_first_pending(self)) { if (self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 17); coll_check_object_inside_polygon(self); }
        if (!(vec_distance_xy(self->position, (char *)((u8 *)path + (path->count) * 16)) < ((RangedEnemyVars *)state)->move.arrive_distance) && !path_follow_nodes_pal(self, path)) break;

        if (self->next_seq != 2) {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle > PAL_TO_USA_SPEED(PER_SEC(DEG(1440))) ? 1.0f : 0.0f) != 0 && self->next_seq != 2) anim_start_blended_pal(self, 2, 5, 8);
        }
        moby_check_target_point_from_offset(self, ((RangedEnemyVars *)state)->aim.position);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < DEG(5) && (self->next_seq != 2 || (self->anim_flags & 2))) {
            ((RangedEnemyVars *)state)->path_2 = -1; qcopy(((RangedEnemyVars *)state)->target,self->position);
            if (((RangedEnemyVars *)state)->group != -1) moby_set_state(self, BRUTE_GROUP_WAITS, BRUTE_ARRIVES); else moby_set_state(self, BRUTE_STANDS, BRUTE_IS_CALM);

        }
        break;
    case BRUTE_RUNS_BACK:
        if (flag_set_first_pending(self)) { if (self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 17); coll_check_object_inside_polygon(self); }
        if (moby_turn_toward_target_l01_pal(self, ((RangedEnemyVars *)state)->target) & 0x80) { moby_set_state(self, BRUTE_STANDS, BRUTE_IS_CALM); qcopy(((RangedEnemyVars *)state)->target,self->position); }
        break;
    case BRUTE_GROUP_WAITS:
        if (flag_set_first_pending(self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (((RangedEnemyVars *)state)->cuboid_index_32C == -1 || IsPointInCuboid(g_hero.motion.pos, ((RangedEnemyVars *)state)->cuboid_index_32C) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state(self, BRUTE_GROUP_AIMS, -1); break; }
        break;
    case BRUTE_GROUP_AIMS:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
            if (((RangedEnemyVars *)state)->side_step == 0) ((RangedEnemyVars *)state)->side_step = math_random_int_below(2) ? DEG(20) : -DEG(20);
            else ((RangedEnemyVars *)state)->side_step = -((RangedEnemyVars *)state)->side_step;
        }
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (self->state_time < 9) break;
        if (moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) moby_set_state(self, BRUTE_GROUP_SHOOTS, -1); else moby_set_state(self, BRUTE_STANDS_ALERT, BRUTE_IS_ALERT);
        break;
    case BRUTE_GROUP_SHOOTS:
        if (flag_set_first_pending(self) && self->next_seq != 10) anim_start_blended_pal(self, 10, 0, 8);
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (math_is_value_within_step_pal(self, 5)) {
            if ((other = (char *)moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) != 0) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, work.relay.frame);
                vec_scale_to_length(&work.relay.direction, work.relay.frame, PAL_SPEED(PER_SEC(14)));
                {
                    VecQuad q = (&work.relay.frame[3])->q;
                    (&work.relay.origin)->q = q;
                }
                moby_teleport_to_new_pose(other, &work.relay.origin, &work.relay.direction);
            }
        } else if (self->anim_flags & 2) moby_set_state(self, BRUTE_GROUP_AIMS, -1);

        break;
    }
    moby_update_glow_pulse_timers_pal(self);
}
