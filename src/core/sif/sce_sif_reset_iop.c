#include "common.h"
#include "structs.h"
#include "core/sif/rpc.h"

typedef struct {
    u64 psize : 8;
    u64 dsize : 24;
    u64 dest : 32;
    s32 cid;
    u32 opt;
} SifCmdHeader;

typedef struct {
    SifCmdHeader header;
    s32 arglen;
    s32 mode;
    char arg[80];
} SifResetPacket;

typedef struct {
    u32 data;
    u32 addr;
    s32 size;
    s32 mode;
} SifDmaData;

extern SifResetPacket sif_reset_iop_packet;

extern void sceSifStopDma(void);


extern u32 sceSifSetReg(u32 reg, u32 val);

extern void sif_process_cmd_queue_b(void *p, s32 size);

extern u32 sceSifSetDma(SifDmaData *dma, s32 count);

extern u32 sceSifGetReg(u32 reg);

extern void libc_clear_flag(void);

extern char iop_reboot_udnl_prefix[];

   /* "rom0:UDNL " */
extern char iop_reboot_parameter_too_long_format[];

extern void printf_to_deci2_console();

extern void sceSifInitRpc(int);

extern void sif_cmd_shutdown(void);

extern void kcopy(void *, void *, int);

extern int get_entry_address(int);

extern void FlushCache(int);

extern int tlb_syscall_registration_pairs[];

extern char tlb_init_syscall_payload[];

extern int saved_syscall_3_handler;

/*
 * Exact (it was a 2/0xC4 near-miss until the int/void fix below). Boot-time
 * hardware init: three explicit (addr, value) pokes through
 * set_syscall, a kcopy block copy of tlb_init_syscall_payload (0x330 bytes)
 * to a fixed load address, an interrupt-disable/enable bracket, then a
 * loop over 5 more 8-byte table entries where get_entry_address reads the
 * entry's current value back before set_syscall rewrites it. All
 * three callees are handwritten syscall wrappers (0x74/0x5A/0x5B).
 *
 * The loop counter has to be `unsigned int`, same tell as
 * kernel_install_entries (see that comment): as `int` this compiler reverses
 * the up-count into a down-count-from-5 with `bgezl`, giving retail's
 * `addiu s2,zero,0x1`/`sltiu ...,0x8` only with `unsigned`. What's
 * left is a single instruction's destination register ($v0 vs $v1) on
 * the loop-continuation test -- tried caching `p->a` in a local
 * instead of re-reading it for both calls, which regressed badly
 * (605 words), and reordering the locals, which did nothing; the fix was
 * set_syscall's return type (below).
 */
typedef struct { int a; int b; } TlbSyscallPair;

extern void set_syscall(int, int);

extern int GetMemorySize(void);

extern int init_tlb_32mb(void);

extern int InitTLB(void);

/* rac1-decomp src/core/0011D0D0.c: func_0011D0D0 */
/* sceSifResetIop: like sceSifRebootIop (sceSifRebootIop) but with a caller
   -supplied argument string and reboot mode. Adapted from Lombyte (GPL-3.0)
   for PAL. */
s32 sceSifResetIop(const char *arg, s32 mode) {
    SifDmaData dma;
    u32 addr;
    s32 arglen;

    sceSifStopDma();
    addr = sceSifGetReg(0x80000000);
    sif_reset_iop_packet.mode = mode;
    for (arglen = 0; arg[arglen] != 0; arglen++) {
        sif_reset_iop_packet.arg[arglen] = arg[arglen];
    }
    sif_reset_iop_packet.header.dest = 0;
    sif_reset_iop_packet.arglen = arglen;
    sif_reset_iop_packet.header.cid = 0x80000003;
    sif_reset_iop_packet.header.dsize = 0;
    sif_reset_iop_packet.header.psize = sizeof(SifResetPacket);
    dma.data = (u32)&sif_reset_iop_packet;
    dma.addr = addr;
    dma.size = sizeof(SifResetPacket);
    dma.mode = 0x44;
    sif_process_cmd_queue_b(&sif_reset_iop_packet, sizeof(SifResetPacket));
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dma, 1)) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}

