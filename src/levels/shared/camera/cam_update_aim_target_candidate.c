#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
/* cam_update_aim_target_candidate (512 bytes, 12 places), in its own -G8 -g unit: g_aim_candidate_level_step is small
 * data, g_pad_state.analog[RIGHT_Y] is read by lui/lwc1 (an incomplete array), and each angle's dot product is
 * its own statement. Under -g the second one leaves a line label right after the call's delay
 * slot, and the division there gets retail's two-nop floor (docs/build/compiler-notes.md, division
 * label floor after a call). The size window is written as retail's negated tests. */


/* The angle limits, the reference axis and the slot field the elevation accumulates into. */

extern u8 g_hero_l03_position[];

extern u8 g_camera_l03_state[];

extern f32 g_aim_candidate_level_step __attribute__((sda));


typedef struct {
    u32 occupant;
    u32 owner;
    f32 size;
    f32 level;
} AimSlot;

/* Keeps the camera target on the object the slot holds: measures the object against the
   reference axis, refuses anything outside the size window, turns the angle to the slot's
   facing into a normalised elevation and folds it into the slot's level. */
/* Checks whether this object is close enough and in front of the camera to become its aim target, and builds up the camera slot value. */
void cam_update_aim_target_candidate(Moby *moby) {
    u8 *base = g_camera_l03_state;
    u8 *cur = *(u8 **)(base + 0x190);
    AimSlot *slot;
    f32 offset[4];
    f32 size;
    f32 dot;
    f32 angle;

    if (*(short *)(cur + 0x86) != 0)
        return;
    if (math_fabs(g_pad_state.analog[RIGHT_Y]) > 0.05f)
        return;
    FastVecSub(offset, (float *)moby->position, (float *)g_hero_l03_position);
    slot = (AimSlot *)(base + 0x3A0);
    size = FastVecLength(offset);
    if (!(size < 22.0f))
        return;
    if (!(0.0f < size))
        return;
    if (!(size < slot->size))
        return;
    if (!(0.0f < offset[2]))
        return;
    dot = FastVecDot((float *)cur, offset);
    angle = (PI / 2) - FastArcSin(dot / size);
    if (angle < DEG(64)) {
        FastVecSub(offset, (float *)moby->position, (float *)(cur + 0x30));
        size = FastVecLength(offset);
        if (size == 0.0f)
            size = 0.0001f;
        dot = FastVecDot((float *)cur, offset);
        angle = (PI / 2) - FastArcSin(dot / size);
        if (angle < DEG(36)) {
            slot->occupant = (u32)cur;
            slot->size = size;
            slot->owner = (u32)moby;
            slot->level += g_aim_candidate_level_step;
            if (slot->level > 1.0f)
                slot->level = 1.0f;
        }
    }
}
