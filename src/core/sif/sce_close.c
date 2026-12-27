#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include "globals/r1_d00156980.h"
#include <stdarg.h>

   /* CreateSema */

     /* DeleteSema */

extern char fio_iob[];

extern int FsResetState;

typedef struct {
    int handle;
    int active;
} CloseIob;

typedef struct {
    int count;
    int maxCount;
    int initialCount;
    int waitThreads;
    int attr;
    int option;
} CloseSema;

extern R1D00156980 fs_rpc_send_buffer;

extern char fio_rpc_result[];

extern char fio_rpc_client[];


/* rac1-decomp src/core/00119D88.c: func_0011C208 */
/* sceClose: close a SIF file handle, adapted from Lombyte (GPL-3.0) for PAL. */
/* Closes a file number that was opened earlier. Returns 0 on success or a negative error code. */
int sceClose(unsigned int fd) {
    CloseSema sema;
    int result;
    int sid;
    int rpcResult;
    CloseIob *iob;
    R1D00156980 *state = &fs_rpc_send_buffer;

    iob = iop_file_get_slot(fd);
    iop_file_lock(1);
    if (FsResetState == 0) {
        iop_file_unlock();
        return -1;
    }
    if (iob == 0 || iob->active == 0) {
        iop_file_unlock();
        return -9;
    }
    state->handle = iob->handle;
    sema.maxCount = 1;
    state->unk_010 = ((char *)iob - fio_iob) >> 4;
    sema.initialCount = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    state->sema = sid;
    state->result = (int)&result;
    state->size = 4;
    rpcResult = sceSifCallRpc(fio_rpc_client, 1, 0, state, 0x14,
                                fio_rpc_result, 4, 0, 0);
    if (rpcResult < 0) {
        DeleteSema(sid);
        iop_file_unlock();
        return -11;
    }
    iob->active = 0;
    rpcResult = *(int *)((unsigned int)fio_rpc_result | 0x20000000);
    iop_file_unlock();
    if (rpcResult == 0) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    if (result < 0) {
        return result;
    }
    return 0;
}
