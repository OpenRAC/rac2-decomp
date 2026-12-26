/* KEPT: built with -G8, as retail reads g_moby_group_count and g_turret_part_scale through $gp. */
#include "structs/three_part_turret.h"

#define ROTOR_CLASS 0xAA2 /* moby class 2722 */
#define OTHER_CLASS 0x9B4 /* moby class 2484, an enemy of the same group */
#define TURRET_CLASS 0x9B5 /* moby class 2485, this enemy (assumed) */

/* The part of the own data of OTHER_CLASS that this file uses. */
typedef struct {
    u8 unk_000[0x2A4];
    /* 0x2A4 */ s32 may_attack;
} OtherVars;

extern void three_part_turret_alert_group(Moby *moby);
extern u16 *g_moby_group_lists[]; /* each entry: the number of a moby, the last one with the top bit set */
extern char *g_moby_pool_start;
extern void moby_set_controller_speed_limits(Moby *moby, float acceleration, float max_speed, float turn_acceleration, float max_turn_speed);
extern int CollLine(void *from, void *to, int flags, void *skip, int hit);
extern char g_coll_hit_position[];
extern float coll_probe_ground_height_below(void *position, int unk_mode, float height);
extern void moby_set_state(void *moby, int state, int behavior);
extern void anim_start_blended(void *moby, int seq, int frame, int blend_frames);
extern char *g_vec_record_table; /* records of 0x80 bytes with a position at 0x30 */
extern float g_turret_part_scale __attribute__((sda));
extern void func_002A0F48(void *moby);
extern void moby_copy_joint_transform_to_object(void *moby, void *object, int joint, int unk_mode);
extern void moby_transform_joint_point(void *moby, int joint, void *out_matrix);
extern void vec_clear_128(void *out);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void FastVecAdd(void *out, void *a, void *b);
extern int moby_apply_damage_to_object(void *moby, void *reaction, int special);
extern int g_moby_group_count __attribute__((sda));
extern int moby_count_group_not_in_state(int group, int state);
extern int hero_check_distance_zones(void *moby, Moby **out_hero, int near_area, int far_area, void *position, float near_distance, float far_distance);

/* Sets the enemy up in its first frame, with its three rotors. In every frame it keeps the rotors in place, takes the
   hits, and lets one more moby of its group attack when it is hurt or high above the ground. */
