#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include "globals/r1_d00156980.h"
#include <stdarg.h>

   /* CreateSema */

     /* DeleteSema */

struct SifFileSlot {
    s32 fd;
    s32 flags;
    s32 reserved8;
    s32 reservedC;
};

struct SemaphoreParameters2 {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
};

extern volatile s32 fio_async_semas[];

struct SifClient {
    u8 pad[0x28];
};

struct FsReadRequest {
    s32 completion_semaphore;
    void *result;
    s32 result_size;
    s32 fd;
    void *buffer;
    s32 length;
    s32 reserved18;
    s32 slot;
};

extern struct FsReadRequest fs_rpc_send_buffer;

extern s32 FsResetState[];

extern s32 fio_async_table_sema[];

extern u8 fio_rpc_result[];

extern struct SifFileSlot fio_iob[];

extern struct SifClient fio_rpc_client;






/* rac1-decomp src/core/00119D88.c: func_0011C5C0 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/sdk/library/sceRead.c, sceRead. */
/* Reads bytes from an open file into a buffer. Returns the byte count or a negative error code. */
s32 sceRead(s32 fd, void *buffer, s32 length)
{
    struct FsReadRequest *request;
    struct SifFileSlot *file_slot;
    struct SemaphoreParameters2 semaphore_parameters;
    s32 result;
    s32 flags;
    s32 completion_semaphore;
    s32 async_index;
    volatile s32 *async_slot;
    s32 rpc_result;

    request = &fs_rpc_send_buffer;
    file_slot = iop_file_get_slot(fd);
    iop_file_lock(2);
    if (FsResetState[0] == 0) {
        iop_file_unlock();
        return -1;
    }
    if (file_slot == 0 || (flags = file_slot->flags) == 0) {
        iop_file_unlock();
        return -9;
    }
    request->fd = file_slot->fd;
    semaphore_parameters.max_count = 1;
    request->slot = file_slot - fio_iob;
    request->buffer = buffer;
    request->length = length;
    semaphore_parameters.init_count = 0;
    semaphore_parameters.option = 0;
    completion_semaphore = CreateSema(&semaphore_parameters);
    request->result = &result;
    request->result_size = 4;
    fs_rpc_send_buffer.completion_semaphore = completion_semaphore;
    if ((s16)flags & 0x8000) {
        WaitSema(fio_async_table_sema[0]);
        for (async_index = 0; async_index < 32; async_index++) {
            volatile s32 *async_semaphores = fio_async_semas;

            async_slot = async_semaphores + async_index;
            if (*async_slot == -1) {
                *async_slot = request->completion_semaphore;
                request->completion_semaphore = -request->completion_semaphore;
                break;
            }
        }
        SignalSema(fio_async_table_sema[0]);
    }
    if (!(flags & 0x20000000)) {
        sif_process_cmd_queue_b(buffer, length);
    }
    sif_process_cmd_queue_b(request, 0x20);
    if (sceSifCallRpc(&fio_rpc_client, 2, 0, &fs_rpc_send_buffer, 0x20, fio_rpc_result, 4, 0, 0) < 0) {
        DeleteSema(completion_semaphore);
        iop_file_unlock();
        return -11;
    }
    rpc_result = *(s32 *)((u32)fio_rpc_result | 0x20000000);
    iop_file_unlock();
    if (rpc_result == 0) {
        DeleteSema(completion_semaphore);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(completion_semaphore);
        return 0;
    }
    WaitSema(completion_semaphore);
    DeleteSema(completion_semaphore);
    return result;
}

extern int g_iop_remote_cmd_state;
extern char g_iop_remote_rpc_client[];
extern int g_iop_remote_rpc_result[];
extern int g_iop_remote_rpc_args[];

/* Sends a three-value command to the RPC server and returns its answer, or 0 if the server is not bound. */
int iop_remote_cmd_send3(int first, int second, int third) {
    if (g_iop_remote_cmd_state < 0)
        return 0;
    g_iop_remote_rpc_args[0] = second;
    g_iop_remote_rpc_args[1] = first;
    g_iop_remote_rpc_args[2] = third;
    if (sceSifCallRpc(g_iop_remote_rpc_client, 4, 0, g_iop_remote_rpc_args, 12, g_iop_remote_rpc_result, 4, 0, 0) < 0)
        return 0;
    return g_iop_remote_rpc_result[0];
}

extern int g_iop_remote_cmd_state;
extern char g_iop_remote_rpc_client[];
extern int g_iop_remote_rpc_result[];
extern int g_iop_remote_rpc_args[];

/* Sends a one-value command to the RPC server and returns its answer, or 0 if the server is not bound. */
int iop_remote_cmd_send1(int value) {
    if (g_iop_remote_cmd_state < 0)
        return 0;
    g_iop_remote_rpc_args[0] = value;
    if (sceSifCallRpc(g_iop_remote_rpc_client, 2, 0, g_iop_remote_rpc_args, 4, g_iop_remote_rpc_result, 4, 0, 0) < 0)
        return -1;
    return g_iop_remote_rpc_result[0];
}
