#include "common.h"
#include "game/gameplay.h"

extern void SetVSyncFlag(volatile unsigned int *, volatile long *);

/* rac1-decomp src/core/00118A40.c: wait_vblank_csr (VSync2, glue.o) */
/* Arms an asynchronous flag and result through SetVSyncFlag, clears INTC_STAT's VBlank-start
   bit with interrupts off, polls until that bit or the flag is set, clears the bit again and
   returns the 64-bit result. flag and result are both written behind the compiler's back. */
long wait_vblank_csr(void)
{
    volatile unsigned int flag;
    volatile long result;
    int old;

    flag = 0;
    SetVSyncFlag(&flag, &result);

    old = DIntr();
    I_STAT = 4;
    CpuSync();
    if (old) {
        EIntr();
    }
    while ((I_STAT & 4) == 0 && flag == 0) {
    }

    old = DIntr();
    I_STAT = 4;
    CpuSync();
    if (old) {
        EIntr();
    }
    return result;
}
