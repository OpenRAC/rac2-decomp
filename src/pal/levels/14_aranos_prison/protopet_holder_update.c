#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
extern void *moby_get_hit(char *a0, int a1, int a2);
extern int moby_apply_damage_to_object(char *a0, char *a1, int a2);
extern void part_spawn_explosion_with_sparks(char *a0, char *a1, float f12, float f13, int a2);
extern void SetDeathBits(char *a0, int a1, int a2);
extern void DeleteMoby(char *a0);

/* Resets the moby's scale when its model says so, then lets it fall or die. */
void protopet_holder_update_pal(char *moby)
{
    Moby *self = moby;
    char *vars;
    char *target_moby;
    char *slot;

    vars = self->pvars;
    slot = (char *)moby_get_hit(moby, 0x10000, 1);
    if (slot != 0) {
        target_moby = *(char **)(slot + 0x20);
        if (target_moby != 0 && *(short *)(target_moby + 0xAA) == 0xB69) {
            if (self->in_view == 0)
                *(float *)(slot + 0x2C) = 0.0f;
            else
                *(float *)(slot + 0x2C) = 1.0f;
        }
    }
    moby_apply_damage_to_object(self, vars + 0x60, 0);
    if (*(float *)(vars + 0x20) <= 0.0f) {
        part_spawn_explosion_with_sparks(self, self->position, 1.0f, 13.0f, -1);
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    } else if (self->position[2] < g_protopet_distance_threshold) {
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
    }
}

extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int path_advance(void *, void *, int, void *, int, float);
extern void actor_aim_at_target(void *, void *);
extern int actor_group_has_active_non_tourist(void *);
extern int path_measure_moby_against_entry(void *, int, float);
extern float vec_distance_xy(void *, void *);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *, float, float);
extern unsigned long moby_dispatch_action_by_kind(void *, void *);

extern char *g_moby_l14_pool;
extern char *g_platform_projection_table;
extern int g_enemy_random_timer_max __attribute__((sda));
extern int g_enemy_random_timer_period __attribute__((sda));
extern int g_enemy_random_chance_range __attribute__((sda));

/*
 * Updates the actor's animation, movement phases and hit response.
 * func_PAL_L14_004288B0, the PAL copy of func_L14_00423358: the same C, where the animation blend
 * of 10 frames becomes 8, the four rates passed to func_002B60B0 are rescaled for 50 Hz, and the
 * idle timer's limit D_L14_001B16B4 is scaled by 5/6.
 */
void prison_actor_state_update_pal(Moby *moby)
{
    PrisonActorStateUpdateVars *vars = moby->pvars;
    float target[4];
    unsigned long flags;
    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(moby, math_random_int_below(2) + 1, 0, 8);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            float turn_rate = vars->unk_720;
            float aim_rate = vars->aim_rate_724;
            moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-06f,
                aim_rate * 0.0003490659f);
            if (moby->next_seq != math_random_int_below(4) + 6)
                anim_start_blended(moby, math_random_int_below(4) + 6, 0, 8);
            vars->unk_770 = 0;
        } else if (path_advance(moby, vars->point, vars->route_730, &vars->unk_770, 0, 2.0f)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 8);
            moby->command = 0;
            moby->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
        } else {
            qcopy_nc(target, (void *)((vars->unk_748 << 8) + (unsigned int)g_moby_l14_pool + 0x10));
            target[2] += 0.3f;
            actor_aim_at_target(moby, g_moby_l14_pool + (vars->unk_748 << 8) + 0x10);
            if (moby->command == 0 && moby->state_time > ((s32)(g_enemy_random_timer_max) * 5 + 2) / 6) {
                moby->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
                if (math_random_int_below(5) != 0 && moby->next_seq != 5)
                    anim_start_blended(moby, 5, 0, 8);
            }
            if (moby->command == 1 && (moby->anim_flags & 2))
                moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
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
            actor_aim_at_target(moby, g_platform_projection_table + (vars->unk_764 << 7) + 0x30);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 5, 2);
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            moby->command = 0;
            if (moby->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(moby, math_random_int_below(2) + 10, 0, 8);
        } else {
            if (moby->command == 0 && (moby->anim_flags & 2)) {
                if (vars->route_734 != -1) {
                    float turn_rate, aim_rate;
                    moby->command = 1;
                    turn_rate = vars->unk_728;
                    aim_rate = vars->aim_rate_72C;
                    moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                        turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-06f,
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
            } else if (moby->command == 2 && (moby->anim_flags & 2)) {
                if (actor_group_has_active_non_tourist(moby))
                    moby_set_state(moby, 5, -1);
                else
                    moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(moby)) {
            moby->command = 0;
            if (moby->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(moby, math_random_int_below(2) + 10, 0, 8);
        } else {
            if (moby->command == 0 && (moby->anim_flags & 2)) {
                float turn_rate, aim_rate;
                moby->command = 1;
                turn_rate = vars->unk_728;
                aim_rate = vars->aim_rate_72C;
                moby_set_controller_speed_limits(moby, (turn_rate + turn_rate) * 0.00040000002f,
                    turn_rate * 0.020000001f, (aim_rate + aim_rate) * 6.981318e-06f,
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
            } else if (moby->command == 2 && (moby->anim_flags & 2)) {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 7:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 14)
                anim_start_blended(moby, math_random_int_below(2) + 14, 0, 8);
        }
        ComputeRegionRouteHeading(moby->position, vars->target, (char *)vars + 0x768, (char *)vars + 0x200,
            vars->unk_750, (char *)vars + 0x75C, (char *)vars + 0x760, 0.0f, 0.4f);
        qcopy(vars->point, vars->target);
        vars->unk_77A = 1;
        if (vec_distance_xy(moby->position, vars->target) < 0.2f)
            moby_set_state(moby, 1, 1);
        break;
    case 8:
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
