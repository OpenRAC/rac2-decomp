#include "common.h"

/* $ra is saved in a TImode slot (`sq`), so this unit is built with the
   -mastra-quad-saves profile. libc_get_data_block is declared with the argument
   retail passes; its definition in libc_get_state_record.c ignores it. */
extern void *g_libc_state_record;

extern void **libc_get_data_block(void *arg0) __asm__("func_00115210");

/* Runs the library step that gets its shared data ready before text is printed. */
void libc_init_stdio_state(void) {
    libc_get_data_block(g_libc_state_record);
}
