#include "common.h"

/* The value is taken through a named s64 local: writing `(int)*(s64 *)p`
   directly folds the load into a 32-bit `lw`, while the local keeps retail's
   `ld` plus the truncdisi2 pair (dsll32/dsra32). */
extern char *__frame_state_for(int, int);
extern void *eh_get_saved_register_addr(int, void *, int);

typedef struct {
    /* 0x000 */ u8 pad_000[0x8];
    /* 0x008 */ s32 cfa_offset;
    /* 0x00C */ u8 pad_00C[0x28C];
    /* 0x298 */ u16 cfa_reg;
} FrameState;

/* Works out the stack frame of the caller, filling in its saved register data. */
char *eh_next_stack_level(int pc, char *udata, int sub_udata) {
    FrameState *next_frame = __frame_state_for(pc, sub_udata);
    int reg;
    s64 value;

    if (next_frame == 0)
        return 0;
    reg = next_frame->cfa_reg;
    if (*(s8 *)(udata + reg + 0x29C) != 0) {
        value = *(s64 *)eh_get_saved_register_addr(reg, udata, 0);
        *(int *)next_frame = value;
    } else {
        *(int *)next_frame = *(int *)udata;
    }
    *(int *)next_frame += next_frame->cfa_offset;
    return next_frame;
}
