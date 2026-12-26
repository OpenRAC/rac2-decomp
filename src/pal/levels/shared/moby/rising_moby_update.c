#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern void moby_set_state(u8 *, s32, s32);
extern s32 flag_is_third_pending_set(u8 *);
extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);

/* Updates a rising object (moby class 2401 or 3719). It grows in, plays an animation, then floats up to its top height and marks itself finished. (PAL: 50 Hz rise rates) */
void rising_moby_update_pal(Moby *object)
{
    u8 *vars = object->pvars;
    switch (object->state) {
    case 0:
        object->scale = *(f32 *)(object->pclass + 0x24) * 0.2f;
        *(u32 *)(vars + 0x5C) |= 1;
        qcopy(vars + 0x90, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_is_third_pending_set(object) != 0)
            moby_set_state(object, 2, -1);
        break;
    case 2:
        object->position[2] = *(f32 *)(vars + 0xA0) + *(f32 *)(vars + 0x98);
        if (flag_is_third_pending_set(object) == 0) {
            object->position[2] = *(f32 *)(vars + 0xA0) + *(f32 *)(vars + 0x98);
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        math_step_value_toward_target(&object->position[2], vars + 0xA4, *(f32 *)(vars + 0x98) + 2.8f,
                     0.0006f, 0.0006f,
                     0.060000002f);
        if (*(f32 *)(vars + 0x98) + 2.8f <= object->position[2])
            object->flags |= 2;
        break;
    }
}

