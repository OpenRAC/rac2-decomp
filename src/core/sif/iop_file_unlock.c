#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>

extern int fio_wait_sema;

extern int fio_wait_sema NOT_SDA;

extern int memcmp();

extern char g_iop_loadfile_reference[];

extern char FsResetBuffer[];

extern int server_version_record_address;

extern s32 iop_file_buffers_equal(void);

extern int FsResetState;

/* rac1-decomp src/core/00119D88.c: func_0011BC70 */
/* A tail jump with the argument load in its delay slot (`lui / j /
   lw`), as 2.9-ee, which builds this SDK object, emits it. */
/* Releases the file system lock. */
void iop_file_unlock(void) {
    SignalSema(fio_wait_sema);
}

ASM_FUNC("asm/core", func_0011DDD8);

extern int fio_iob_sema;
extern char fio_iob[];
extern s32 fs_double_buffered[];
extern u8 fs_receive_buffers[];
struct RpcCb { void (*cb)(void *); void *data; };
extern struct RpcCb fs_user_callback;
extern char fs_receive_interrupt_handler_data[];
extern char fio_rpc_client[];
extern char fio_rpc_result[];
extern char *fs_init_completion_buffer_addresses[];
extern char FsResetBuffer[];
extern int FsResetState;
extern void iop_file_handle_reply();
extern void fs_user_callback_handler();
struct W4 { char b[4]; };
extern void sceSifAddCmdHandler(int arg0, int arg1, int arg2);
extern void iop_file_init_semaphores(void);

/* rac1-decomp src/core/00119D88.c: func_0011DE08 */
/* Starts up the file system link to the IOP: waits for the file server, clears the file table and sets up the reply buffers. */
s32 iop_file_init_client(void) {
    s32 result, i;
    char *slot;
    struct W4 version_word;
    s32 *q;

    struct RpcCb *rq = &fs_user_callback;
    sceSifInitRpc(0);
    fs_user_callback.cb = 0;
    rq->data = 0;
    result = DIntr();
    sceSifAddCmdHandler(0x80000011, (int)iop_file_handle_reply, (int)fs_receive_interrupt_handler_data);
    sceSifAddCmdHandler(0x80000013, (int)fs_user_callback_handler, (int)rq);
    if (result != 0) {
        EIntr();
    }
    for (;;) {
        result = sceSifBindRpc(fio_rpc_client, 0x80000001, 0);
        if (result < 0) {
            return -1;
        }
        if (*(s32 *)(fio_rpc_client + 0x24) != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
        }
    }
    iop_file_init_semaphores();
    WaitSema(fio_iob_sema);
    for (slot = fio_iob; slot < fio_iob + 0x200; slot += 0x10) {
        *(s32 *)(slot + 4) = 0;
    }
    SignalSema(fio_iob_sema);
    fs_init_completion_buffer_addresses[0] = fs_receive_buffers;
    fs_init_completion_buffer_addresses[1] = fs_receive_buffers + 0x440;
    result = sceSifCallRpc(fio_rpc_client, 0xFF, 0, fs_init_completion_buffer_addresses, 8, fio_rpc_result, 8, 0, 0);
    if (result < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(struct W4 *)FsResetBuffer = *(struct W4 *)((u32)fio_rpc_result | 0x20000000);
    version_word = *(struct W4 *)((u32)(fio_rpc_result + 4) | 0x20000000);
    fs_double_buffered[0] = (*(s32 *)&version_word == 2);
    FsResetState = 1;
    return 0;
}

/* rac1-decomp src/core/00119D88.c: func_0011BEB8 */
/* Three-way compare-and-confirm: the slot FsResetBuffer has to agree with
   the scratch buffer g_iop_loadfile_reference, then with the handle server_version_record_address, and
   finally the two of those with each other. Only the last comparison's
   result is reported, as a 0/1.

   The two globals are bound to locals, buffer first, purely to fix the
   order the compiler materialises their %hi halves in: used directly,
   the slot's lui comes first and the function is 4/140. Declaration
   order of the locals decides it. */
/* Compares three small buffers to see whether they all agree. Returns 1 only if they do. */
int iop_file_buffers_equal(void) {
    char *buf = g_iop_loadfile_reference;
    char *slot = FsResetBuffer;
    int result = 0;

    if (memcmp(slot, buf, 4) != 0 &&
        memcmp(slot, server_version_record_address, 4) != 0) {
        result = memcmp(buf, server_version_record_address, 4) != 0;
    }
    return result;
}

/* rac1-decomp src/core/00119D88.c: func_0011BF48 */
/* Marks the file system as not ready and clears its saved buffer. */
int iop_file_reset_state(void) {
    FsResetState = 0;
    memset(FsResetBuffer, 0, 0x4);
    return 0;
}
