#include "common.h"
#include "structs.h"
#include <stdarg.h>

extern void *r1_D_0012F86C NOT_SDA;

/* rac1-decomp src/core/00116070.c: func_001160D8 */
/* newlib's rand(), as newlib writes it: one expression that reads
   _REENT (r1_D_0012F86C) twice. +0x58 is _REENT->_next, which srand
   (r1_func_001160C8 above) sets. */
/* Gives the next random number from the library random number generator. */
int rand(void) {
    return (*(unsigned int *)((char *)r1_D_0012F86C + 0x58) =
            *(unsigned int *)((char *)r1_D_0012F86C + 0x58) * 1103515245 + 12345) & 0x7FFFFFFF;
}


/* Calls the system routine that this library step needs (small assembly stub). */
ASM_FUNC("asm/core", sys_syscall_stub);
