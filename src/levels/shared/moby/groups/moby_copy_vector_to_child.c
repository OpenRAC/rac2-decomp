#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/collision.h"

extern MoveController *moby_get_move_controller(struct Moby *object);

/* Copies the requested vector into the child record and returns its flags.
   The fourth helper slot is a deliberately unused address of a reserved 16-byte local. */
/* Stores a vector at +0xA0 of the moby's child record and resolves the moby's collisions from
   its current position. Returns the word at +0x94 of the record, or 8 when there is no record. */
int moby_copy_vector_to_child(Moby *object, VecQuad *value)
{
    MoveController *child_record=(char *)moby_get_move_controller((unsigned int)object);
    Vec4 position, unused_out;
    int flags;
    if(child_record) {
        *(VecQuad *)child_record->velocity=*value;
        position.q=*(VecQuad *)object->position;
        coll_move_resolve_collisions(object,child_record,&position,&unused_out,0);
        flags=child_record->result;
    } else flags=8;
    return flags;
}
