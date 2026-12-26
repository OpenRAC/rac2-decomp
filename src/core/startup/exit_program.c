#include "common.h"
#include "structs.h"

/*
 * Exit(status): re-init the TLB (boot_reset_tlb_on_exit), then the _Exit syscall
 * (r1_func_00118A60) with the status, as a bare tail jump. Exact under
 * 2.9-ee, which emits "call, then tail call" itself; under 2.95.3 it was
 * 4 bytes over (2.95.3 has no sibling calls). The status lives in $16
 * across the first call.
 */
extern void r1_func_00118A60(int);

/* rac1-decomp src/core/0011DD68.c: func_0011DDA0 */
/* Shuts the system down and exits the program with the given status. */
void exit_program(int status) {
    boot_reset_tlb_on_exit();
    r1_func_00118A60(status);
}
