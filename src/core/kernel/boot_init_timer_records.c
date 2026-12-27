#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


extern int g_malloc_lock_sema;

extern int SecondSemaphore;

extern void boot_init_timer_records(void);

extern int mem_copy_words_boot();

extern void initsys_set_syscall(int, int);

extern int find_address(int, int, void *);

extern int syscall_table_address_init_bindings[];

extern int initsys_kernel_scan_address;

extern void kernel_init_syscall_table(void);

ASM_FUNC("asm/core", DIntr);

ASM_FUNC("asm/core", EIntr);

/* rac1-decomp src/core/0011D960.c: func_0011D9C0 */
/* Sets up two small start-up records and stores the results the boot code uses later. */
void boot_init_timer_records(void) {
    int a[8];
    int b[8];
    a[1] = 1;
    a[2] = 1;
    b[1] = 1;
    b[2] = 1;
    g_malloc_lock_sema = CreateSema(a);
    SecondSemaphore = CreateSema(b);
}

/* rac1-decomp src/core/0011D0D0.c: func_0011D370 */
/*
 * A word-at-a-time copy of nbytes (rounded down to words); returns 0.
 *
 * Exact under 2.9-ee. Retail leaves the loop branch's delay slot empty,
 * and that is 2.9-ee itself: it pads the short loop with nops in its own
 * output and leaves the bnez unfilled (as in libdma's dma_memclr).
 * Under 2.95.3 reorg fills the slot with the `addiu $4,$4,4` bump, 52
 * bytes against 56, which is what kept this a stub.
 */
/* Copies a block of words from one place to another and returns zero. */
int mem_copy_words_boot(int *dst, int *src, unsigned int nbytes) {
    unsigned int i;
    for (i = 0; i < nbytes >> 2; i++) {
        *dst++ = *src++;
    }
    return 0;
}

/* rac1-decomp src/core/0011D960.c: func_0011DA40 */
/* kFindAddress (libkernl.a:initsys.o): scan the words from p up to, not
 * including, end for val; returns the matching address, or 0 if the scan
 * reaches end. */
/* Searches memory for a given word and returns where it was found, or zero if it was not. */
int *mem_find_word(int *p, int *end, int val) {
    while (*p != val && p < end)
        p++;
    if (!(p < end))
        p = 0;
    return p;
}

ASM_FUNC("asm/core", func_0011F700);


/* rac1-decomp src/core/0011D960.c: func_0011DA98 */
/* InitSystemCallTableAddress (libkernl.a:initsys.o): patches two kernel
   entry points found by scanning for known function bodies
   (FindAddress = find_address, matching kCopy = mem_copy_words_boot and a
   second reference routine, mem_find_word) into the two descriptors of
   syscall_table_address_init_bindings (kFindAddress/initsys_set_syscall, called once per descriptor),
   then records where the two scans converge (they start from the same
   base and offset by different constants, and are each advanced by 4
   bytes -- whichever trails -- until they land on the same address) in
   initsys_kernel_scan_address. `first_base`/`second_base` have to be unsigned: retail's convergence test is
   `sltu`. */
/* Finds the system call table in kernel memory and installs the kernel entries during start-up. */
void kernel_init_syscall_table(void) {
    unsigned int first_base, second_base;
    int first_match, second_match;

    initsys_set_syscall(syscall_table_address_init_bindings[0], syscall_table_address_init_bindings[1]);
    initsys_set_syscall(syscall_table_address_init_bindings[2], syscall_table_address_init_bindings[3]);

    first_match = find_address(0x80000000, 0x80080000, mem_find_word);
    second_match = find_address(0x80000000, 0x80080000, mem_copy_words_boot);
    first_base = first_match - 0x20C;
    second_base = second_match - 0x168;
    while (first_base != second_base) {
        if (first_base < second_base) {
            first_match = find_address(first_match + 4, 0x80080000, mem_find_word);
            first_base = first_match - 0x20C;
        } else {
            second_match = find_address(second_match + 4, 0x80080000, mem_copy_words_boot);
            second_base = second_match - 0x168;
        }
    }
    initsys_kernel_scan_address = first_base;
}

ASM_FUNC("asm/core", func_0011F818);
