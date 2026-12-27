#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

#define FIELD(type,p,off) (*(type *)((char *)(p)+(off)))
/* Creates a small copy of the owner's object type that flies off with the given velocity. */
void door_spawn_debris_piece(u8 *owner,void *unused,Vec4 *velocity,s32 index)
{
    Moby *object=CreateMoby(FIELD(s16,owner,0xAA));
    char *work;
    if(!object)return;
    moby_init_child_from_parent(object,owner);
    object->in_view=0;object->flags|=1;
    object->collision=FIELD(u32,object->pclass,0x10);
    work=object->pvars;FIELD(VecQuad,work,0)=velocity->q;FIELD(s32,work,0x10)=index;
    moby_set_state(object,5,-1);
}
