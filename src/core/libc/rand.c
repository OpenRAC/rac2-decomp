#include "common.h"
#include "structs.h"
#include <stdarg.h>
#include "core/newlib_types.h"

extern void *level_libc_state NOT_SDA;


/* newlib's rand(), as newlib writes it: one expression that reads
   _REENT (level_libc_state) twice. +0x58 is _REENT->_next, which srand
   (srand above) sets. */
/* Gives the next random number from the library random number generator. */
/* rac1-decomp src/core/libc/printf_rand.c: rand() */
int rand(void) {
    return (((struct _reent_nl *)level_libc_state)->_rand_next =
                ((struct _reent_nl *)level_libc_state)->_rand_next * 1103515245 + 12345) &
           0x7FFFFFFF;
}


/* Calls the system routine that this library step needs (small assembly stub). */
ASM_FUNC("asm/core", sys_syscall_stub);
