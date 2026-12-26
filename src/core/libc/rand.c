#include "common.h"
#include "structs.h"
#include <stdarg.h>
#include "core/newlib_types.h"

extern void *r1_D_0012F86C NOT_SDA;


/* newlib's rand(), as newlib writes it: one expression that reads
   _REENT (r1_D_0012F86C) twice. +0x58 is _REENT->_next, which srand
   (r1_func_001160C8 above) sets. */
/* Gives the next random number from the library random number generator. */
/* rac1-decomp src/core/libc/printf_rand.c: rand() */
int rand(void) {
    return (((struct _reent_nl *)r1_D_0012F86C)->_rand_next =
                ((struct _reent_nl *)r1_D_0012F86C)->_rand_next * 1103515245 + 12345) &
           0x7FFFFFFF;
}


/* Calls the system routine that this library step needs (small assembly stub). */
ASM_FUNC("asm/core", sys_syscall_stub);
