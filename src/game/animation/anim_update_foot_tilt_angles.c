#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

typedef struct { char pad[0x68]; float angle; } Slot;


extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);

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
    limit = 1.5707965f;
    d = fast_subtract_rotations(x, self->rot[2]);
    if (limit < d)
        d = limit;
    else if (d < -limit)
        d = -limit;
    if (self->flags & MOBY_MIRRORED)
        d = -d;
    if (ctl->body_turns[0] != 0) {
        ((Slot *)ctl->body_turns[0])->angle = FastAddRotations(d * leftWeight, ((Slot *)ctl->body_turns[0])->angle);
        if (limit < ((Slot *)ctl->body_turns[0])->angle)
            ((Slot *)ctl->body_turns[0])->angle = limit;
        else if (((Slot *)ctl->body_turns[0])->angle < -limit)
            ((Slot *)ctl->body_turns[0])->angle = -limit;
    }
    if (ctl->body_turns[1] != 0) {
        ((Slot *)ctl->body_turns[1])->angle = FastAddRotations(d * rightWeight, ((Slot *)ctl->body_turns[1])->angle);
        if (limit < ((Slot *)ctl->body_turns[1])->angle)
            ((Slot *)ctl->body_turns[1])->angle = limit;
        else if (((Slot *)ctl->body_turns[1])->angle < -limit)
            ((Slot *)ctl->body_turns[1])->angle = -limit;
    }
}
