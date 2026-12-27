#include "common.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/aranos_prison_guard.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PrisonActorStateUpdateVars {
    /* 0x00 */ u8 pad_00[0x700];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ f32 target[4];
    /* 0x720 */ f32 unk_720;
    /* 0x724 */ f32 aim_rate_724;
    /* 0x728 */ f32 unk_728;
    /* 0x72C */ f32 aim_rate_72C;
    /* 0x730 */ s32 route_730;
    /* 0x734 */ s32 route_734;
    /* 0x738 */ u8 pad_738[0x10];
    /* 0x748 */ s32 unk_748;
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 pad_754[0x10];
    /* 0x764 */ s32 unk_764;
    /* 0x768 */ u8 pad_768[0x8];
    /* 0x770 */ s16 unk_770;
    /* 0x772 */ u8 pad_772[0x8];
    /* 0x77A */ s16 unk_77A;
    /* 0x77C */ s16 reverse;
} PrisonActorStateUpdateVars;

extern float g_protopet_distance_threshold __attribute__((sda));

/* Resets the moby's scale when its model says so, then lets it fall or die. */
void protopet_holder_update_pal(char *moby)
{
    Moby *self = moby;
    AranosPrisonGuardVars *vars;
    Moby *child_model;
    Impact *child;

    vars = self->pvars;
    child = (char *)moby_get_hit(moby, 0x10000, 1);
    if (child != 0) {
        child_model = child->source;
        if ((char *)child_model != 0 && child_model->oclass == MOBY_CLASS_PROTOPET) {
            if (self->in_view == 0)
                child->damage = 0.0f;
            else
                child->damage = 1.0f;
        }
    }
    moby_apply_damage_to_object(self, (u8 *)vars + 0x60, 0);
    if (vars->info.health <= 0.0f) {
        part_spawn_explosion_with_sparks(self, self->position, -1, 1.0f, 13.0f);
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    } else if (self->position[2] < g_protopet_distance_threshold) {
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    }
}

extern void actor_aim_at_target(void *, void *);
extern int actor_group_has_active_non_tourist(void *);

extern Moby *g_moby_pool_start_l14;
extern Cuboid *g_cuboids_l14;
extern int g_enemy_random_timer_max __attribute__((sda));
extern int g_enemy_random_timer_period __attribute__((sda));
extern int g_enemy_random_chance_range __attribute__((sda));

/*
 * Updates the actor's animation, movement phases and hit response.
 * prison_actor_state_update_pal, the PAL copy of UpdatePrisonActorState: the same C, where the animation blend
 * of 10 frames becomes 8, the four rates passed to moby_set_controller_speed_limits are rescaled for 50 Hz, and the
 * idle timer's limit g_enemy_random_timer_max is scaled by 5/6.
 */
