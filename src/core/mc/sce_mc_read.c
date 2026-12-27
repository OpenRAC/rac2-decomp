#include "common.h"
#include "structs.h"
#include "game/gameplay.h"


extern int g_mc_sema;

extern char g_mc_rpc_client[];

extern struct McWriteReq g_mc_format_request;

extern char g_mc_rpc_result[];


extern int g_mc_result_code;

extern char mc_rpc_end_data[];


extern void mc_copy_read_edge_bytes(void *);


struct McClient {
    unsigned char reserved_00[0x24];
    int is_initialized;
};

struct McWriteReq {
    int file_descriptor;
    int port;
    int slot;
    int size;
    int offset;
    unsigned int origin;
    int buffer;
    int reserved_1c;
    unsigned char data[0x10];
};

extern struct McClient g_mc_rpc_client_c __asm__("D_00141B00");


extern void SetAlarm(int, void *, int);

extern int GetThreadId(void);

extern int SleepThread(void);

extern void mc_flush(int, unsigned short, void *);

extern void mc_delay_thread(int);

/* rac1-decomp src/core/001236F0.c: func_00123C30 */
/* Starts reading bytes from an open memory card file into a buffer. */
int sceMcRead(int fd, void *buf, int nbyte) {
    char *client = g_mc_rpc_client;
    int *request;
    char *next;
    int result;

    if (*(int *)(client + 0x24) == 0) {
        return -100;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -200;
    }
    request = &g_mc_format_request;
    next = mc_rpc_end_data;
    request[0] = fd;
    request[7] = (int)next;
    sif_process_cmd_queue_b((void *)(request[6] = (int)buf), request[3] = nbyte);
    sif_process_cmd_queue_b(next, 0xC0);
    result = sceSifCallRpc(client, 5, 1, request, 0x30, g_mc_rpc_result, 4, mc_copy_read_edge_bytes, next);
    if (result == 0) {
        g_mc_result_code = 5;
    } else {
        SignalSema(g_mc_sema);
    }
    return result;
}

/* rac1-decomp src/core/001236F0.c: func_00123D48 */
/* sceMcWrite: copies the unaligned lead of the buffer into the request, sends RPC 6. Adapted from Lombyte (GPL-3.0) for PAL: src/sdk/storage/memory_card/sce_mc_write.c, sceMcWrite. */
/* Starts writing bytes from a buffer to an open memory card file. */
int sceMcWrite(int fd, unsigned char *buffer, int size) {
    int rpc_result;
    unsigned int i;
    int root_off;
    int base;

    if (g_mc_rpc_client_c.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(g_mc_sema) < 0) {
        return -0xC8;
    }
    g_mc_format_request.file_descriptor = fd;
    if (size < 0x11) {
        g_mc_format_request.origin = size;
        g_mc_format_request.size = 0;
        g_mc_format_request.buffer = 0;
    } else {
        base = (int)buffer - 0x10;
        root_off = ((int)(buffer - 1) & 0xFFFFFFF0) - base;
        g_mc_format_request.size = size - root_off;
        g_mc_format_request.origin = root_off;
        g_mc_format_request.buffer = (int)(buffer + root_off);
    }
    for (i = 0; i < g_mc_format_request.origin; i++) {
        g_mc_format_request.data[i] = buffer[i];
    }
    FlushCache(0);
    rpc_result = sceSifCallRpc(&g_mc_rpc_client_c, 6, 1, &g_mc_format_request, 0x30, g_mc_rpc_result, 4, 0, 0);
    if (rpc_result == 0) {
        g_mc_result_code = 6;
    } else {
        SignalSema(g_mc_sema);
    }
    return rpc_result;
}

ASM_FUNC("asm/core", mc_flush);

/* rac1-decomp src/core/001236F0.c: func_00123EE8 */
/* mcDelayThread (libmc): sleep this thread until an alarm of `time`
   h-lines wakes it: SetAlarm (SetAlarm) with mcHearAlarm
   (mc_flush) on GetThreadId(), then SleepThread(). */
/* Makes the current thread sleep for a short time while it waits for the memory card. */
void mc_delay_thread(int time) {
    SetAlarm((unsigned short)time, mc_flush, GetThreadId());
    SleepThread();
}
