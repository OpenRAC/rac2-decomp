#include "common.h"

/* The unit saves $s0, $s1 and $ra in TImode slots (`sq`), so it is built with
   the -mastra-quad-saves profile. malloc_lock_acquire and malloc_lock_release are declared
   with the argument retail passes; they ignore it. */
extern void *g_libc_state_record;


extern void FreeReentrant(void *arg0, int arg1);


/* Gives a block of heap memory back, taking the memory lock while it works. */
void func_00115F78(int block) {
    malloc_lock_acquire(g_libc_state_record);
    FreeReentrant(g_libc_state_record, block);
    malloc_lock_release(g_libc_state_record);
}
