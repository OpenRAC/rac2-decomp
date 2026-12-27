#include "common.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/five_mechanism.h"
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);

/* The object runs through five states. */
void five_state_mechanism_update_pal(char *moby)
{
    Moby *obj = moby;
    FiveMechanismVars *vars;
    unsigned int step;

    step = obj->state;
    vars = obj->pvars;
    switch (step) {
    case 0:
            obj->state = 1;
            vars->unk_00 = 0x4E2;
            return;
    case 1:
            if (obj->command == 0)
                return;
            obj->state = 2;
            if (obj->next_seq != 1)
                anim_start_blended_pal(obj, 1, 0, 0);
            obj->collision = 0;
            return;
    case 2:
            if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
                return;
            obj->state = 3;
            if (obj->next_seq == 2)
                return;
            anim_start_blended_pal(obj, 2, 0, 0);
            return;
    case 3:
            if (fast_dec_word_timer(vars) == 0)
                return;
            obj->state = 4;
            if (obj->next_seq == 3)
                return;
            anim_start_blended_pal(obj, 3, 0, 0);
            return;
    case 4:
            if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
                return;
            obj->state = 1;
            if (obj->next_seq == 0)
                goto tail;
            anim_start_blended_pal(obj, 0, 0, 0);
        tail:
            obj->collision = obj->pclass->collision;
            vars->unk_00 = 0x4E2;
            moby_set_group_command(obj->group, 0);
            return;
            return;
    default:
                return;
    }
}

extern int moby_turn_toward_target_l01_pal();
extern int moby_turn_toward_target_and_step_pal(float);

/* Starts or stops the actor's glow effect. */
int actor_set_glow_effect_pal(Moby *moby, int unused, int mode)
{
    NotakWanderingCreatureVars *vars = moby->pvars;
    int result;

    if (mode == 0) {
        result = moby_turn_toward_target_l01_pal();
    } else {
        result = moby_turn_toward_target_and_step_pal(vars->group_side);
    }
    return result;
}
