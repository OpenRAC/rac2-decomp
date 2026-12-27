#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int cd_scmd_sema;


extern char cd_scmd_client[];


extern int cd_scmd_result;

extern volatile int cd_callback_num;


extern int cd_debug;

extern char cd_read_clock_before_rpc_debug_message[];

extern char cd_read_clock_after_copy_debug_message[];

typedef struct {
    char b[8];
} CdClock;


typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    volatile int (*sceGsVSCfunc)(int);
    int sceGsVSCid;
} sceGsGParam;


          /* sceGsGetGParam */
extern int GsPutIMR();

                /* GsPutIMR */
extern int RemoveIntcHandler();

                /* RemoveIntcHandler */
extern int kernel_process_queue_entry();

extern void set_gs_crt(int, int, int);

extern int cd_ncmd_sema;
extern int cd_read_pending;
extern int cd_scmd_check_ready(int);
extern char cd_ncmd_client[];
extern int cd_debug;
extern int sceCdDiskReady(void);
extern int cd_read_mode_flags NOT_SDA;
extern char native_cd_read_request[];
extern char native_cd_read_completion_buffer[];
extern int native_cd_read_response NOT_SDA;
extern char native_cd_read_submit_debug_message[];
extern char native_cd_read_queued_debug_message[];
extern volatile int cd_callback_num;
extern void cd_read_end_callback();


typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 sectors;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
} SceCdReadReq;

/* rac1-decomp src/core/00121750.c: func_001253A8 */
/* Starts reading sectors from the disc into a memory buffer. */
int sceCdRead(int lba, int sectors, void *buf, unsigned char *mode) {
    SceCdReadReq *req = native_cd_read_request;
    int byte_count;
    int rpc_result;

    if ((cd_read_mode_flags & 1) == 0) {
        if (sceCdDiskReady() == 6) {
            return 0;
        }
    }
    if (cd_scmd_check_ready(4) == 0) {
        return 0;
    }

    req->unk_00 = lba;
    req->sectors = sectors;
    req->unk_08 = buf;
    ((u8 *)req)[0xC] = mode[0];
    ((u8 *)req)[0xD] = mode[1];
    ((u8 *)req)[0xE] = mode[2];
    req->unk_10 = native_cd_read_completion_buffer;
    req->unk_14 = &native_cd_read_response;

    switch (mode[2]) {
    case 1:
        byte_count = sectors * 0x918;
        break;
    case 2:
        byte_count = sectors * 0x924;
        break;
    case 0:
    default:
        byte_count = sectors << 11;
        break;
    }

    native_cd_read_response = 0;
    if ((*(volatile int *)&cd_read_mode_flags & 2) == 0) {
        sif_process_cmd_queue_b(buf, byte_count);
    }
    sif_process_cmd_queue_b(native_cd_read_completion_buffer, 0x90);
    sif_process_cmd_queue_b(req, 0x18);
    sif_process_cmd_queue_b(&native_cd_read_response, 4);
    if (cd_debug > 0) {
        printf_to_deci2_console(native_cd_read_submit_debug_message);
    }

    cd_callback_num = 1;
    *(volatile int *)&cd_read_pending = 1;
    rpc_result = sceSifCallRpc(cd_ncmd_client, 1, 1, req, 0x18, 0, 0,
                      cd_read_end_callback, native_cd_read_completion_buffer);
    if (rpc_result < 0) {
        cd_callback_num = 0;
        cd_read_pending = 0;
        SignalSema(*(volatile int *)&cd_ncmd_sema);
        return 0;
    }
    if (cd_debug > 0) {
        printf_to_deci2_console(native_cd_read_queued_debug_message);
    }
    return 1;
}

/* rac1-decomp src/core/00121750.c: func_00121930 */
/* sceCdGetError, sceCdDiskReady's sibling: S-command 3, RPC 4, and -1
   rather than 0 as the failure result.

   The RPC failure is handled first (SignalSema, return -1), then the
   success path. That is the layout retail has, and it keeps 2.9-ee from
   cross-jumping the two `return -1` tails into one (SIZE 144/152 with
   the success path first, which 2.95.3 needed). */