/* Checks whether the IOP has finished resetting and returns 1 if so. */
/* rac1-decomp src/core/sif/reset_iop.c: sce_sif_sync_iop() */
int iop_is_reset_done(void) {
    if ((int)sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND) {
        libc_clear_flag();
        return 1;
    }
    return 0;
}

/* rac1-decomp src/core/0011D0D0.c: func_0011D248 */
/* sceSifRebootIop: reset the IOP with "rom0:UDNL " + img (at most 80
   characters). Adapted from Lombyte (GPL-3.0) for PAL. */
int sceSifRebootIop(char *img) {
    char *prefix = iop_reboot_udnl_prefix;
    char param[80];
    char *p;
    char *d;

    p = img;
    while (*p) {
        p++;
    }
    if ((unsigned int)(p + 11 - img) > 80) {
        printf_to_deci2_console(iop_reboot_parameter_too_long_format, img);
        return 0;
    }
    sceSifInitRpc(0);
    sif_cmd_shutdown();
    d = param;
    while (*prefix) {
        *d++ = *prefix++;
    }
    while (*img) {
        *d++ = *img++;
    }
    *d = 0;
    return sceSifResetIop(param, 0);
}

ASM_FUNC("asm/core", func_0011EFF0);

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
/* Copies a block of memory one word at a time. Returns 0. */
int mem_copy_words(int *dst, int *src, unsigned int nbytes) {
    unsigned int i;
    for (i = 0; i < nbytes >> 2; i++) {
        *dst++ = *src++;
    }
    return 0;
}

ASM_FUNC("asm/core", func_0011F038);

ASM_FUNC("asm/core", func_0011F048);

/* rac1-decomp src/core/0011D0D0.c: func_0011D3C8 */
/* set_syscall returns nothing: declared int, its result register
   pushed the loop test to $v1. */
/* Sets up the console hardware tables at start-up and copies a small boot block into place. */
int boot_init_hardware(void) {
    int *init_table = tlb_syscall_registration_pairs;
    TlbSyscallPair *entry;
    unsigned int i;
    int old;
    int value;

    set_syscall(init_table[0], init_table[1]);
    kcopy((void *)0x80075000, tlb_init_syscall_payload, 0x330);
    FlushCache(0);
    FlushCache(2);
    set_syscall(init_table[2], init_table[3]);
    set_syscall(init_table[4], init_table[5]);

    entry = (TlbSyscallPair *)(init_table + 6);
    for (i = 3; i < 8; i++) {
        old = get_entry_address(entry->a);
        set_syscall(entry->a, old);
        entry++;
    }

    value = get_entry_address(3);
    saved_syscall_3_handler = value;
    return value;
}

ASM_FUNC("asm/core", func_0011F120);

/* rac1-decomp src/core/0011D0D0.c: func_0011D4A0 */
/* Set up the TLB for the machine's memory size: the 32 MB layout
   (init_tlb_32mb) when GetMemorySize reports 0x2000000, the kernel's own
   routine (InitTLB) otherwise. Returns its callees' values: retail
   keeps the frame and calls both, and 2.9-ee turns both arms into tail
   jumps (44 bytes against 64) when it is void. */
/* Picks the memory map setup that matches the console memory size. */
int boot_setup_tlb_for_mem_size(void) {
    if (GetMemorySize() == 0x2000000) {
        return init_tlb_32mb();
    } else {
        return InitTLB();
    }
}

ASM_FUNC("asm/core", func_0011F170);

/* Original assembly: privileged exception handler (k0 frame, CP0 Status/Cause/EPC,
 * HI1/LO1 and SA saves, sync.p, eret) with $at as a working register. */
ASM_FUNC("asm/core", func_0011F364);
