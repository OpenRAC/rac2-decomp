#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePrisonActorStateVars {
    /* 0x00 */ u8 pad_00[0x700];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ f32 target[4];
    /* 0x720 */ f32 unk_720;
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ f32 unk_728;
    /* 0x72C */ f32 unk_72C;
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
} UpdatePrisonActorStateVars;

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
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);

extern char *g_moby_l14_pool;
extern char *g_platform_projection_table;
extern int g_enemy_random_timer_max __attribute__((sda));
extern int g_enemy_random_timer_period __attribute__((sda));
extern int g_enemy_random_chance_range __attribute__((sda));

/* Updates the actor's animation, movement phases and hit response. */
void UpdatePrisonActorState(Moby *self)
{
    UpdatePrisonActorStateVars *state = self->pvars;
    float target[4];
    unsigned long flags;
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(self, math_random_int_below(2) + 1, 0, 10);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            float a = state->unk_720;
            float b = state->unk_724;
            moby_set_controller_speed_limits(self, (a + a) * 0.00027777778450399637f,
                a * 0.01666666753590107f, (b + b) * 4.848137450608192e-06f,
                b * 0.0002908882452175021f);
            if (self->next_seq != math_random_int_below(4) + 6)
                anim_start_blended(self, math_random_int_below(4) + 6, 0, 10);
            state->unk_770 = 0;
        } else if (path_advance(self, state->point, state->route_730, &state->unk_770, 0, 2.0f)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != 1)
                anim_start_blended(self, 1, 0, 10);
            self->command = 0;
            self->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
        } else {
            qcopy_nc(target, (void *)((state->unk_748 << 8) + (unsigned int)g_moby_l14_pool + 0x10));
            target[2] += 0.3f;
            actor_aim_at_target(self, g_moby_l14_pool + (state->unk_748 << 8) + 0x10);
            if (self->command == 0 && self->state_time > g_enemy_random_timer_max) {
                self->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
                if (math_random_int_below(5) != 0 && self->next_seq != 5)
                    anim_start_blended(self, 5, 0, 10);
            }
            if (self->command == 1 && (self->anim_flags & MOBY_ANIM_ENDED))
                moby_set_state(self, 2, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(self)) {
            switch (self->command = math_random_int_below(2)) {
            case 0:
                if (self->next_seq != 4)
                    anim_start_blended(self, 4, 0, 10);
                break;
            case 1:
                if (self->next_seq != 3)
                    anim_start_blended(self, 3, 0, 10);
                break;
            }
        }
        if (state->unk_764 != -1)
            actor_aim_at_target(self, g_platform_projection_table + (state->unk_764 << 7) + 0x30);
        if (self->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(self, 5, 2);
        break;
    case 5:
        if (flag_set_first_pending(self)) {
            self->command = 0;
            if (self->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(self, math_random_int_below(2) + 10, 0, 10);
        } else {
            if (self->command == 0 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                if (state->route_734 != -1) {
                    float a, b;
                    self->command = 1;
                    a = state->unk_728;
                    b = state->unk_72C;
                    moby_set_controller_speed_limits(self, (a + a) * 0.00027777778450399637f,
                        a * 0.01666666753590107f, (b + b) * 4.848137450608192e-06f,
                        b * 0.0002908882452175021f);
                    if (self->next_seq != math_random_int_below(2) + 14)
                        anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
                    state->unk_770 = path_measure_moby_against_entry(self->position, state->route_734, 0.0f);
                } else {
                    self->command = 2;
                }
            } else if (self->command == 1) {
                path_advance(self, state->point, state->route_734, &state->unk_770, state->reverse, 1.0f);
                if (self->state_time % g_enemy_random_timer_period == 0 && math_random_int_below(g_enemy_random_chance_range) == 0) {
                    self->command = 2;
                    if (self->next_seq != math_random_int_below(2) + 12)
                        anim_start_blended(self, math_random_int_below(2) + 12, 0, 10);
                }
            } else if (self->command == 2 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                if (actor_group_has_active_non_tourist(self))
                    moby_set_state(self, 5, -1);
                else
                    moby_set_state(self, 1, -1);
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(self)) {
            self->command = 0;
            if (self->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(self, math_random_int_below(2) + 10, 0, 10);
        } else {
            if (self->command == 0 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                float a, b;
                self->command = 1;
                a = state->unk_728;
                b = state->unk_72C;
                moby_set_controller_speed_limits(self, (a + a) * 0.00027777778450399637f,
                    a * 0.01666666753590107f, (b + b) * 4.848137450608192e-06f,
                    b * 0.0002908882452175021f);
                if (self->next_seq != math_random_int_below(2) + 14)
                    anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
            } else if (self->command == 1) {
                qcopy(state->point, g_hero.motion.pos);
                if (vec_distance_xy(self->position, state->point) < state->unk_74C && self->in_view) {
                    self->command = 2;
                    if (self->next_seq != math_random_int_below(2) + 12)
                        anim_start_blended(self, math_random_int_below(2) + 12, 0, 10);
                }
            } else if (self->command == 2 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 7:
        if (flag_set_first_pending(self)) {
            if (self->next_seq != math_random_int_below(2) + 14)
                anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
        }
        ComputeRegionRouteHeading(self->position, state->target, (char *)state + 0x768, (char *)state + 0x200,
            state->unk_750, (char *)state + 0x75C, (char *)state + 0x760, 0.0f, 0.4f);
        qcopy(state->point, state->target);
        state->unk_77A = 1;
        if (vec_distance_xy(self->position, state->target) < 0.2f)
            moby_set_state(self, 1, 1);
        break;
    case 8:
        flags = moby_dispatch_action_by_kind(self, (char *)state + 0x60);
        if ((self->seq == 0x12 && math_random_int_below(30) == 0) || ((flags & 1UL) == 1UL)) {
            SetDeathBits(self, 0, 3);
            DeleteMoby(self);
        } else if ((flags & 2UL) == 2UL) {
            moby_set_state(self, self->prev_state, 2);
        }
        break;
    }
}
