#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include "globals/r1_d00156980.h"
#include <stdarg.h>

   /* CreateSema */

     /* DeleteSema */

typedef char *va_list_1BF80;

struct FsOpenRequest {
    s32 completion_semaphore;
    void *result;
    s32 result_size;
    s32 flags;
    s32 mode;
    char path[0x400];
    s32 slot;
};

struct SemaphoreParameters {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    s32 attr;
    s32 option;
};

struct SifFileSlot {
    s32 fd;
    s32 flags;
    s32 reserved8;
    s32 reservedC;
};

extern s32 FsResetState[];

extern s32 fio_iob_sema[];

extern struct FsOpenRequest fs_rpc_send_buffer;

extern u8 fio_rpc_result[];

extern struct SifFileSlot fio_iob[];

extern u8 fio_rpc_client[];


extern s32 DeleteSema_1BF80(s32) __asm__("func_0011AC30");



extern s32 iop_file_buffers_equal(void);


extern s32 iop_file_init_client(void);

/* rac1-decomp src/core/00119D88.c: func_0011BF80 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/sdk/library/sceopen.c, sceOpen. */
/* Opens a file on the IOP and returns a file number, or a negative error code. */
s32 sceOpen(const u8 *path, s32 flags, ...)
{
    struct SemaphoreParameters semaphore_parameters;
    va_list_1BF80 arguments;
    s32 result;
    s32 path_index;
    s32 slot_mutex;
    s32 mode;
    s32 completion_semaphore;
    s32 slot_index;
    s32 return_value;
    struct SifFileSlot *file_slot;
    struct FsOpenRequest *request;

    request = &fs_rpc_send_buffer;
    /* The six remaining EE argument registers occupy eight bytes each. */
    arguments = __builtin_next_arg(flags) - 0x30;
    iop_file_lock(0);
    if (FsResetState[0] == 0) {
        iop_file_init_client();
    }
    if (iop_file_buffers_equal() != 0) {
        iop_file_unlock();
        return -0x10004;
    }
    file_slot = iop_file_alloc_slot();
    if (file_slot == 0) {
        iop_file_unlock();
        return -0x13;
    }
    mode = *(s32 *)arguments;
    for (path_index = 0; path_index < 0x400; path_index++) {
        if ((request->path[path_index] = path[path_index]) == 0) {
            break;
        }
    }
    if (path_index == 0x400) {
        request->path[0x3FF] = 0;
    }
    slot_index = file_slot - fio_iob;
    request->flags = (s32) (flags & 0x6FFFFFFF);
    request->mode = mode;
    semaphore_parameters.max_count = 1;
    request->slot = slot_index;
    semaphore_parameters.init_count = 0;
    semaphore_parameters.option = 0;
    completion_semaphore = CreateSema(&semaphore_parameters);
    request->result = &result;
    request->completion_semaphore = completion_semaphore;
    request->result_size = 4;
    if (sceSifCallRpc(fio_rpc_client, 0, 0, &fs_rpc_send_buffer, 0x418, fio_rpc_result, 4, 0, 0) < 0) {
        DeleteSema_1BF80(completion_semaphore);
        iop_file_unlock();
        return -0xB;
    }
    return_value = *(u32 *)((u32) fio_rpc_result | 0x20000000);
    iop_file_unlock();
    if (return_value == 0) {
        DeleteSema_1BF80(completion_semaphore);
        return -0xB;
    }
    WaitSema(completion_semaphore);
    DeleteSema_1BF80(completion_semaphore);
    if (result < 0) {
        WaitSema(fio_iob_sema[0]);
        file_slot->flags = 0;
        SignalSema(fio_iob_sema[0]);
        return result;
    }
    return_value = slot_index;
    WaitSema(fio_iob_sema[0]);
    slot_mutex = fio_iob_sema[0];
    file_slot->fd = result;
    file_slot->flags = (s32) (file_slot->flags | flags);
    SignalSema(slot_mutex);
    return return_value;
}
