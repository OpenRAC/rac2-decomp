#include "common.h"
#include "structs.h"

/*
 * Close but not exact, same open-question category as rand/
 * _Bfree (scratch-register/scheduling choice) but manifesting as
 * store reordering instead: retail schedules `self->field8 = ...;
 * self->field4 = 0;` before the branch and puts `self->fieldC = ...` in
 * the delay slot; this compiler schedules fieldC and field8 before the
 * branch and puts field4's store in the delay slot instead. Confirmed
 * source-order independent -- tried every permutation of the 3
 * assignments, all four produced the identical instruction sequence, so
 * this is the scheduler's own choice, not something this source
 * controls. Logic (InitBlockData's first field = arg0, then fields at
 * 0x4/0x8/0xC of the pointed-to struct get 0/self+0x10/self+0x10, return
 * self) is fully understood and correct either way.
 *
 * extern void *InitBlockData;
 *
 * void *tty_ring_init(void *arg0) {
 *     char *self = (char *)&InitBlockData;
 *     InitBlockData = arg0;
 *     *(void **)(self + 0x8) = self + 0x10;
 *     *(int *)(self + 0x4) = 0;
 *     *(void **)(self + 0xC) = self + 0x10;
 *     return self;
 * }
 */
extern void *InitBlockData NOT_SDA;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
} TtyRingInitSelf;

/* rac1-decomp src/core/00119868.c: func_00119868 */
/* Sets up an empty character ring buffer and returns it. */
void *tty_ring_init(void *ring_size) {
    TtyRingInitSelf *self = (char *)&InitBlockData;
    InitBlockData = ring_size;
    self->unk_04 = 0;
    self->unk_0C = (u8 *)self + 0x10;
    self->unk_08 = (u8 *)self + 0x10;
    return self;
}
