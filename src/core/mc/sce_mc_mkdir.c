#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include "structs/dma_regs.h"

extern int g_mc_result_code;

extern int sceMcOpen(int, int, int, int);


extern int g_mc_sema;

extern char g_mc_rpc_client[];

extern int g_mc_format_request;

extern char g_mc_rpc_result[];


extern void mc_copy_read_edge_bytes(void *);

/* rac1-decomp src/core/001236F0.c: func_001239D8 */
/* Makes a new folder on a memory card. It opens with a special mode and marks the command as a folder creation. */
int sceMcMkdir(int port, int slot, int dir_name) {
    int result = sceMcOpen(port, slot, dir_name, 0x40);
    if (result == 0) {
        g_mc_result_code = 0xB;
    }
    return result;
}

/* rac1-decomp src/core/001236F0.c: func_00123A10 */
/* RPC 3 on the client g_mc_rpc_client, in sceMcMkdir's shape: -100 with
   no server bound, -200 when the semaphore wait fails. */
/* Closes an open memory card file. */
int sceMcClose(int fd) {
    char *client = g_mc_rpc_client;
    int result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    g_mc_format_request = fd;
    result = sceSifCallRpc(client, 3, 1, &g_mc_format_request, 0x30, g_mc_rpc_result, 4, 0, 0);
    if (result == 0) {
        g_mc_result_code = 3;
    } else {
        SignalSema(g_mc_sema);
    }
    return result;
}

/* rac1-decomp src/core/001236F0.c: func_00123AC8 */
/* RPC 4, the same shape with three request words. `buf` is assigned
   after the semaphore call, so retail builds its address in a temp. */
/* Moves the read/write position inside an open memory card file. */
int sceMcSeek(int fd, int offset, int origin) {
    char *client = g_mc_rpc_client;
    int *request;
    int result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    request = &g_mc_format_request;
    request[0] = fd;
    request[4] = offset;
    request[5] = origin;
    result = sceSifCallRpc(client, 4, 1, request, 0x30, g_mc_rpc_result, 4, 0, 0);
    if (result == 0) {
        g_mc_result_code = 4;
    } else {
        SignalSema(g_mc_sema);
    }
    return result;
}

/* The parts of a read that are not 64-byte aligned: the IOP sends them apart, and the end callback copies them. */
typedef struct {
    int n0; /* 0x00: bytes before the first aligned line */
    int n1; /* 0x04: bytes after the last one */
    char *dst0; /* 0x08: where they go */
    char *dst1; /* 0x0C */
    char buf0[64]; /* 0x10 */
    char buf1[64]; /* 0x50 */
} CdRecv;

/*
 * Unpack a scratchpad-resident descriptor: arg0 is forced into the SPR
 * window (| 0x20000000), then two counted byte runs are copied out of
 * it -- the one at +0x10 to the pointer at +0x8 for the count at +0x0,
 * and the one at +0x50 to the pointer at +0xC for the count at +0x4.
 * The counts are re-read from the descriptor on every iteration, so
 * they are written out in full rather than cached.
 *
 * The explicit zero-trip guard around each do/while is what makes this
 * match, and it is worth knowing why. Written as a plain `for`, the
 * source base (p + 0x10) is loop-invariant, so GCC hoists it ABOVE the
 * guard; retail computes it BELOW, between the guard and the loop head.
 * That one position shifts the loop head by a word, which in turn costs
 * the alignment nop retail carries -- two instructions per loop, 16
 * bytes over the two loops. Spelling the guard yourself puts the
 * invariant where retail has it. (Folding the +0x10 into the load
 * offset instead of keeping a base pointer costs another 8.)
 */
/* Copies the leftover bytes at the start and end of a memory card read into the caller's buffer. */
/* rac1-decomp src/core/mc/memory_card.c: mc_read_fix_align() */
void mc_copy_read_edge_bytes(void *result) {
    CdRecv *p = (CdRecv *)((unsigned int)result | UNCACHED_SEGMENT);
    unsigned char *src;
    char *d;
    int i;

    if (p->n0 != 0) {
        d = p->dst0;
        i = 0;
        if (i < p->n0) {
            src = (unsigned char *)p->buf0;
            do {
                *d++ = src[i];
                i++;
            } while (i < p->n0);
        }
    }
    if (p->n1 != 0) {
        d = p->dst1;
        i = 0;
        if (i < p->n1) {
            src = (unsigned char *)p->buf1;
            do {
                *d++ = src[i];
                i++;
            } while (i < p->n1);
        }
    }
}
