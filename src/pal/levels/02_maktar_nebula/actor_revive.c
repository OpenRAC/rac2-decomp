#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "pvars/combat_actor.h"
#include "structs/moby.h"

extern u8 g_actor_match_key;

/* Sets the actor up: re-registers its sub-objects and arms its effects. */
void actor_revive_pal(Moby *moby, int wave_threshold) {
    CombatActorVars *state = moby->pvars;
    int i;

    state->info.health = (float)state->info.max_health;
    state->reaction.flags = 0;
    moby_set_controller_speed_limits((u8 *)moby, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)),
                  PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    state->reaction.phase = 0;
    moby->in_view = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    {
        char **slot = (char **)((char *)state + 0x4C0);

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                *(u16 *)(*slot + 0x34) &= 0xFFFE;
                *(u8 *)(*slot + 0x31) = 1;
                *(int *)(*slot + 0x98) = *(int *)(*(int *)(*slot + 0x24) + 0x10);
            }
            slot++;
        }
    }
    {
        short flag = state->reaction.fade.timer;

        state->state_frames = wave_threshold;
        state->unk_4EA = 0;
        if (flag != 0) {
            state->reaction.fade.timer = 0;
            set_moby_color(moby, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                          state->reaction.fade.normal[2]);
            state->reaction.fade.goes_back = 1;
        }
    }
}

extern void actor_tear_down(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);
extern void IncrementMaktarTypeCounter(int, int);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Tears the actor down: stops its effect, clears its sub-objects, resets flags. */
void actor_tear_down_pal(Moby *moby) {
    CombatActorVars *state = moby->pvars;
    char buffer[0x10];
    int i;

    if (state->unk_4EA == 1)
        IncrementMaktarTypeCounter((int)moby->parent, 0xB22);
    state->unk_4EA = 0;
    state->aim_moby = 0;
    state->reaction.phase = 0;
    state->info.morph = 1;
    if (moby->in_view != 0) {
        SpawnExplosion_pal(moby->position, 0, 0x1E, 5, 5, 5, 0x2D, 1, 0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
        vec_random_direction(buffer, PAL_SPEED(PER_SEC(2)), PAL_SPEED(PER_SEC(5)));
        FastVecAdd(buffer, buffer, state->reaction.velocity);
        part_spawn_masked_debris_pal(moby, 0x7F, buffer, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    {
        char **slot = (char **)(&state->target_4C0);

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                *(unsigned short *)(*slot + 0x34) |= 1;
                *(unsigned char *)(*slot + 0x31) = 0;
                *(int *)(*slot + 0x98) = 0;
            }
            slot++;
        }
    }
    anim_start_blended_pal(moby, 0, 0, 3);
    func_PAL_002A0F68(moby);
    moby_set_state(moby, 1, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags =
        (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