void three_part_turret_init_update(Moby *moby)
{
    float joint_matrix[16] __attribute__((aligned(16)));
    TurretVars *vars = moby->pvars;
    f32 *position;
    f32 *start_position;
    Moby **hero;
    f32 *origin;
    int hit_result;
    u16 *member;
    Moby *other;
    void *other_vars;

    if (moby->state == 0) {
        vars->walk = &vars->walk_settings;
        vars->voice = 1;
        vars->rotor_angle = 0;
        vars->ticks = 0;
        vars->walk_angle *= 0.01745329424738884f; /* to radians */
        {
            f32 *start = vars->start_position;

            position = moby->position;
            qcopy(start, position);
        }
        vars->rotors_stand_still = 0;
        vars->has_called_group = 0;
        /* KEPT: the settings in this order, which gives retail's order of the stores. */
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->walk_settings.clearance = 0.5f;
        vars->reaction.gravity = 0.004166666883975267f;
        vars->reaction.bounce = 0.4000000059604645f;
        vars->reaction.small_top_time = -1;
        vars->reaction.small_land_time = -1;
        vars->reaction.big_top_time = -1;
        vars->reaction.big_land_time = -1;
        vars->reaction.death_top_time = -1;
        vars->walk_settings.max_step_up = 0.4000000059604645f;
        vars->reaction.state = TURRET_HURT;
        vars->reaction.behavior = TURRET_BEHAVIOR_HURT;
        vars->reaction.small_anim = 19;
        vars->reaction.big_anim = 21;
        vars->reaction.death_anim = 23;
        vars->reaction.tumble_anim = 24;
        vars->reaction.speed = 0.10000000894069672f;
        vars->reaction.rise_speed = 0.06666667014360428f;
        vars->reaction.fall_gravity = 0.008333333767950535f;
        vars->reaction.drag = 0.004166666883975267f;
        vars->reaction.death_land_time = -1;
        vars->walk_settings.radius = 0.800000011920929f;
        vars->walk_settings.max_step_down = 0.4000000059604645f;
        vars->walk_settings.max_slope = 1.134464144706726f;
        vars->walk_settings.walk_angle = 0.523598849773407f;
        vars->walk_settings.gravity = 0.0055555556900799274f;
        moby_set_controller_speed_limits(moby, 0.004444444552063942f, 0.13333334028720856f, 0.0011635529808700085f, 0.10471977293491364f);
        qcopy(vars->unk_200, position);
        vars->height_speed = 0;
        vars->unk_210 = 1.0f;
        vars->unk_21C = 5.0f;
        vars->unk_220 = 10.0f;
        vars->center_joint = 3;
        /* A place 20 units above it, or where the ceiling is when that is lower. */
        moby_transform_joint_to_world(moby, 3, vars->landing);
        vars->landing[2] += 20.0f;
        moby_transform_joint_to_world(moby, 3, vars->center);
        if (CollLine(vars->center, vars->landing, 0, moby, 0)) {
            qcopy(vars->landing, g_coll_hit_position);
        }
        if ((vars->starts_hovering == 0) && (vars->landing_place == -1)) {
            moby->position[2] = coll_probe_ground_height_below(position, 0, 0.5f);
            moby_set_state(moby, TURRET_WAITS, TURRET_BEHAVIOR_WAIT);
            if (moby->next_seq != 0) {
                anim_start_blended(moby, 0, 0, 0);
            }
        } else {
            moby_set_state(moby, TURRET_HOVERS, TURRET_BEHAVIOR_HOVER);
            if (moby->next_seq != 12) {
                anim_start_blended(moby, 12, 0, 0);
            }
        }
        if (vars->landing_place != -1) {
            moby_set_state(moby, TURRET_IDLES, TURRET_BEHAVIOR_WAIT);
            /* KEPT: by its offset; as a field of a record the bytes change. */
            qcopy(vars->landing, g_vec_record_table + (vars->landing_place << 7) + 0x30);
            moby->update_dist = 0x80;
        }
        /* The rotors. Moby 0x30 is the distance it is updated at, 0x31 that it is in view, 0x32 the draw distance
           (assumed). */
        vars->rotors[0] = CreateMoby(ROTOR_CLASS);
        vars->rotors[0]->update_dist = moby->update_dist;
        vars->rotors[0]->draw_dist = moby->draw_dist;
        vars->rotors[0]->in_view = 1;
        vars->rotors[0]->light = moby->light;
        vars->rotors[0]->scale *= g_turret_part_scale;
        func_002A0F48(vars->rotors[0]);
        moby_copy_joint_transform_to_object(moby, vars->rotors[0], 0, 0);
        vars->rotors[1] = CreateMoby(ROTOR_CLASS);
        vars->rotors[1]->update_dist = moby->update_dist;
        vars->rotors[1]->draw_dist = moby->draw_dist;
        vars->rotors[1]->in_view = 1;
        vars->rotors[1]->light = moby->light;
        vars->rotors[1]->scale *= g_turret_part_scale;
        func_002A0F48(vars->rotors[1]);
        moby_copy_joint_transform_to_object(moby, vars->rotors[1], 1, 0);
        vars->rotors[2] = CreateMoby(ROTOR_CLASS);
        vars->rotors[2]->update_dist = moby->update_dist;
        vars->rotors[2]->draw_dist = moby->draw_dist;
        vars->rotors[2]->in_view = 1;
        vars->rotors[2]->light = moby->light;
        vars->rotors[2]->scale *= g_turret_part_scale;
        func_002A0F48(vars->rotors[2]);
        moby_copy_joint_transform_to_object(moby, vars->rotors[2], 2, 0);
    }
    start_position = vars->start_position;
    origin = moby->position;
    hero = &vars->hero;
    moby_transform_joint_to_world(moby, 3, vars->center);
    moby_transform_joint_to_world(moby, 4, vars->joint_4);
    moby_transform_joint_to_world(moby, 5, vars->joint_5);
    /* A point a quarter unit along joint 6. */
    moby_transform_joint_point(moby, 6, joint_matrix);
    vec_clear_128(vars->joint_6_tip);
    vars->joint_6_tip[2] = 0;
    vars->joint_6_tip[0] = 0.25f;
    transform_vector(vars->joint_6_tip, vars->joint_6_tip, joint_matrix);
    FastVecAdd(vars->joint_6_tip, vars->joint_6_tip, &joint_matrix[12]);
    moby_copy_joint_transform_to_object(moby, vars->rotors[0], 0, 0);
    moby_copy_joint_transform_to_object(moby, vars->rotors[1], 1, 0);
    moby_copy_joint_transform_to_object(moby, vars->rotors[2], 2, 0);
    hit_result = moby_apply_damage_to_object(moby, &vars->reaction, 0);
    if (hit_result) {
        if (hit_result == 5) {
            vars->reaction.spin[0] = 0;
            vars->reaction.spin[1] = 0.8377581834793091f; /* 48 degrees */
        }
        three_part_turret_alert_group(moby);
        /* 4: the hit killed it. The next one of its group may attack. */
        if (((unsigned)(hit_result - 4) < 2) && (g_moby_group_count >= moby->group)
            && (moby_count_group_not_in_state(moby->group, -1) >= 2)) {
            member = g_moby_group_lists[moby->group];
            for (;;) {
                other = (Moby *)(g_moby_pool_start + ((*member & 0x7FFF) << 8));
                if (other->oclass == OTHER_CLASS) {
                    other_vars = other->pvars;
                    if (((OtherVars *)other_vars)->may_attack == 0) {
                        ((OtherVars *)other_vars)->may_attack = 1;
                        break;
                    }
                } else if (other->oclass == TURRET_CLASS) {
                    other_vars = other->pvars;
                    if (((TurretVars *)other_vars)->may_attack == 0) {
                        ((TurretVars *)other_vars)->may_attack = 1;
                        goto group_done_0;
                    }
                }
                /* The last entry of the list is negative. */
                if (*(s16 *)member++ < 0) {
                    goto group_done_0;
                }
            }
        group_done_0:;
        }
    }
    if ((moby->position[2] - coll_probe_ground_height_below(origin, 0, 0.5f) > 20.0f)
        && (g_moby_group_count >= moby->group) && !vars->has_called_group) {
        vars->has_called_group = 1;
        if (moby_count_group_not_in_state(moby->group, -1) >= 2) {
            member = g_moby_group_lists[moby->group];
            for (;;) {
                other = (Moby *)(g_moby_pool_start + ((*member & 0x7FFF) << 8));
                if (other->oclass == OTHER_CLASS) {
                    other_vars = other->pvars;
                    if (((OtherVars *)other_vars)->may_attack == 0) {
                        ((OtherVars *)other_vars)->may_attack = 1;
                        break;
                    }
                } else if (other->oclass == TURRET_CLASS) {
                    other_vars = other->pvars;
                    if (((TurretVars *)other_vars)->may_attack == 0) {
                        ((TurretVars *)other_vars)->may_attack = 1;
                        goto group_done_1;
                    }
                }
                /* The last entry of the list is negative. */
                if (*(s16 *)member++ < 0) {
                    goto group_done_1;
                }
            }
        group_done_1:;
        }
    }
    vars->hero_zone = hero_check_distance_zones(moby, hero, vars->near_area, vars->far_area, start_position, vars->near_distance, vars->far_distance);
}