/* Asks the CD drive for its last error code. */
int sceCdGetError(void) {
    int result;

    if (cd_ncmd_check_ready(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(cd_scmd_client, 4, 0, 0, 0, &cd_scmd_result, 4, 0, 0) < 0) {
        SignalSema(cd_scmd_sema);
        return -1;
    }
    result = *(int *)((unsigned int)&cd_scmd_result | 0x20000000);
    SignalSema(cd_scmd_sema);
    return result;
}

/* rac1-decomp src/core/00121750.c: func_001219C8 */
/* sceCdBreak, sibling of sceCdGetError: S-command 0x1E, RPC 0x16 on
   cd_scmd_client under the cd_scmd_sema semaphore, with the cd_callback_num busy flag
   set around it; returns the reply word read uncached. The volatile flag
   and semaphore reads stay out of the delay slots, where reorg never puts
   a volatile access (this module sees its globals as volatile, as
   cdvd000.o does).

   As in sceCdGetError, the RPC failure path comes first: with the success
   path first 2.9-ee merges the two `return 0` tails (SIZE 176/184). */
/* Stops the CD command that is running and returns the drive reply. */
int sceCdBreak(void) {
    int result;

    if (cd_ncmd_check_ready(0x1E) == 0) {
        return 0;
    }
    cd_callback_num = 8;
    if (sceSifCallRpc(cd_scmd_client, 0x16, 0, 0, 0, &cd_scmd_result, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&cd_scmd_sema);
        cd_callback_num = 0;
        return 0;
    }
    cd_callback_num = 0;
    result = *(int *)((unsigned int)&cd_scmd_result | 0x20000000);
    SignalSema(*(volatile int *)&cd_scmd_sema);
    return result;
}

/* rac1-decomp src/core/00121750.c: func_00121A80 */
/* sceCdReadClock: S-command 0xF, RPC 1 with a 0x10-byte reply; the
   8-byte clock after the status word is copied out uncached. Failure
   path first, as in sceCdGetError. */
/* Reads the clock from the CD drive into a small structure. */
int sceCdReadClock(CdClock *clock_out) {
    int status;

    if (cd_ncmd_check_ready(0xF) == 0) {
        return 0;
    }
    if (cd_debug > 0) {
        printf_to_deci2_console(cd_read_clock_before_rpc_debug_message);
    }
    if (sceSifCallRpc(cd_scmd_client, 1, 0, 0, 0, &cd_scmd_result, 0x10, 0, 0) < 0) {
        SignalSema(cd_scmd_sema);
        return 0;
    }
    *clock_out = *(CdClock *)(((unsigned int)&cd_scmd_result + 4) | 0x20000000);
    if (cd_debug > 0) {
        printf_to_deci2_console(cd_read_clock_after_copy_debug_message);
    }
    status = *(int *)((unsigned int)&cd_scmd_result | 0x20000000);
    SignalSema(cd_scmd_sema);
    return status;
}

/* rac1-decomp src/core/00121750.c: func_00121B78 */
  /* SetGsCrt */

/* sceGsResetGraph. Adapted from Lombyte (GPL-3.0) for PAL. */
/* Resets the graphics chip and stores the screen mode settings. */
void sceGsResetGraph(short mode, short inter, short out, short ff) {
    sceGsGParam *g_param;

    switch (mode) {
    case 0:
        g_param = (sceGsGParam *)gfx_get_data_block_address();
        GS_CSR = 0x200;
        g_param->sceGsInterMode = inter;
        g_param->sceGsOutMode = out;
        g_param->sceGsVersion = (short)((GS_CSR >> 16) & 0xFF);
        GsPutIMR(0xFF00);
        g_param->sceGsFFMode = (ff != 0);
        if (g_param->sceGsVSCfunc != 0) {
            kernel_process_queue_entry(2);
            RemoveIntcHandler(2, g_param->sceGsVSCid);
            g_param->sceGsVSCfunc = 0;
            g_param->sceGsVSCid = 0;
        }
        set_gs_crt(inter & 1, out & 0xFF, ff & 1);
        break;
    case 1:
        GS_CSR = 0x100;
        break;
    case 5:
        g_param = (sceGsGParam *)gfx_get_data_block_address();
        g_param->sceGsFFMode = (ff != 0);
        g_param->sceGsInterMode = inter;
        g_param->sceGsOutMode = out;
        g_param->sceGsVersion = (short)((GS_CSR >> 16) & 0xFF);
        set_gs_crt(inter & 1, out & 0xFF, ff & 1);
        break;
    }
}
