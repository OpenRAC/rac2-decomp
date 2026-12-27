#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
/* cam_update_aim_target_candidate (512 bytes, 12 places), in its own -G8 -g unit: g_timer_tick_step is small
 * data, g_pad_state.analog[RIGHT_Y] is read by lui/lwc1 (an incomplete array), and each angle's dot product is
 * its own statement. Under -g the second one leaves a line label right after the call's delay
 * slot, and the division there gets retail's two-nop floor (docs/build/compiler-notes.md, division
 * label floor after a call). The size window is written as retail's negated tests. */


/* The angle limits, the reference axis and the slot field the elevation accumulates into. */


extern CameraSystem g_camera_l03;

extern f32 g_timer_tick_step __attribute__((sda));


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
    CameraSystem *base = &g_camera_l03;
    Camera *cur = base->current;
    AimSlot *slot;
    f32 offset[4];
    f32 size;
    f32 dot;
    f32 angle;

    if (cur->id != 0)
        return;
    if (math_fabs(g_pad_state.analog[RIGHT_Y]) > 0.05f)
        return;
    FastVecSub(offset, moby->position, g_hero.motion.pos);
    slot = (AimSlot *)&base->target_look.camera;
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
        FastVecSub(offset, moby->position, cur->pos);
        size = FastVecLength(offset);
        if (size == 0.0f)
            size = 0.0001f;
        dot = FastVecDot((float *)cur, offset);
        angle = (PI / 2) - FastArcSin(dot / size);
        if (angle < DEG(36)) {
            slot->occupant = (u32)cur;
            slot->size = size;
            slot->owner = (u32)moby;
            slot->level += g_timer_tick_step;
            if (slot->level > 1.0f)
                slot->level = 1.0f;
        }
    }
}
