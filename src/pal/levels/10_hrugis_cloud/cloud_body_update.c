#include "include_asm.h"


#include "common.h"
#include "pvars/cloud_body.h"
#include "structs/moby.h"
extern f32 FastAddRotations(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);

/* Two-state update of a cloud body with a kind-0x11CD partner. State 0 sets the body up
   (size 512, alpha 0xFF/0x1FF, scale from its class), spawns the partner the same way and
   moves the body up 6 (facing pi) or down 6 by the state flag; both states then ease the
   +0xF8 value with one of two helpers and copy the angle, that value and the position to
   the partner. */
void cloud_body_update_pal(Moby *object)
{
    CloudBodyVars *state = object->pvars;

    switch (object->state) {
    case 0:
        object->state = 1;
        object->draw_dist = 0x1FF;
        object->update_dist = 0xFF;
        object->position[0] = 512.0f;
        object->position[1] = 512.0f;
        object->position[2] = 512.0f;
        *(s32 *)&object->position[3] = 0;
        object->scale = object->pclass->scale * 4.0f;
        (state->shadow) = CreateMoby(0x11CD);
        (state->shadow)[0x30] = 0xFF;
        *(u16 *)((state->shadow) + 0x32) = 0x1FF;
        *(f32 *)((state->shadow) + 0x2C) =
            *(f32 *)(*(u8 **)((state->shadow) + 0x24) + 0x24) * 4.0f;
        if (state->unk_00 != 0) {
            object->position[2] += 6.0f;
            object->rot[0] = 3.1415927f;
        } else {
            object->position[2] -= 6.0f;
        }
    case 1:
        if (state->unk_00 != 0)
            object->rot[2] = FastAddRotations(object->rot[2], 0.005890487f);
        else
            object->rot[2] = fast_subtract_rotations(object->rot[2], 0.005890487f);
        *(f32 *)((state->shadow) + 0xF0) = object->rot[0];
        *(f32 *)((state->shadow) + 0xF8) = object->rot[2];
        qcopy((state->shadow) + 0x10, object->position);
        break;
    }
}


