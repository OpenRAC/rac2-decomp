#include "names.h"
/* func_PAL_L15_003DF93C, the PAL copy of func_L15_003DBB08: the same C at 50 Hz: frame counts and rates
 * rescaled, and the func_002A7820 timers written ((s32)(x) * 5 + 2) / 6. */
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
extern int linked_child_update_pal(char *), moby_compute_aligned_direction(char *, void *);
extern void moby_update_glow_pulse_timers_pal(char *), turret_l02_aim_at_hero(char *), moby_set_random_spread_velocity(char *, void *), linked_effect_update(char *);
extern void moby_delay_group_except_nearest(struct L02NearObject *), moby_randomize_group_timers_pal(struct L02GroupObject *), moby_teleport_to_new_pose(char *, void *, void *);
extern u8 *moby_find_group_in_state_13(int);
extern void DeleteMoby(void *), moby_set_state(u8 *, int, int), anim_start_blended_pal(char *, int, int, int), SetDeathBits_pal(char *, void *, int);
extern int flag_set_first_pending(u8 *), flag_set_second_pending(u8 *), math_random_int_below(int), math_random_int_range(int, int), FastDecTimer(short *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void part_queue_moby_for_glow(char *, int, void (*)(char *));
/* The retail wrapper forwards B50E0's GPR flags. */
extern int moby_l01_turn_toward_target_pal(char *, char *), moby_start_effect_from_entry(int, float), moby_move_to_target_temp_limits_pal(void *, void *, int, float, float, float), moby_check_target_point_from_offset(char *, void *);
extern float fast_arc_tan(float, float), FastDiffRots(float, float), fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), math_fabs(float), FastVecDot(void *, void *), moby_get_anim_value(char *);
extern int CollLine(void *, void *, int, char *, void *), moby_is_in_special_class_range(char *), math_is_value_within_step_pal(char *, float), IsPointInCuboid(void *, int), path_follow_nodes_pal(char *, char *), coll_check_object_inside_polygon(u8 *);
extern int coll_test_hit_at_bone(float, float, float, void *, void *, int, int, int, int);
extern void moby_transform_joint_point(char *, int, char *), FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float), FastVecScale(void *, void *, float);
extern void *part_spawn_trail_effect_moby_pal(void *, void *, void *, float, float, float, int, int, int);
/* Runs a ranged enemy's patrol, attack, group coordination and projectile states. */
/* Updates a ranged enemy: patrols, aims and fires at the hero, coordinates with its group and handles hits. (PAL: 50 Hz timings) */
void ranged_l15_enemy_update_pal(Moby *self) {
    /* One frame area, two layouts: the aiming states and the case-21 hand-off. */
    union {
        struct { Vec4 muzzle, velocity, acceleration, transform[4]; } aim;
        struct { Vec4 frame[4], direction, origin; } relay;
    } work;
    char *state = self->pvars, *path, *other;
    L02Collision *col;
    int flags;
    float angle, time, power;

    int choice, animation, collision, contact;
    if (linked_child_update_pal(self)) { DeleteMoby(self); return; }
    switch (self->behavior) {
    case 0:
        if (flag_set_second_pending((u8 *)self)) moby_set_controller_speed_limits((u8 *)self, 0.0016000001f, 0.060000002f, 0.005026549f, 0.5026549f);
        if (((RangedEnemyVars *)state)->aim.found == 1) {
            if (((RangedEnemyVars *)state)->was_called) { ((RangedEnemyVars *)state)->was_called = 0; moby_set_state((u8 *)self, 8, 2); }
            else moby_set_state((u8 *)self, 10, 2);
        } else if (((RangedEnemyVars *)state)->idle_frames) {
            moby_set_state((u8 *)self, 3, 1); ((RangedEnemyVars *)state)->idle_frames = 0; ((RangedEnemyVars *)state)->call_delay = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (flag_set_second_pending((u8 *)self)) moby_set_controller_speed_limits((u8 *)self, 0.0032000002f, 0.120000005f, 0.005026549f, 0.5026549f);
        if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state((u8 *)self, 10, 2);
        else if (!((RangedEnemyVars *)state)->call_delay) {
            if (vec_distance_xy(self->position, (Vec4 *)g_hero.motion.pos) > 26) moby_set_state((u8 *)self, 1, 0);
            else ((RangedEnemyVars *)state)->call_delay = 100;
        }
        break;
    case 2:
        if (flag_set_second_pending((u8 *)self)) {
            moby_delay_group_except_nearest((struct L02NearObject *)self);
            moby_set_controller_speed_limits((u8 *)self, 0.0032000002f, 0.120000005f, 0.005026549f, 0.5026549f);
        }
        if (((RangedEnemyVars *)state)->aim.found != 1 && (self->anim_flags & 2) && self->state != 11) {
            if (fast_vec_dist(self->position, ((RangedEnemyVars *)state)->target) > 4) moby_set_state((u8 *)self, 6, -1);
            else {
                switch (math_random_int_below(4)) {
                case 0: moby_set_state((u8 *)self, 3, 1); break;
                case 1: moby_set_state((u8 *)self, 4, 1); break;
                case 2: moby_set_state((u8 *)self, 5, 1); break;
                case 3: moby_set_state((u8 *)self, 7, 1); break;
                }
            }
            ((RangedEnemyVars *)state)->call_delay = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(self, &((RangedEnemyVars *)state)->reaction.fade.timer);
        if (flags & 1) {
            *(u16 *)(((RangedEnemyVars *)state)->attached_moby + 0x34) |= 0x41; *(u16 *)(((RangedEnemyVars *)state)->attached_moby + 0x34) &= 0xEFFF; *(int *)(((RangedEnemyVars *)state)->attached_moby + 0x98) = 0;
            SetDeathBits_pal(self, 0, 3); part_queue_moby_for_glow(self, 0, linked_effect_update); return;
        }
        if (flags & 2) {
            ((RangedEnemyVars *)state)->was_called = 0;
            if (((RangedEnemyVars *)state)->path_2 != -1) moby_set_state((u8 *)self, 18, 4);
            else if (((RangedEnemyVars *)state)->aim.found == 1) moby_set_state((u8 *)self, 10, 2);
            else { moby_set_state((u8 *)self, 3, 1); ((RangedEnemyVars *)state)->call_delay = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6; }

        }
        break;
    case 4:
        if (flag_set_second_pending((u8 *)self)) {
            moby_set_controller_speed_limits((u8 *)self, 0.0048f, 0.120000005f, 0.005026549f, 0.5026549f); ((RangedEnemyVars *)state)->move.arrive_distance = 0.25f;
        }
        break;
    }
    switch (self->state) {
    case 1:
        if (flag_set_first_pending((u8 *)self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (!(self->anim_flags & 2)) break;
        if (!math_random_int_below(4)) { moby_set_state((u8 *)self, 5, -1); break; }
        else if (!((RangedEnemyVars *)state)->was_called) { moby_set_state((u8 *)self, 2, -1); break; }
        break;
    case 2:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq != 5) anim_start_blended_pal(self, 5, 0, 17); moby_set_random_spread_velocity(self, &((RangedEnemyVars *)state)->goal_x);
        }
        if ((moby_l01_turn_toward_target_pal(self, &((RangedEnemyVars *)state)->goal_x) & 0x80) || self->state_time >= 151 || ((RangedEnemyVars *)state)->move.blocked_frames >= 18) { moby_set_state((u8 *)self, 5, -1); break; }
        break;
    case 3:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.26179942f) { moby_set_state((u8 *)self, 9, -1); break; }
        else if ((self->anim_flags & 2) && math_random_int_below(2)) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state((u8 *)self, 4, -1); break;
            case 1: moby_set_state((u8 *)self, 5, -1); break;
            case 2: moby_set_state((u8 *)self, 7, -1); break;
            }

        }
        break;
    case 4:
        if (flag_set_first_pending((u8 *)self)) {
            animation = moby_compute_aligned_direction(self, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (self->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 8);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - self->position[0], ((RangedEnemyVars *)state)->goal_y - self->position[1]);
        if ((moby_move_to_target_temp_limits_pal(self, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || self->state_time >= 101) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 5:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->behavior) { if (self->behavior == 1 && self->next_seq != math_random_int_below(2) + 3) anim_start_blended_pal(self, math_random_int_below(2) + 3, 0, 17); }
            else if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 17);
        }
        if (self->anim_flags & 2) { if (self->behavior) { if (self->behavior == 1) { moby_set_state((u8 *)self, 3, -1); break; } } else { moby_set_state((u8 *)self, 1, -1); break; } }

        break;
    case 7:
        if (flag_set_first_pending((u8 *)self)) { animation = math_random_int_below(2) ? 20 : 21; if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 12); }
        if (self->anim_flags & 2) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 6:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 12);
        if ((moby_l01_turn_toward_target_pal(self, ((RangedEnemyVars *)state)->target) & 0x80) || self->state_time >= 201) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 9:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 5) anim_start_blended_pal(self, 5, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); turret_l02_aim_at_hero(self);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < 0.087266475f) {
            switch (self->behavior) {
            case 2: moby_set_state((u8 *)self, 10, -1); break;
            case 1: moby_set_state((u8 *)self, 3, -1); break;
            }

        }

        break;
    case 8:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 2) anim_start_blended_pal(self, 2, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); turret_l02_aim_at_hero(self); if (self->anim_flags & 2) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 10:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
        turret_l02_aim_at_hero(self);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.52359885f) { { moby_set_state((u8 *)self, 9, -1); break; } break; }
        if (!((RangedEnemyVars *)state)->timer_378 && self->state_time > 12) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
            contact = CollLine(&work.aim.muzzle, (Vec4 *)g_hero.motion.near_ground_point, 16, self, 0);
            if (contact && g_hit_l15_result.hit && *(short *)(g_hit_l15_result.hit + 0xAA) == 0xC1B) { { moby_set_state((u8 *)self, 13, -1); break; } break; }
            if (contact && (col = &g_hit_l15_result)->hit != g_hero.moby && !((RangedEnemyVars *)state)->timer_386) {
                if (!col->hit || (!moby_is_in_special_class_range(col->hit) && (!*(char **)(col->hit + 0x24) || *(short *)(*(char **)(col->hit + 0x24) + 0x46) != 22))) break;
            }
            { moby_set_state((u8 *)self, 11, -1); break; }
        } else {
            if (vec_distance_xy(self->position, (Vec4 *)g_hero.motion.pos) < 3 && math_fabs(self->position[2] - g_hero.motion.pos[2]) < 0.5f) { { moby_set_state((u8 *)self, 14, -1); break; } break; }
            if ((self->anim_flags & 2) && !math_random_int_below(2)) { moby_set_state((u8 *)self, 13, -1); break; }
        }
        break;
    case 13:
        if (flag_set_first_pending((u8 *)self)) {
            animation = moby_compute_aligned_direction(self, &((RangedEnemyVars *)state)->goal_x) ? 18 : 17;
            if (self->flags & 0x8000) animation = animation == 17 ? 18 : 17;
            if (self->next_seq != animation) anim_start_blended_pal(self, animation, 0, 8);
        }
        angle = fast_arc_tan(((RangedEnemyVars *)state)->goal_x - self->position[0], ((RangedEnemyVars *)state)->goal_y - self->position[1]);
        if ((moby_move_to_target_temp_limits_pal(self, &((RangedEnemyVars *)state)->goal_x, 16, angle, -1, -1) & 0x80) || self->state_time > 100 || ((RangedEnemyVars *)state)->move.blocked_frames >= 18) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 11:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq != 10) anim_start_blended_pal(self, 10, 0, 8);
            ((RangedEnemyVars *)state)->timer_380 = math_random_int_range(3, 5); moby_randomize_group_timers_pal((struct L02GroupObject *)self);
            qcopy(((RangedEnemyVars *)state)->shot_target,((RangedEnemyVars *)state)->aim.position); ((RangedEnemyVars *)state)->shot_target[2] += 0.5f;
        }
        turret_l02_aim_at_hero(self);
        if ((g_gorn_challenge_count[0] & 15) == (((int)self >> 8) & 15))
 moby_randomize_group_timers_pal((struct L02GroupObject *)self);
        if (math_is_value_within_step_pal(self, 5)) {
            moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
            FastVecSub(&work.aim.velocity, ((RangedEnemyVars *)state)->shot_target, &work.aim.muzzle); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 0.28000003f);
            FastVecScale(&work.aim.acceleration, &work.aim.velocity, 0.25f);
            power = (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.damage;
            if (((RangedEnemyVars *)state)->timer_380 >= 2)
                part_spawn_trail_effect_moby_pal(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.008f, 10, 30, 1);
            else
                part_spawn_trail_effect_moby_pal(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.008f, 30, 80, 1);
            break;
        }
        if (!(self->anim_flags & 2)) break;
        moby_transform_joint_to_world(((RangedEnemyVars *)state)->attached_moby, 0, (char *)&work.aim.muzzle);
        collision = CollLine(&work.aim.muzzle, (Vec4 *)g_hero.motion.near_ground_point, 0, self, 0);
        if (FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_380) || (collision && g_hit_l15_result.hit != g_hero.moby)) {
            ((RangedEnemyVars *)state)->timer_378 += 12; { if (!math_random_int_below(3)) moby_set_state((u8 *)self, 12, -1); else moby_set_state((u8 *)self, 13, -1); break; }
        } else {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle) > 0.52359885f) { moby_set_state((u8 *)self, 9, -1); break; }
            else if (g_hero.state.control_mode == HERO_MODE_HURT && g_hero.damage_source_moby && g_hero.damage_source_moby->oclass == 0xB5A) { moby_set_state((u8 *)self, 12, -1); break; }
        }
        break;
    case 14:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 13) anim_start_blended_pal(self, 13, 0, 8);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); time = moby_get_anim_value(self);
        if (time >= 11 && time < 12.5f) coll_test_hit_at_bone(0.6f, (float)(u8)*(char *)&((RangedEnemyVars *)state)->info.attack_damage[0], 3.0f, self, (void *)3, 1, 0, 1, 0);
        if (self->anim_flags & 2) { moby_set_state((u8 *)self, 15, -1); break; }
        break;
    case 15:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 11) anim_start_blended_pal(self, 11, 10, 8);
        turret_l02_aim_at_hero(self); if (!(self->anim_flags & 2)) break;
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.52359885f) moby_set_state((u8 *)self, 9, -1); else moby_set_state((u8 *)self, 11, -1);
        break;
    case 12:
        if (flag_set_first_pending((u8 *)self)) {
            if (g_hero.state.control_mode == HERO_MODE_HURT) { if (self->next_seq != 12) anim_start_blended_pal(self, 12, 0, 17); }
            else if (self->next_seq != 11) anim_start_blended_pal(self, 11, 0, 17);
        }

        turret_l02_aim_at_hero(self); if (self->anim_flags & 2) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 16:
        if (!(((RangedEnemyVars *)state)->info.health > 0)) {

            if (flag_set_first_pending((u8 *)self)) { ((RangedEnemyVars *)state)->timer_378 = ((s32)(math_random_int_range(10, 15)) * 5 + 2) / 6; ((RangedEnemyVars *)state)->can_attack = math_random_int_below(3) == 0; }
            if (((RangedEnemyVars *)state)->can_attack && FastDecTimer((short *)&((RangedEnemyVars *)state)->timer_378)) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, (char *)work.aim.transform);
                vec_scale_to_length(&work.aim.muzzle, work.aim.transform, 0.28000003f);
                FastVecSub(&work.aim.velocity, g_hero.motion.body_center, &work.aim.transform[3]); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 1);
                if (FastVecDot(&work.aim.velocity, work.aim.transform) < 0.2f) {
                part_spawn_trail_effect_moby_pal(&work.aim.transform[3], &work.aim.muzzle, &work.aim.muzzle, 1.0f, 0.0f, 1.0f, 30, 80, 1);
                    ((RangedEnemyVars *)state)->timer_378 = ((s32)(math_random_int_range(15, 30)) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 17:
        if (flag_set_first_pending((u8 *)self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (IsPointInCuboid((Vec4 *)&g_hero.motion, ((RangedEnemyVars *)state)->cuboid_index_324) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state((u8 *)self, 18, -1); break; }
        break;
    case 18:
        path = g_path_l15_table[((RangedEnemyVars *)state)->path_2];
        if (flag_set_first_pending((u8 *)self)) { if (self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 17); coll_check_object_inside_polygon((u8 *)self); }
        if (!(vec_distance_xy(self->position, path + *(int *)path * 16) < ((RangedEnemyVars *)state)->move.arrive_distance) && !path_follow_nodes_pal(self, path)) break;

        if (self->next_seq != 2) {
            angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle > 0.3490659f ? 1.0f : 0.0f) != 0 && self->next_seq != 2) anim_start_blended_pal(self, 2, 5, 8);
        }
        moby_check_target_point_from_offset(self, ((RangedEnemyVars *)state)->aim.position);
        angle = fast_arc_tan(((RangedEnemyVars *)state)->aim.position[0] - self->position[0], ((RangedEnemyVars *)state)->aim.position[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < 0.087266475f && (self->next_seq != 2 || (self->anim_flags & 2))) {
            ((RangedEnemyVars *)state)->path_2 = -1; qcopy(((RangedEnemyVars *)state)->target,self->position);
            if (((RangedEnemyVars *)state)->group != -1) moby_set_state((u8 *)self, 19, 4); else moby_set_state((u8 *)self, 1, 0);

        }
        break;
    case 22:
        if (flag_set_first_pending((u8 *)self)) { if (self->next_seq != 6) anim_start_blended_pal(self, 6, 0, 17); coll_check_object_inside_polygon((u8 *)self); }
        if (moby_l01_turn_toward_target_pal(self, ((RangedEnemyVars *)state)->target) & 0x80) { moby_set_state((u8 *)self, 1, 0); qcopy(((RangedEnemyVars *)state)->target,self->position); }
        break;
    case 19:
        if (flag_set_first_pending((u8 *)self) && self->next_seq) anim_start_blended_pal(self, 0, 0, 17);
        if (((RangedEnemyVars *)state)->cuboid_index_32C == -1 || IsPointInCuboid((Vec4 *)&g_hero.motion, ((RangedEnemyVars *)state)->cuboid_index_32C) || ((RangedEnemyVars *)state)->aim.found == 1) { moby_set_state((u8 *)self, 20, -1); break; }
        break;
    case 20:
        if (flag_set_first_pending((u8 *)self)) {
            if (self->next_seq != 9) anim_start_blended_pal(self, 9, 0, 17);
            if (((RangedEnemyVars *)state)->side_step == 0) ((RangedEnemyVars *)state)->side_step = math_random_int_below(2) ? 0.3490659f : -0.3490659f;
            else ((RangedEnemyVars *)state)->side_step = -((RangedEnemyVars *)state)->side_step;
        }
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (self->state_time < 9) break;
        if (moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) moby_set_state((u8 *)self, 21, -1); else moby_set_state((u8 *)self, 3, 1);
        break;
    case 21:
        if (flag_set_first_pending((u8 *)self) && self->next_seq != 10) anim_start_blended_pal(self, 10, 0, 8);
        ((RangedEnemyVars *)state)->joint1_turn.goal[2] = ((RangedEnemyVars *)state)->side_step;
        if (math_is_value_within_step_pal(self, 5)) {
            if ((other = (char *)moby_find_group_in_state_13(((RangedEnemyVars *)state)->group)) != 0) {
                moby_transform_joint_point(((RangedEnemyVars *)state)->attached_moby, 0, (char *)work.relay.frame);
                vec_scale_to_length(&work.relay.direction, work.relay.frame, 0.28000003f);
                {
                    VecQuad q = *(VecQuad *)&work.relay.frame[3];
                    *(VecQuad *)&work.relay.origin = q;
                }
                moby_teleport_to_new_pose(other, &work.relay.origin, &work.relay.direction);
            }
        } else if (self->anim_flags & 2) moby_set_state((u8 *)self, 20, -1);

        break;
    }
    moby_update_glow_pulse_timers_pal(self);
}
