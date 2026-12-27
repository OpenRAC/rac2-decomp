#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>

extern int fio_iob_sema;

extern int fio_async_table_sema;

     /* DeleteSema */

extern char fio_iob[];

/* rac1-decomp src/core/00119D88.c: func_0011B710 */
/*
 * One-shot init: if fio_iob_sema is still -1, fill a semaphore descriptor
 * (the kernel's SemaParam: initCount [2] = 1, maxCount [1] = 1, option
 * [5] = 0) and create two semaphores from it via CreateSema
 * (CreateSema), storing them into fio_iob_sema and fio_async_table_sema.
 *
 * Under 2.9-ee the store order decides which store lands in the first
 * call's delay slot: written initCount, maxCount, option it is exact
 * (retail puts buf[2] in the slot). Under the game's 2.95.3 no order was
 * exact (8/92 at best), which is what kept this one open.
 */
/* Creates the two locks used by the file system code, the first time it is called. */
void iop_file_init_semaphores(void) {
    int buf[8];
    if (fio_iob_sema == -1) {
        buf[2] = 1;
        buf[1] = 1;
        buf[5] = 0;
        fio_iob_sema = CreateSema(buf);
        fio_async_table_sema = CreateSema(buf);
    }
}

/* rac1-decomp src/core/00119D88.c: func_0011B770 */
/*
 * Claim the first free slot of the 32-entry, 0x10-byte table fio_iob
 * -- the table iop_file_get_slot below indexes -- under the
 * WaitSema/SignalSema lock (WaitSema/SignalSema). A slot is free
 * when its +4 word is zero; claiming it writes 0x10000000 there and
 * returns the slot, and a full table returns 0. Both exits drop the lock
 * first.
 *
 * Exact under 2.9-ee with the C that 2.95.3 compiled one instruction
 * short: retail spends a third callee-saved register ($17 holds
 * %hi(fio_iob_sema) for the whole function), which is 2.9-ee's allocation;
 * 2.95.3 parked the %hi in $4 instead.
 */
/* Finds an unused slot in the file table and marks it as taken. Returns 0 if all slots are used. */
void *iop_file_alloc_slot(void) {
    char *slot;

    iop_file_init_semaphores();
    WaitSema(fio_iob_sema);
    for (slot = fio_iob; slot < fio_iob + 0x200; slot += 0x10) {
        if (*(int *)(slot + 0x4) == 0) {
            *(int *)(slot + 0x4) = 0x10000000;
            SignalSema(fio_iob_sema);
            return slot;
        }
    }
    SignalSema(fio_iob_sema);
    return 0;
}
