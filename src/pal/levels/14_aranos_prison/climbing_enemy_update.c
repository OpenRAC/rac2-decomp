#include "include_asm.h"

/* func_PAL_L14_0042E5F8, the PAL copy of func_L14_00428E68: the same C, with the timers at 50 Hz. */
#include "common.h"
#include "pvars/climbing_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int enemy_update_common_pal(void *);
extern int flag_set_second_pending(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int coll_point_inside_region(void *, int);
extern int moby_start_effect_from_entry(void *, float);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
/* Integer and FP arguments retain their respective EE register-bank order. */
extern int coll_sweep_from_object(void *, void *, float, float, int, float, int, int, int);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float moby_get_anim_value(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void climbing_enemy_die_pal(void *);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_step_at_own_position_pal(void *);
extern void moby_l14_set_state_value(void *, int);
extern void climbing_enemy_update_parts_pal(void *);

extern float g_climbing_enemy_rate_a __attribute__((sda));
extern float g_climbing_enemy_rate_b __attribute__((sda));
extern float g_climbing_enemy_rate_c __attribute__((sda));
extern float g_climbing_enemy_rate_d __attribute__((sda));
extern int g_frame_tick_counter;
extern u8 *g_moby_l14_pool;
extern int g_climbing_enemy_choices[4];
extern char *g_climbing_enemy_moby_list[];

/* Per-frame update of a climbing enemy: picks its next action, climbs up or down towards the hero, swings its arms and
   mauls the player, and dies when hit. (PAL: 50 Hz timings) */
void climbing_enemy_update_pal(Moby *moby)
{
    ClimbingEnemyVars *vars = moby->pvars;
    int result, i;
    float angle, anim_frame;
    union {
        int choices[4];
        float pos[4];
    } scratch;

    if (enemy_update_common_pal(moby)) {
        DeleteMoby(moby);
        return;
    }
    {
        switch (moby->behavior) {
        case 0:
            if (vars->sees_target == 1 && moby->state == 1)
                moby_set_state(moby, 5, 1);
            break;
        case 1:
            if (flag_set_second_pending(moby))
                moby_set_controller_speed_limits(moby,
                    g_climbing_enemy_rate_a * 0.00040000002f,
                    g_climbing_enemy_rate_b * 0.020000001f,
                    g_climbing_enemy_rate_c * 6.981318e-06f,
                    g_climbing_enemy_rate_d * 0.0003490659f);
            if (vars->sees_target != 1) {
                moby_set_state(moby, 1, 0);
                vars->attack_delay = (math_random_int_range(580, 600) * 5 + 2) / 6;
            }
            break;
        case 2:
            result = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
            if (result & 1) {
                climbing_enemy_die_pal(moby);
                DeleteMoby(moby);
                return;
            }
            if (result & 2) {
                if (vars->sees_target == 1)
                    moby_set_state(moby, 5, 1);
                else {
                    moby_set_state(moby, 1, 0);
                    vars->attack_delay = (math_random_int_range(580, 600) * 5 + 2) / 6;
                }
            }
            break;
        }
    }

    switch (moby->state) {
    case 1:
        if (flag_set_first_pending(moby) && moby->next_seq != 6)
            anim_start_blended_pal(moby, 6, 0, 17);
        if (moby->anim_flags & 2) {
            __builtin_memcpy(scratch.choices, g_climbing_enemy_choices, 16);
            if (moby->next_seq != scratch.choices[math_random_int_below(4)])
                anim_start_blended_pal(moby, scratch.choices[math_random_int_below(4)], 0, 17);
        }
        if (vars->linked_moby != -1)
            moby_step_at_own_position_pal(moby);
        if ((g_frame_tick_counter & 15) == (((int)moby >> 8) & 15)) {
            if (vars->linked_moby == -1)
                break;
            if (vars->hero_is_above && g_hero.motion.pos[2] + 2.0f < moby->position[2] &&
                vec_distance_xy(moby->position, ((&g_hero.motion))) < 16.0f) {
                moby_set_state(moby, 2, -1);
                break;
            }
            if (!vars->hero_is_above && moby->position[2] < g_hero.motion.pos[2] - 2.0f &&
                vec_distance_xy(moby->position, ((&g_hero.motion))) < 8.0f)
                moby_set_state(moby, 3, -1);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                 g_hero.motion.pos[1] - moby->position[1]);
            if (FastDiffRots(moby->rot[2], angle) > 0.7853982449f)
                moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) && moby->next_seq != 8)
            anim_start_blended_pal(moby, 8, 0, 17);
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                             g_hero.motion.pos[1] - moby->position[1]);
        moby_start_effect_from_entry(moby, angle);
        if (FastDiffRots(moby->rot[2], angle) < 0.05235988274f)
            moby_set_state(moby, 1, -1);
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 8)
                anim_start_blended_pal(moby, 8, 0, 17);
            moby_l14_set_state_value(g_moby_l14_pool + vars->linked_moby * 256, 0);
        }
        if (moby_l01_turn_toward_target_pal(moby, g_moby_l14_pool + vars->linked_moby * 256 + 0x10) & 128) {
            moby_l14_set_state_value(g_moby_l14_pool + vars->linked_moby * 256, 1);
            vars->hero_is_above = 0;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 8)
                anim_start_blended_pal(moby, 8, 0, 17);
            moby_l14_set_state_value(g_moby_l14_pool + vars->linked_moby * 256, 0);
        }
        if (moby_l01_turn_toward_target_pal(moby, vars->goal) & 128) {
            vars->hero_is_above = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby) && moby->next_seq != 16)
            anim_start_blended_pal(moby, 16, 7, 6);
        anim_frame = moby_get_anim_value(moby);
        if (anim_frame < 19.0f) {
            angle = fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                 vars->aim.position[1] - moby->position[1]);
            moby_start_effect_from_entry(moby, angle);
            vars->has_attacked = 1;
        } else if (anim_frame <= 22.0f && vars->has_attacked) {
            coll_sweep_from_object(moby, ((char *)vars->body_parts) + 0x10,
                          0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            coll_sweep_from_object(moby, ((char *)vars->weapon) + 0x10,
                          0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            moby_transform_joint_to_world(moby, 6, scratch.pos);
            result = coll_sweep_from_object(moby, scratch.pos, 0.57f, 2.0f, 1, 2.0f, 0, 1, 0);
            for (i = 0; i < result; i++)
                if (*(short *)(g_climbing_enemy_moby_list[i] + 0xAA) == MOBY_CLASS_GADGEBOT)
                    vars->has_attacked = 0;
        }
        break;
    case 7:
        if (coll_point_inside_region(((&g_hero.motion)), vars->wake_region))
            moby_set_state(moby, 8, -1);
        break;
    case 8:
        if (flag_set_first_pending(moby) && moby->next_seq != 1)
            anim_start_blended_pal(moby, 1, 0, 2);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 1, 0);
        break;
    }
    climbing_enemy_update_parts_pal(moby);
}
