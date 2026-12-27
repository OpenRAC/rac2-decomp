#include "common.h"
#include "structs/moby.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/moby.h"


/* The record the level allocates: the first quadword copy lands at +0x10, the
   second in the sub-object the +0x68 field points to. */
typedef struct NODE {
    char pad0[0x8];
    int f08;
    int f0C;
    char pad1[0x24 - 0x10];
    int f24;
    int f28;
    int f2C;
    unsigned char f30;
    char pad2[0x40 - 0x31];
    int f40;
    char pad3[0x68 - 0x44];
    void *f68;
    char pad4[0xB8 - 0x6C];
    int fB8;
    unsigned char fBC;
} NODE;

/* The quadword copy profile (-frac2-qcopy -frac2-qcopy-barrier) keeps both
   addresses in registers and groups the lq/sq pairs, as the retail does. */


/* Allocates the record, copies the two sixteen-byte blocks into it (the first at
   +0x10, the second in the sub-object its +0x68 field points to), fills its
   three fields and calls the level's helper. */
void *pair_game_spawn_shot(char *owner, void *position, void *velocity, void *player)
{
    Moby *record = CreateMoby(MOBY_CLASS_PAIR_GAME);

    if (record != 0) {
        VecQuad *dest = (VecQuad *)record->position;
        VecQuad *src = record->pvars;

        *(int *)&record->parent = owner;
        record->update_dist = 0xFF;
        record->command = (unsigned char)player;
        *dest = *(VecQuad *)position;
        *src = *(VecQuad *)velocity;
        moby_set_state(record, 2, -1);
    }
    return record;
}
