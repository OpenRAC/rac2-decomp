#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RisingMobyVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ u8 pad_60[0x30];
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ f32 unk_A0;
} RisingMobyVars;

extern void moby_set_state(u8 *, s32, s32);
extern s32 flag_is_third_pending_set(u8 *);
extern f32 math_step_value_toward_target(void *, void *, f32, f32, f32, f32);

/* Updates a rising object (moby class 2401 or 3719). It grows in, plays an animation, then floats up to its top height and marks itself finished. (PAL: 50 Hz rise rates) */
void rising_moby_update_pal(Moby *object)
{
    RisingMobyVars *vars = object->pvars;
    switch (object->state) {
    case 0:
        object->scale = object->pclass->scale * 0.2f;
        vars->unk_5C |= 1;
        qcopy(vars->unk_90, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_is_third_pending_set(object) != 0)
            moby_set_state(object, 2, -1);
        break;
    case 2:
        object->position[2] = vars->unk_A0 + vars->unk_90[2];
        if (flag_is_third_pending_set(object) == 0) {
            object->position[2] = vars->unk_A0 + vars->unk_90[2];
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        math_step_value_toward_target(&object->position[2], (u8 *)vars + 0xA4, vars->unk_90[2] + 2.8f,
                     0.0006f, 0.0006f,
                     0.060000002f);
        if (vars->unk_90[2] + 2.8f <= object->position[2])
            object->flags |= MOBY_NO_UPDATE;
        break;
    }
}

