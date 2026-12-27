#include "common.h"
#include "structs.h"

extern int boot_setup_tlb_for_mem_size(void);

/* rac1-decomp src/core/0011DD68.c: func_0011DD98 */
/* Tail call: retail is `j boot_setup_tlb_for_mem_size` + nop, with no frame at all.
   2.9-ee emits it natively for a void function that ends in a call. */
/* Calls the system reset step used when the program exits. */
void boot_reset_tlb_on_exit(void) {
    boot_setup_tlb_for_mem_size();
}
