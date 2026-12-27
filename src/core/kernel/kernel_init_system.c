#include "common.h"
#include "structs.h"

extern void boot_init_timer_records(void);

extern void kernel_init_syscall_table(void);

extern void kernel_install_entries_boot(void);

extern int kernel_service_thread_start(void);

extern void kernel_install_entries(void);

extern int boot_init_hardware(void);

/* rac1-decomp src/core/0011D960.c: func_0011DBA8 */
/* _InitSys (libkernl.a:initsys.o): the kernel's one-shot startup sequence,
   run once from the crt0 supplement. Chains six sub-system initialisers;
   the last (InitTLBFunctions, boot_init_hardware) is a tail call since this is
   void and it is the final statement. */
/* Runs the start-up steps of the low-level system code, one after another. */
void kernel_init_system(void) {
    boot_init_timer_records();
    kernel_init_syscall_table();
    kernel_install_entries_boot();
    kernel_service_thread_start();
    kernel_install_entries();
    boot_init_hardware();
}
