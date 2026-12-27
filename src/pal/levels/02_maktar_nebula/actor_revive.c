#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "pvars/combat_actor.h"
#include "structs/moby.h"

/* Sets the actor up: re-registers its sub-objects and arms its effects. */
void actor_revive_pal(Moby *actor, int value) {
    CombatActorVars *state = actor->pvars;
    int i;

    state->info.health = (float)state->info.max_health;
    state->reaction.flags = 0;
    moby_set_controller_speed_limits(actor, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
    moby_set_state(actor, COMBAT_ACTOR_STANDS, 0);
    actor->collision = actor->pclass->collision;
    state->reaction.phase = 0;
    actor->in_view = 1;
    actor->death_count = 0;
    actor->flags = (actor->flags | 0x1000) & 0xFFB8;
    {
        Moby **slot = state->parts;

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                (*slot)->flags &= 0xFFFE;
                (*slot)->in_view = 1;
                (*slot)->collision = (*slot)->pclass->collision;
            }
            slot++;
        }
    }
    {
        short flag = state->reaction.fade.timer;

        state->state_frames = value;
        state->has_attack_turn = 0;
        if (flag != 0) {
            state->reaction.fade.timer = 0;
            set_moby_color(actor, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                          state->reaction.fade.normal[2]);
            state->reaction.fade.goes_back = 1;
        }
    }
}

extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);
extern void arena_give_back_attack_turn_l02(Moby *, int);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Tears the actor down: stops its effect, clears its sub-objects, resets flags. */
void actor_tear_down_pal(Moby *actor) {
    CombatActorVars *state = actor->pvars;
    char buffer[0x10];
    int i;

    if (state->has_attack_turn == 1)
        arena_give_back_attack_turn_l02(actor->parent, 0xB22);
    state->has_attack_turn = 0;
    state->aim_moby = 0;
    state->reaction.phase = 0;
    state->info.morph = 1;
    if (actor->in_view != 0) {
        SpawnExplosion_pal(actor->position, 0, 0x1E, 5, 5, 5, 0x2D, 1, 0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, actor, 0xC3E);
        vec_random_direction(buffer, PAL_SPEED(PER_SEC(2)), PAL_SPEED(PER_SEC(5)));
        FastVecAdd(buffer, buffer, state->reaction.velocity);
        part_spawn_masked_debris_pal(actor, 0x7F, buffer, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    {
        Moby **slot = state->parts;

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                (*slot)->flags |= 1;
                (*slot)->in_view = 0;
                (*slot)->collision = 0;
            }
            slot++;
        }
    }
    anim_start_blended_pal(actor, 0, 0, 3);
    func_PAL_002A0F68(actor);
    moby_set_state(actor, 1, 0);
    actor->in_view = 0;
    actor->collision = 0;
    actor->flags =
        (actor->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
