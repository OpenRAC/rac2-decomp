#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int sceDmaPutEnv(void *);

typedef struct {
    unsigned char sts;
    unsigned char std;
    unsigned char mfd;
    unsigned char rcyc;
    unsigned short express;
    unsigned short notify;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    unsigned int rbmsk;
} sceDmaEnv;

extern unsigned char dma_sts_channel_codes[];

extern unsigned char dma_std_control_encodings[];

extern unsigned char dma_mfd_control_encodings[];

extern sceDmaEnv dma_last_applied_environment;


extern int sceDmaPause(void *);


extern int g_mc_sema;

extern char g_mc_rpc_client[];

extern char g_mc_rpc_result[];


extern char g_mc_get_dir_request[];


extern int g_mc_result_code;

extern int sceMcOpen(int, int, int, int);

/* rac1-decomp src/core/00123168.c: func_001233E8 */
/* sceDmaPutEnv. Adapted from Lombyte (GPL-3.0) for PAL. */
/* Applies a DMA settings block to the DMA controller registers, and returns a negative number if any value is out of range. */
int sceDmaPutEnv(void *env_ptr) {
    sceDmaEnv *env = env_ptr;
    unsigned int ctrl;
    unsigned int pcr;
    unsigned int sqwc;
    unsigned int rbor;
    unsigned int rbsr;

    ctrl = D_CTRL;
    pcr = D_PCR;
    sqwc = D_SQWC;
    rbor = D_RBOR;
    rbsr = D_RBSR;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (dma_sts_channel_codes[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (dma_std_control_encodings[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (dma_mfd_control_encodings[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (unsigned int)env->rbadr;
    rbsr = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = rbor;
    D_RBSR = rbsr;
    dma_last_applied_environment = *env;
    return 0;
}

extern int dma_convert_scratchpad_address(int);

extern void dma_wait_channel_done(void *);

/* Resets a DMA channel record and stores a converted value in it. */
void dma_reset_channel_state(int *channel, int input) {
    int converted = dma_convert_scratchpad_address(input);

    dma_wait_channel_done(channel);
    if ((unsigned int)channel[12] != 0xFFFFFFFF) {
        channel[12] = converted;
    }
    channel[8] = 0;
    channel[0] = (channel[0] & ~0xC) | 0x105;
}


/* rac1-decomp src/core/00123168.c: func_00123650 */
/*
 * sceDmaPause: DI (DIntr), force D_ENABLEW.CPND (0x10000) if
 * D_ENABLER has it clear, read D_CTRL (a volatile read for its side
 * effect only), clear the channel's CHCR.STR (bit 8), restore
 * D_ENABLEW, EI (EIntr) if DI said interrupts were on, and
 * return the old CHCR.
 *
 * Exact under 2.9-ee. The mask has to be an unsigned constant
 * (`old & 0xFFFFFEFF`; `~0x100` is one addiu, SIZE 148), and the channel
 * word goes through a `volatile unsigned int *`, which keeps its load
 * after the D_CTRL read and gives retail's $4-$7 allocation. Under
 * 2.95.3 the same C differs in the prologue order only (8/152).
 */
/* Pauses a DMA channel with interrupts off and returns its old control value. */
int sceDmaPause(void *channel_addr) {
    volatile unsigned int *chcr = channel_addr;
    int int_was_on;
    unsigned int saved_enable, old_chcr;
    int_was_on = DIntr();
    saved_enable = D_ENABLER;
    if ((saved_enable & 0x10000) == 0)
        D_ENABLEW = saved_enable | 0x10000;
    D_CTRL;
    old_chcr = *chcr;
    *chcr = old_chcr & 0xFFFFFEFF;
    D_ENABLEW = saved_enable;
    if (int_was_on != 0) EIntr();
    return old_chcr;
}

typedef struct {
    char pad[0x24];
    void *serve;
} SifRpcClientData;

extern int sceMcSync(int, int *, int *);
extern char g_mc_format_request[];
extern char mc_rpc_bind_error_message[];
extern char mcserv_old_release_message[];
extern char mcman_old_release_message[];

/* rac1-decomp src/core/001236F0.c: func_001236F0 */
/* sceMcInit (libmc): one-shot init. Creates the module semaphore if not yet
   valid, resets any pending command (sceMcSync), takes the semaphore, brings up
   the SIF RPC layer and loops binding the IOP memory-card RPC server (0x80000400)
   until the client data's serve pointer is set, busy-waiting between binds; a
   bind failure prints and hangs forever. Once bound, issues RPC 0xFE (a
   handshake/version query) and validates the two version words in the reply,
   printing and clearing serve on any failure. */
/* Starts up the memory card library: finds the memory card server and checks its version. */
int sceMcInit(void) {
    int sema_param[8];
    int *reply;
    int i;
    int result;

    if (g_mc_sema < 0) {
        sema_param[5] = 0;
        sema_param[2] = 1;
        sema_param[1] = 1;
        g_mc_sema = CreateSema(sema_param);
    }
    sceMcSync(0, 0, 0);
    WaitSema(g_mc_sema);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(g_mc_rpc_client, 0x80000400, 0) < 0) {
            printf_to_deci2_console(mc_rpc_bind_error_message);
            for (;;) ;
        }
        if (((SifRpcClientData *)g_mc_rpc_client)->serve != 0) break;
        for (i = 0x100000; i != 0; i--) ;
    }
    result = sceSifCallRpc(g_mc_rpc_client, 0xFE, 0, g_mc_format_request, 0x30, g_mc_rpc_result, 0xC, 0, 0);
    SignalSema(g_mc_sema);
    if (result < 0) {
        ((SifRpcClientData *)g_mc_rpc_client)->serve = 0;
        return result - 100;
    }
    reply = (int *)g_mc_rpc_result;
    if (reply[1] < 0x20A) {
        printf_to_deci2_console(mcserv_old_release_message);
        ((SifRpcClientData *)g_mc_rpc_client)->serve = 0;
        return -0x78;
    }
    if (reply[2] < 0x20E) {
        printf_to_deci2_console(mcman_old_release_message);
        ((SifRpcClientData *)g_mc_rpc_client)->serve = 0;
        return -0x79;
    }
    return *(int *)g_mc_rpc_result;
}


typedef struct {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 mode;
} SceMcOpenRequest;

/* rac1-decomp src/core/001236F0.c: func_001238B0 */
/* sceMcOpen(port, slot, fname, mode) (libmc): same RPC-wrapper shape as
   sceMcDelete (sceMcDelete) but with the flags/mode argument stored to
   the descriptor's +0x8 word instead of a hardcoded 0, and RPC command 2. */
/* Opens a file on a memory card and returns a request handle, or a negative error. */
int sceMcOpen(int port, int slot, int fname_addr, int mode) {
    char *client = g_mc_rpc_client;
    char *fname = (char *)fname_addr;
    SceMcOpenRequest *request;
    int result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    if (fname == 0 || *fname == 0) {
        SignalSema(g_mc_sema);
        return -210;
    }
    strncpy(g_mc_get_dir_request + 0x14, fname, 0x3FF);
    request = g_mc_get_dir_request;
    request->port = port;
    ((u8 *)request)[0x413] = 0;
    request->mode = mode;
    request->slot = slot;
    result = sceSifCallRpc(client, 2, 1, request, 0x414, g_mc_rpc_result, 4, 0, 0);
    if (result == 0) {
        g_mc_result_code = 2;
    } else {
        SignalSema(g_mc_sema);
    }
    return result;
}
