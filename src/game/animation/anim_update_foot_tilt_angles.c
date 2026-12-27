#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "game/math.h"
#include "vector_math.h"

typedef struct { char pad[0x68]; float angle; } AnimFootTiltSlot;


/* Tilts the left and right foot parts of an object to match how much it is turning. */
void anim_update_foot_tilt_angles(Moby *self, MoveController *ctl, float x)
{
    float limit, leftWeight, rightWeight, inv, d;

    if (ctl->body_turns[0] == 0 && ctl->body_turns[1] == 0)
        return;
    if (ctl->flags & 0x10)
        return;
    leftWeight = 0.0f;
    if (ctl->body_turns[0] != 0)
        leftWeight = 1.0f;
    rightWeight = 0.0f;
    if (ctl->body_turns[1] != 0)
        rightWeight = 1.0f;
    inv = 1.0f / (leftWeight + rightWeight);
    leftWeight *= inv;
    rightWeight *= inv;
    limit = DEG(90);
    d = fast_subtract_rotations(x, self->rot[2]);
    if (limit < d)
        d = limit;
    else if (d < -limit)
        d = -limit;
    if (self->flags & MOBY_MIRRORED)
        d = -d;
    if (ctl->body_turns[0] != 0) {
        ((AnimFootTiltSlot *)ctl->body_turns[0])->angle = FastAddRotations(d * leftWeight, ((AnimFootTiltSlot *)ctl->body_turns[0])->angle);
        if (limit < ((AnimFootTiltSlot *)ctl->body_turns[0])->angle)
            ((AnimFootTiltSlot *)ctl->body_turns[0])->angle = limit;
        else if (((AnimFootTiltSlot *)ctl->body_turns[0])->angle < -limit)
            ((AnimFootTiltSlot *)ctl->body_turns[0])->angle = -limit;
    }
    if (ctl->body_turns[1] != 0) {
        ((AnimFootTiltSlot *)ctl->body_turns[1])->angle = FastAddRotations(d * rightWeight, ((AnimFootTiltSlot *)ctl->body_turns[1])->angle);
        if (limit < ((AnimFootTiltSlot *)ctl->body_turns[1])->angle)
            ((AnimFootTiltSlot *)ctl->body_turns[1])->angle = limit;
        else if (((AnimFootTiltSlot *)ctl->body_turns[1])->angle < -limit)
            ((AnimFootTiltSlot *)ctl->body_turns[1])->angle = -limit;
    }
}
