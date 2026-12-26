#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarActorRecordVars {
    /* 0x00 */ u8 pad_00[0x4C4];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ u8 pad_4C8[0x8];
    /* 0x4D0 */ s32 unk_4D0;
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ s32 unk_4D8;
} MaktarActorRecordVars;

extern void mat_build_rotation_from_angles(void *, float *);

/* Advance the four-slot history and capture the attached object position. */
void actor_record_position_history(Moby *actor) {
    MaktarActorRecordVars *state = actor->pvars;

    state->unk_4D8 = 0;
    state->unk_4D4 = (state->unk_4D4 + 1) % 4;
    if (state->unk_4D0 < 4)
        (state->unk_4D0)++;
    mat_build_rotation_from_angles((char *)state + (state->unk_4D4 * 16 + 0x3A0), actor->rot);
    if (state->unk_4C4 != 0)
        qcopy((char *)state + state->unk_4D4 * 16 + 0x2A0,
              (char *)(state->unk_4C4 + 0x10));
}
