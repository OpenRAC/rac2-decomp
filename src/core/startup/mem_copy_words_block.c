#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


extern void alarm_set_syscall(int, int);

extern void alarm_kernel_copy(void *, void *, int);

extern int alarm_get_syscall_entry(int);

extern int alarm_syscall_patch_pairs[];

extern char alarm_kernel_patch_payload[];

extern char alarm_call_trampoline_payload[];

typedef struct { int a; int b; } AlarmSyscallPatch;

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
int mem_copy_words_block(int *dst, int *src, unsigned int nbytes) {
    unsigned int i;
    for (i = 0; i < nbytes >> 2; i++) {
        *dst++ = *src++;
    }
    return 0;
}

ASM_FUNC("asm/core", func_0011FAA8);

/* rac1-decomp src/core/0011DDD0.c: func_0011DE38 */
/*
 * Same-size near-miss (8/0xD4 bytes). Same shape as boot_init_hardware:
 * guarded by a hardware status bit at 0x10001810 (skip everything if
 * already done), two (addr,value) pokes through alarm_set_syscall, two
 * alarm_kernel_copy block copies (to a fixed load address and to
 * scratchpad at 0x82000), an interrupt disable/enable bracket, a
 * third alarm_set_syscall poke, then a 6-entry table loop where
 * alarm_get_syscall_entry reads the entry's current value back before
 * alarm_set_syscall rewrites it. All three callees are handwritten
 * syscall wrappers.
 */
/* Sets up the system call entries and copies start-up code into memory, unless this was already done. */
void kernel_install_entries_boot(void) {
    int *t;
    AlarmSyscallPatch *p;
    unsigned int i;
    int old;

    if (T3_MODE & 0x100) {
        return;
    }

    t = alarm_syscall_patch_pairs;
    alarm_set_syscall(t[0], t[1]);
    alarm_kernel_copy((void *)0x80076000, alarm_kernel_patch_payload, 0x740);
    alarm_kernel_copy((void *)0x82000, alarm_call_trampoline_payload, 0x28);
    FlushCache(0);
    FlushCache(2);
    alarm_set_syscall(t[2], t[3]);

    p = (AlarmSyscallPatch *)(t + 4);
    for (i = 2; i < 8; i++) {
        old = alarm_get_syscall_entry(p->a);
        alarm_set_syscall(p->a, old);
        p++;
    }
}


/* The object's last row. The real body of the func_0011FB8C row starts at
   0x11FB98 (see nonmatching/core/func_0011FB8C.c): a teardown that walks the
   callback table at g_shutdown_callback_table. This row is the one-shot guard in front of
   it - g_shutdown_started is set first, then the teardown is entered with a sibling
   `j`. Both bodies are void, and the `addiu $v0,$zero,1` left in the bnez
   delay slot is the store's constant, not a return value. */
extern int g_shutdown_started;

extern void shutdown_run_callbacks(void);

/* Runs the program shutdown code only once. */
void shutdown_run_callbacks_once(void) {
    if (g_shutdown_started == 0) {
        g_shutdown_started = 1;
        shutdown_run_callbacks();
    }
}
