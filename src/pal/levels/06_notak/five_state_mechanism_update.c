#include "common.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/five_mechanism.h"
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);

/* The object runs through five states. */
void five_state_mechanism_update_pal(char *obj)
{
    Moby *moby = obj;
    FiveMechanismVars *state;
    unsigned int state_index;

    state_index = moby->state;
    state = moby->pvars;
    switch (state_index) {
    case 0:
            moby->state = 1;
            state->unk_00 = 0x4E2;
            return;
    case 1:
            if (moby->command == 0)
                return;
            moby->state = 2;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0);
            moby->collision = 0;
            return;
    case 2:
            if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0)
                return;
            moby->state = 3;
            if (moby->next_seq == 2)
                return;
            anim_start_blended_pal(moby, 2, 0, 0);
            return;
    case 3:
            if (fast_dec_word_timer(state) == 0)
                return;
            moby->state = 4;
            if (moby->next_seq == 3)
                return;
            anim_start_blended_pal(moby, 3, 0, 0);
            return;
    case 4:
            if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0)
                return;
            moby->state = 1;
            if (moby->next_seq == 0)
                goto tail;
            anim_start_blended_pal(moby, 0, 0, 0);
        tail:
            moby->collision = moby->pclass->collision;
            state->unk_00 = 0x4E2;
            moby_set_byte_on_group(moby->group, 0);
            return;
            return;
    default:
                return;
    }
}

extern int moby_l01_turn_toward_target_pal();
extern int moby_turn_toward_target_and_step_pal(float);

/* Starts or stops the actor's glow effect. */
int actor_set_glow_effect_pal(Moby *obj, int unused, int glow_mode)
{
    NotakWanderingCreatureVars *state = obj->pvars;
    int result;

    if (glow_mode == 0) {
        result = moby_l01_turn_toward_target_pal();
    } else {
        result = moby_turn_toward_target_and_step_pal(state->group_side);
    }
    return result;
}
