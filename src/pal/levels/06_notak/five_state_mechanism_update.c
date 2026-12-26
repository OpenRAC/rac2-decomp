#include "include_asm.h"





#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorSetVars {
    /* 0x00 */ u8 pad_00[0x31C];
    /* 0x31C */ f32 unk_31C;
} NotakActorSetVars;

extern void moby_set_byte_on_group(int, int);
extern int fast_dec_word_timer(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void *D_L06_002E1F00[];

/* func_L06_00420080 is defined in L06_00420080.c. */


/* func_L06_00420548 is defined in L06_00420548-g.c. */

/* func_L06_00420740 is defined in L06_00420740.c. */

/* func_L06_00420AE8 is defined in L06_00420AE8-g8.c. */

/* The object runs through five states. The dispatch reads the level's own jump table (five
   words in the level's data at 0x2E1F00); `cases` only keeps the labels alive. */
void five_state_mechanism_update_pal(char *obj)
{
    static void *cases[5] = {&&c0, &&c1, &&c2, &&c3, &&c4};
    Moby *moby = obj;
    char *state;
    unsigned int state_index;

    state_index = moby->state;
    state = moby->pvars;
    if (state_index < 5)
        goto *D_L06_002E1F00[state_index];
    goto done;
c0:
    moby->state = 1;
    *(int *)state = 0x4E2;
    goto done;
c1:
    if (moby->unk_BC == 0)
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
    moby->collision = *(int *)((int)((u8 *)moby->pclass) + 0x10);
    *(int *)state = 0x4E2;
    moby_set_byte_on_group(moby->group, 0);
    goto done;
done:
    return;
}



extern int func_36C158();
extern int func_36C1B0(float);

/* Starts or stops the actor's glow effect. */
int actor_set_glow_effect_pal(Moby *obj, int unused, int glow_mode)
{
    NotakActorSetVars *state = obj->pvars;
    int result;

    if (glow_mode == 0) {
        result = func_36C158();
    } else {
        result = func_36C1B0(state->unk_31C);
    }
    return result;
}

