#include "common.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/five_mechanism.h"
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern void *D_L06_002E1F00[];

/* The object runs through five states. The dispatch reads the level's own jump table (five
   words in the level's data at 0x2E1F00); `cases` only keeps the labels alive. */
void five_state_mechanism_update_pal(char *obj)
{
    static void *cases[5] = {&&c0, &&c1, &&c2, &&c3, &&c4};
    Moby *moby = obj;
    FiveMechanismVars *state;
    unsigned int state_index;

    state_index = moby->state;
    state = moby->pvars;
    if (state_index < 5)
        goto *D_L06_002E1F00[state_index];
    goto done;
c0:
    moby->state = 1;
    state->unk_00 = 0x4E2;
    goto done;
c1:
    if (moby->command == 0)
        goto done;
    moby->state = 2;
    if (moby->next_seq != 1)
        anim_start_blended_pal(moby, 1, 0, 0);
    moby->collision = 0;
    goto done;
c2:
    if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    moby->state = 3;
    if (moby->next_seq == 2)
        goto done;
    anim_start_blended_pal(moby, 2, 0, 0);
    goto done;
c3:
    if (fast_dec_word_timer(state) == 0)
        goto done;
    moby->state = 4;
    if (moby->next_seq == 3)
        goto done;
    anim_start_blended_pal(moby, 3, 0, 0);
    goto done;
c4:
    if ((moby->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    moby->state = 1;
    if (moby->next_seq == 0)
        goto tail;
    anim_start_blended_pal(moby, 0, 0, 0);
tail:
    moby->collision = moby->pclass->collision;
    state->unk_00 = 0x4E2;
    moby_set_byte_on_group(moby->group, 0);
    goto done;
done:
    return;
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
