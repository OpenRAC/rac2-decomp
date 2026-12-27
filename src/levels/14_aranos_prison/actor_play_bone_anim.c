/* actor_play_bone_anim: a file of its own, because its switch table is not beside that of help_prompt_update.c. */
#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

typedef struct AranosActorPlayVars {
    /* 0x000 */ u8 pad_000[0x700];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ u8 pad_710[0x30];
    /* 0x740 */ f32 unk_740;
    /* 0x744 */ f32 unk_744;
    /* 0x748 */ u8 pad_748[0x20];
    /* 0x768 */ f32 unk_768;
    /* 0x76C */ u8 pad_76C[0xA];
    /* 0x776 */ s16 unk_776;
    /* 0x778 */ u8 pad_778[0x2];
    /* 0x77A */ s16 unk_77A;
} AranosActorPlayVars;

/* Dispatches on the owner's animation step and plays the matching bone animation. */
void actor_play_bone_anim(Moby *object)
{
    AranosActorPlayVars *state;
    unsigned int sel;

    sel = object->seq - 1;
    state = object->pvars;
    switch (sel) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
        if (state->unk_776 != 0) {
            moby_step_at_own_position_factor(object, state->unk_744);
        } else {
            moby_step_at_own_position(object);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        if (state->unk_77A != 0) {
            moby_step_controller(object, state->point, state->unk_768);
        } else {
            moby_turn_toward_target_and_step(object, state->point, state->unk_740);
        }
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    default:
            return;
    }
}