void prison_actor_state_update_pal(Moby *moby)
{
    PrisonActorStateUpdateVars *vars = moby->pvars;
    float target[4];
    unsigned long flags;
    switch (moby->state) {
    case 0:
        break;
    case PRISON_GUARD_STANDS:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(moby, math_random_int_below(2) + 1, 0, 8);
        }
        break;
    case PRISON_GUARD_PICKS_NEXT:
        if (moby_enters_state(moby)) {
            float turn_rate = vars->unk_720;
            float aim_rate = vars->aim_rate_724;
            moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-6f,
                aim_rate * 0.0003490659f);
            if (moby->next_seq != math_random_int_below(4) + 6)
                anim_start_blended(moby, math_random_int_below(4) + 6, 0, 8);
            vars->unk_770 = 0;
        } else if (path_advance(moby, vars->point, vars->route_730, &vars->unk_770, 0, 2.0f)) {
            moby_set_state(moby, PRISON_GUARD_WANDERS, -1);
        }
        break;
    case PRISON_GUARD_WANDERS:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 8);
            moby->command = 0;
            moby->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
        } else {
            qcopy_nc(target, (void *)g_moby_pool_start_l14[vars->unk_748].position);
            target[2] += 0.3f;
            actor_aim_at_target(moby, g_moby_pool_start_l14[vars->unk_748].position);
            if (moby->command == 0 && moby->state_time > PAL_FRAMES(g_enemy_random_timer_max)) {
                moby->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
                if (math_random_int_below(5) != 0 && moby->next_seq != 5)
                    anim_start_blended(moby, 5, 0, 8);
            }
            if (moby->command == 1 && (moby->anim_flags & MOBY_ANIM_ENDED))
                moby_set_state(moby, PRISON_GUARD_WANDERS, -1);
        }
        break;
    case PRISON_GUARD_BACKS_AWAY:
        if (moby_enters_state(moby)) {
            switch (moby->command = math_random_int_below(2)) {
            case 0:
                if (moby->next_seq != 4)
                    anim_start_blended(moby, 4, 0, 8);
                break;
            case 1:
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 8);
                break;
            }
        }
        if (vars->unk_764 != -1)
            actor_aim_at_target(moby, g_cuboids_l14[vars->unk_764].position);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, PRISON_GUARD_WANDERS_ALERT, PRISON_GUARD_FIGHTS);
        break;
    case PRISON_GUARD_WANDERS_ALERT:
        if (moby_enters_state(moby)) {
            moby->command = 0;
            if (moby->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(moby, math_random_int_below(2) + 10, 0, 8);
        } else {
            if (moby->command == 0 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (vars->route_734 != -1) {
                    float turn_rate, aim_rate;
                    moby->command = 1;
                    turn_rate = vars->unk_728;
                    aim_rate = vars->aim_rate_72C;
                    moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                        turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-6f,
                        aim_rate * 0.0003490659f);
                    if (moby->next_seq != math_random_int_below(2) + 14)
                        anim_start_blended(moby, math_random_int_below(2) + 14, 0, 8);
                    vars->unk_770 = path_measure_moby_against_entry(moby->position, vars->route_734, 0.0f);
                } else {
                    moby->command = 2;
                }
            } else if (moby->command == 1) {
                path_advance(moby, vars->point, vars->route_734, &vars->unk_770, vars->reverse, 1.0f);
                if (moby->state_time % g_enemy_random_timer_period == 0 && math_random_int_below(g_enemy_random_chance_range) == 0) {
                    moby->command = 2;
                    if (moby->next_seq != math_random_int_below(2) + 12)
                        anim_start_blended(moby, math_random_int_below(2) + 12, 0, 8);
                }
            } else if (moby->command == 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (actor_group_has_active_non_tourist(moby))
                    moby_set_state(moby, PRISON_GUARD_WANDERS_ALERT, -1);
                else
                    moby_set_state(moby, PRISON_GUARD_STANDS, -1);
            }
        }
        break;
    case PRISON_GUARD_LOOKS_AROUND:
        if (moby_enters_state(moby)) {
            moby->command = 0;
            if (moby->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(moby, math_random_int_below(2) + 10, 0, 8);
        } else {
            if (moby->command == 0 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                float turn_rate, aim_rate;
                moby->command = 1;
                turn_rate = vars->unk_728;
                aim_rate = vars->aim_rate_72C;
                moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                    turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-6f,
                    aim_rate * 0.0003490659f);
                if (moby->next_seq != math_random_int_below(2) + 14)
                    anim_start_blended(moby, math_random_int_below(2) + 14, 0, 8);
            } else if (moby->command == 1) {
                qcopy(vars->point, g_hero.motion.pos);
                if (vec_distance_xy(moby->position, vars->point) < vars->unk_74C && moby->in_view) {
                    moby->command = 2;
                    if (moby->next_seq != math_random_int_below(2) + 12)
                        anim_start_blended(moby, math_random_int_below(2) + 12, 0, 8);
                }
            } else if (moby->command == 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                moby_set_state(moby, PRISON_GUARD_LOOKS_AROUND, -1);
            }
        }
        break;
    case PRISON_GUARD_TURNS_AROUND:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 14)
                anim_start_blended(moby, math_random_int_below(2) + 14, 0, 8);
        }
        ComputeRegionRouteHeading(moby->position, vars->target, (char *)vars + 0x768, (char *)vars + 0x200,
            vars->unk_750, (char *)vars + 0x75C, (char *)vars + 0x760, 0.0f, 0.4f);
        qcopy(vars->point, vars->target);
        vars->unk_77A = 1;
        if (vec_distance_xy(moby->position, vars->target) < 0.2f)
            moby_set_state(moby, PRISON_GUARD_STANDS, PRISON_GUARD_IS_ALERT);
        break;
    case PRISON_GUARD_NOTICES:
        flags = moby_dispatch_action_by_kind(moby, (char *)vars + 0x60);
        if ((moby->seq == 0x12 && math_random_int_below(30) == 0) || ((flags & 1UL) == 1UL)) {
            SetDeathBits(moby, 0, 3);
            DeleteMoby(moby);
        } else if ((flags & 2UL) == 2UL) {
            moby_set_state(moby, moby->prev_state, 2);
        }
        break;
    }
}
