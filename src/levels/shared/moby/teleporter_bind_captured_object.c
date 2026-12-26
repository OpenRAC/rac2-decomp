#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct { u8 *child; float x, y; } CaptureState;

/* Bind a captured child and initialize the capture trajectory. */
void teleporter_bind_captured_object(Moby *object, Moby *child, float x, float y)
{
    CaptureState *state=object->pvars;
    if (child) {
        u8 *data;
        moby_set_state(object,2,-1);
        *(VecQuad *)child->position=*(VecQuad *)object->position;
        child->position[2]-=2.0f;
        state->x=x;
        state->y=y;
        state->child=child;
        nanotech_crate_init((char *)child);
        child->occlusion=0x7F80;
        ((Moby *)state->child)->flags&=0xFFFE;
        ((Moby *)state->child)->flags&=0xFF7F;
        data=((Moby *)state->child)->pvars;
        *(int *)(data+0xAC)=2;
        *(float *)(data+0xB0)=1.0f;
    }
}
