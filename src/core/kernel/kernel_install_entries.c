#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int exec_ps2_syscall_patch_pairs[];

extern char exec_ps2_patch_data[];

extern int boot_test_hw_bit_field(void);

extern void osd_set_syscall(int, int);

extern void osd_kernel_copy(int, void *, int);

extern int osd_get_syscall_entry(int);


typedef struct {
    int num;
    int fn;
} SysEnt;

/* rac1-decomp src/core/0011DBE8.c: func_0011DCB8 */
/* When boot_test_hw_bit_field says so, installs the kernel entries of the
   {num, fn} table at exec_ps2_syscall_patch_pairs (the third through osd_get_syscall_entry) and
   copies 0x7A8 bytes of exec_ps2_patch_data to 0x80074000. Indexing the table in
   the loop keeps its base live, so the argument loads keep source
   order. */
/* Installs the system call entries and copies a block of start-up code into place when the hardware allows it. */
void kernel_install_entries(void) {
    SysEnt *t;
    unsigned int i;

    if (boot_test_hw_bit_field() == 0) {
        return;
    }
    t = (SysEnt *)exec_ps2_syscall_patch_pairs;
    osd_set_syscall(t[0].num, t[0].fn);
    osd_kernel_copy((int)0x80074000, exec_ps2_patch_data, 0x7A8);
    FlushCache(0);
    FlushCache(2);
    osd_set_syscall(t[1].num, t[1].fn);
    for (i = 2; i < 3; i++) {
        osd_set_syscall(t[i].num, osd_get_syscall_entry(t[i].num));
    }
}

/* rac1-decomp src/core/0011DD68.c: func_0011F9E4 */
/*
 * exit.o's kCopy: a byte copy loop returning 0. Exact under 2.9-ee, which
 * pads the short loop itself and leaves the branch's delay slot empty,
 * with `dst++` before the branch as retail has it. (Under 2.95.3 reorg
 * sinks `dst++` into the slot, 44 bytes against 48: the old revert.)
 */
/* Copies bytes from one place to another and returns zero. */
int mem_copy_bytes(char *dst, char *src, unsigned int n) {
    unsigned int i;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}
