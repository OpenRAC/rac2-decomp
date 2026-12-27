#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/math.h"

/* climbing_enemy_update_pal, the PAL copy of climbing_enemy_update: the same C, with the timers at 50 Hz. */
#include "pvars/climbing_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int enemy_update_common_pal(void *);
extern int moby_turn_toward_target_l01_pal(void *, void *);
/* Integer and FP arguments retain their respective EE register-bank order. */
extern int coll_sweep_from_object(void *, void *, float, float, int, float, int, int, int);
extern void climbing_enemy_die_pal(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_step_at_own_position_pal(void *);
extern void moby_set_state_value_l14(void *, int);
extern void climbing_enemy_update_parts_pal(void *);

extern float g_climbing_enemy_rate_a __attribute__((sda));
extern float g_climbing_enemy_rate_b __attribute__((sda));
extern float g_climbing_enemy_rate_c __attribute__((sda));
extern float g_climbing_enemy_rate_d __attribute__((sda));
extern int g_level_frame_count_l14;
extern Moby *g_moby_pool_start_l14;
extern int g_climbing_enemy_choices[4];
extern char *g_nearby_mobys_l14[];

/* Per-frame update of a climbing enemy: picks its next action, climbs up or down towards the hero, swings its arms and
   mauls the player, and dies when hit. (PAL: 50 Hz timings) */
void climbing_enemy_update_pal(Moby *self)
{
    ClimbingEnemyVars *vars = self->pvars;
    int result, i;
    float angle, anim_time;
    union {
        int choices[4];
        float pos[4];
    } scratch;

    if (enemy_update_common_pal(self)) {
        DeleteMoby(self);
        return;
    }
    {
        switch (self->behavior) {
        case 0:
            if (vars->sees_target == 1 && self->state == CLIMBER_STANDS)
                moby_set_state(self, CLIMBER_HITS, 1);
            break;
        case 1:
            if (flag_set_second_pending(self))
                moby_set_controller_speed_limits(self,
                    g_climbing_enemy_rate_a * PAL_ACCEL(PER_SEC_SQ(1)),
                    g_climbing_enemy_rate_b * PAL_SPEED(PER_SEC(1)),
                    g_climbing_enemy_rate_c * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                    g_climbing_enemy_rate_d * PAL_SPEED(DEG_PER_SEC(1)));
            if (vars->sees_target != 1) {
                moby_set_state(self, CLIMBER_STANDS, 0);
                vars->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
            }
            break;
        case 2:
            result = moby_dispatch_action_by_kind(self, &vars->reaction.fade.timer);
            if (result & 1) {
                climbing_enemy_die_pal(self);
                DeleteMoby(self);
                return;
            }
            if (result & 2) {
                if (vars->sees_target == 1)
                    moby_set_state(self, CLIMBER_HITS, 1);
                else {
                    moby_set_state(self, CLIMBER_STANDS, 0);
                    vars->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
                }
            }
            break;
        }
    }

    switch (self->state) {
    case CLIMBER_STANDS:
        if (flag_set_first_pending(self) && self->next_seq != 6)
            anim_start_blended_pal(self, 6, 0, PAL_FRAMES(20));
        if (self->anim_flags & 2) {
            __builtin_memcpy(scratch.choices, g_climbing_enemy_choices, 16);
            if (self->next_seq != scratch.choices[math_random_int_below(4)])
                anim_start_blended_pal(self, scratch.choices[math_random_int_below(4)], 0, PAL_FRAMES(20));
        }
        if (vars->linked_moby != -1)
            moby_step_at_own_position_pal(self);
        if ((g_level_frame_count_l14 & 15) == (((int)self >> 8) & 15)) {
            if (vars->linked_moby == -1)
                break;
            if (vars->is_at_top && g_hero.motion.pos[2] + 2.0f < self->position[2] &&
                vec_distance_xy(self->position, g_hero.motion.pos) < 16.0f) {
                moby_set_state(self, CLIMBER_CLIMBS_TO_LINK, -1);
                break;
            }
            if (!vars->is_at_top && self->position[2] < g_hero.motion.pos[2] - 2.0f &&
                vec_distance_xy(self->position, g_hero.motion.pos) < 8.0f)
                moby_set_state(self, CLIMBER_WALKS, -1);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - self->position[0],
                                 g_hero.motion.pos[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle) > DEG(45))
                moby_set_state(self, CLIMBER_TURNS, -1);
        }
        break;
    case CLIMBER_TURNS:
        if (flag_set_first_pending(self) && self->next_seq != 8)
            anim_start_blended_pal(self, 8, 0, PAL_FRAMES(20));
        angle = fast_arc_tan(g_hero.motion.pos[0] - self->position[0],
                             g_hero.motion.pos[1] - self->position[1]);
        moby_start_effect_from_entry(self, angle);
        if (FastDiffRots(self->rot[2], angle) < DEG(3))
            moby_set_state(self, CLIMBER_STANDS, -1);
        break;
    case CLIMBER_CLIMBS_TO_LINK:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 8)
                anim_start_blended_pal(self, 8, 0, PAL_FRAMES(20));
            moby_set_state_value_l14(&g_moby_pool_start_l14[vars->linked_moby], 0);
        }
        if (moby_turn_toward_target_l01_pal(self, g_moby_pool_start_l14[vars->linked_moby].position) & 128) {
            moby_set_state_value_l14(&g_moby_pool_start_l14[vars->linked_moby], 1);
            vars->is_at_top = 0;
            moby_set_state(self, CLIMBER_STANDS, -1);
        }
        break;
    case CLIMBER_WALKS:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 8)
                anim_start_blended_pal(self, 8, 0, PAL_FRAMES(20));
            moby_set_state_value_l14(&g_moby_pool_start_l14[vars->linked_moby], 0);
        }
        if (moby_turn_toward_target_l01_pal(self, vars->goal) & 128) {
            vars->is_at_top = 1;
            moby_set_state(self, CLIMBER_STANDS, -1);
        }
        break;
    case CLIMBER_HITS:
        if (flag_set_first_pending(self) && self->next_seq != 16)
            anim_start_blended_pal(self, 16, 7, 6);
        anim_time = moby_get_anim_value(self);
        if (anim_time < 19.0f) {
            angle = fast_arc_tan(vars->aim.position[0] - self->position[0],
                                 vars->aim.position[1] - self->position[1]);
            moby_start_effect_from_entry(self, angle);
            vars->has_attacked = 1;
        } else if (anim_time <= 22.0f && vars->has_attacked) {
            coll_sweep_from_object(self, (vars->body_parts) + 0x10, 0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            coll_sweep_from_object(self, (vars->weapon) + 0x10, 0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            moby_transform_joint_to_world(self, 6, scratch.pos);
            result = coll_sweep_from_object(self, scratch.pos, 0.57f, 2.0f, 1, 2.0f, 0, 1, 0);
            for (i = 0; i < result; i++)
                if (((Moby *)g_nearby_mobys_l14[i])->oclass == MOBY_CLASS_GADGEBOT)
                    vars->has_attacked = 0;
        }
        break;
    case CLIMBER_SLEEPS:
        if (coll_point_inside_region(g_hero.motion.pos, vars->wake_region))
            moby_set_state(self, CLIMBER_WAKES, -1);
        break;
    case CLIMBER_WAKES:
        if (flag_set_first_pending(self) && self->next_seq != 1)
            anim_start_blended_pal(self, 1, 0, 2);
        if (self->anim_flags & 2)
            moby_set_state(self, CLIMBER_STANDS, 0);
        break;
    }
    climbing_enemy_update_parts_pal(self);
}
