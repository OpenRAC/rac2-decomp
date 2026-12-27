#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct { u8 *child; float x, y; } CaptureState;

typedef struct {
    /* 0x00 */ u8 pad_00[0xAC];
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
} TeleporterBindCapturedObjectData;

/* Bind a captured child and initialize the capture trajectory. */
void teleporter_bind_captured_object(Moby *object, Moby *child, float x, float y)
{
    CaptureState *state=object->pvars;
    if (child) {
        TeleporterBindCapturedObjectData *data;
        moby_set_state(object,2,-1);
        vec_copy(child->position, object->position);
        child->position[2]-=2.0f;
        state->x=x;
        state->y=y;
        state->child=child;
        nanotech_crate_init(child);
        child->occlusion=0x7F80;
        ((Moby *)state->child)->flags&=0xFFFE;
        ((Moby *)state->child)->flags&=0xFF7F;
        data=((Moby *)state->child)->pvars;
        data->unk_AC=2;
        data->unk_B0=1.0f;
    }
}
