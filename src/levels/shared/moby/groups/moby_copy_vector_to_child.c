#include "names.h"
/* Copies the requested vector into the child record and returns its flags.
   The fourth helper slot is a deliberately unused address of a reserved 16-byte local. */
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
extern void *moby_get_vars_word_18(unsigned int);
extern void coll_move_resolve_collisions(char *,char *,void *,void *,int);
/* Stores a vector at +0xA0 of the moby's child record and resolves the moby's collisions from
   its current position. Returns the word at +0x94 of the record, or 8 when there is no record. */
int moby_copy_vector_to_child(char *object, Quad *value)
{
    char *child_record=(char *)moby_get_vars_word_18((unsigned int)object);
    Vector position, unused_out;
    int flags;
    if(child_record) {
        *(Quad *)(child_record+0xa0)=*value;
        position.q=*(Quad *)(object+0x10);
        coll_move_resolve_collisions(object,child_record,&position,&unused_out,0);
        flags=*(int *)(child_record+0x94);
    } else flags=8;
    return flags;
}
