#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/math.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePrisonActorStateVars {
    /* 0x000 */ u8 pad_000[0x60];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 pad_110[0xF0];
    /* 0x200 */ u8 route_nodes[0x400];
    /* 0x600 */ u8 pad_600[0x100];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ f32 target[4];
    /* 0x720 */ f32 walk_speed;
    /* 0x724 */ f32 walk_turn_speed;
    /* 0x728 */ f32 run_speed;
    /* 0x72C */ f32 run_turn_speed;
    /* 0x730 */ s32 route_730;
    /* 0x734 */ s32 route_734;
    /* 0x738 */ u8 pad_738[0x10];
    /* 0x748 */ s32 watched_moby;
    /* 0x74C */ f32 stop_distance;
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 pad_754[0x8];
    /* 0x75C */ s32 route_state_a;
    /* 0x760 */ s32 route_state_b;
    /* 0x764 */ s32 aim_cuboid;
    /* 0x768 */ f32 heading;
    /* 0x76C */ u8 pad_76C[0x4];
    /* 0x770 */ s16 path_progress;
    /* 0x772 */ u8 pad_772[0x8];
    /* 0x77A */ s16 unk_77A;
    /* 0x77C */ s16 reverse;
} UpdatePrisonActorStateVars;

extern void actor_aim_at_target(void *, void *);
extern int actor_group_has_active_non_tourist(void *);

extern Moby *g_moby_pool_start_l14;
extern Cuboid *g_cuboids_l14;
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
        if (moby_enters_state(self)) {
            if (self->next_seq != math_random_int_below(2) + 1)
                anim_start_blended(self, math_random_int_below(2) + 1, 0, 10);
        }
        break;
    case 3:
        if (moby_enters_state(self)) {
            float a = state->walk_speed;
            float b = state->walk_turn_speed;
            moby_set_controller_speed_limits(self, (a + a) * PER_SEC_SQ(1),
                a * PER_SEC(1), (b + b) * DEG_PER_SEC_SQ(1),
                b * DEG_PER_SEC(1));
            if (self->next_seq != math_random_int_below(4) + 6)
                anim_start_blended(self, math_random_int_below(4) + 6, 0, 10);
            state->path_progress = 0;
        } else if (path_advance(self, state->point, state->route_730, &state->path_progress, 0, 2.0f)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(self)) {
            if (self->next_seq != 1)
                anim_start_blended(self, 1, 0, 10);
            self->command = 0;
            self->state_time = math_random_int_below(g_enemy_random_timer_max >> 1);
        } else {
            qcopy_nc(target, (void *)g_moby_pool_start_l14[state->watched_moby].position);
            target[2] += 0.3f;
            actor_aim_at_target(self, g_moby_pool_start_l14[state->watched_moby].position);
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
        if (moby_enters_state(self)) {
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
        if (state->aim_cuboid != -1)
            actor_aim_at_target(self, g_cuboids_l14[state->aim_cuboid].position);
        if (self->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(self, 5, 2);
        break;
    case 5:
        if (moby_enters_state(self)) {
            self->command = 0;
            if (self->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(self, math_random_int_below(2) + 10, 0, 10);
        } else {
            if (self->command == 0 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                if (state->route_734 != -1) {
                    float a, b;
                    self->command = 1;
                    a = state->run_speed;
                    b = state->run_turn_speed;
                    moby_set_controller_speed_limits(self, (a + a) * PER_SEC_SQ(1),
                        a * PER_SEC(1), (b + b) * DEG_PER_SEC_SQ(1),
                        b * DEG_PER_SEC(1));
                    if (self->next_seq != math_random_int_below(2) + 14)
                        anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
                    state->path_progress = path_measure_moby_against_entry(self->position, state->route_734, 0.0f);
                } else {
                    self->command = 2;
                }
            } else if (self->command == 1) {
                path_advance(self, state->point, state->route_734, &state->path_progress, state->reverse, 1.0f);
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
        if (moby_enters_state(self)) {
            self->command = 0;
            if (self->next_seq != math_random_int_below(2) + 10)
                anim_start_blended(self, math_random_int_below(2) + 10, 0, 10);
        } else {
            if (self->command == 0 && (self->anim_flags & MOBY_ANIM_ENDED)) {
                float a, b;
                self->command = 1;
                a = state->run_speed;
                b = state->run_turn_speed;
                moby_set_controller_speed_limits(self, (a + a) * PER_SEC_SQ(1),
                    a * PER_SEC(1), (b + b) * DEG_PER_SEC_SQ(1),
                    b * DEG_PER_SEC(1));
                if (self->next_seq != math_random_int_below(2) + 14)
                    anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
            } else if (self->command == 1) {
                qcopy(state->point, g_hero.motion.pos);
                if (vec_distance_xy(self->position, state->point) < state->stop_distance && self->in_view) {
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
        if (moby_enters_state(self)) {
            if (self->next_seq != math_random_int_below(2) + 14)
                anim_start_blended(self, math_random_int_below(2) + 14, 0, 10);
        }
        ComputeRegionRouteHeading(self->position, state->target, &state->heading, state->route_nodes,
            state->unk_750, &state->route_state_a, &state->route_state_b, 0.0f, 0.4f);
        qcopy(state->point, state->target);
        state->unk_77A = 1;
        if (vec_distance_xy(self->position, state->target) < 0.2f)
            moby_set_state(self, 1, 1);
        break;
    case 8:
        flags = moby_update_hit_reaction(self, &state->reaction);
        if ((self->seq == 0x12 && math_random_int_below(30) == 0) || ((flags & 1UL) == 1UL)) {
            SetDeathBits(self, 0, 3);
            DeleteMoby(self);
        } else if ((flags & 2UL) == 2UL) {
            moby_set_state(self, self->prev_state, 2);
        }
        break;
    }
}
