#include "common.h"
#include "structs/moby.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "structs/pair_game_node.h"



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

        record->parent = owner;
        record->update_dist = 0xFF;
        record->command = (unsigned char)player;
        *dest = *(VecQuad *)position;
        *src = *(VecQuad *)velocity;
        moby_set_state(record, 2, -1);
    }
    return record;
}
