#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>

     /* DeleteSema */

extern int fio_wait_sema;

extern void iop_file_init_lock_sema(void);

extern int fio_wait_sema NOT_SDA;

/* rac1-decomp src/core/00119D88.c: func_0011BC40 */
/* Takes the file system lock, creating it first if needed. */
int iop_file_lock(void) {
    iop_file_init_lock_sema();
    WaitSema(fio_wait_sema);
    return 0;
}
