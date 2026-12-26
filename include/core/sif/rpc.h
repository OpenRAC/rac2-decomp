#ifndef CORE_SIF_RPC_H
#define CORE_SIF_RPC_H

#include "common.h"

/* From rac1-decomp (include/core/sif/rpc.h, GPL-3.0): only what the code here uses. */

/* An RPC client (sceSifClientData): bound to a server on the IOP by sceSifBindRpc. */
struct SifRpcClient {
    volatile s32 packet;
    volatile s32 request_id;
    s32 semaphore_id; /* 0x08: signalled when the call ends; -1: none */
    s32 mode; /* 0x0C */
    s32 command; /* 0x10 */
    s32 server_buffer; /* 0x14: the server's buffer on the IOP */
    s32 server_cbuffer; /* 0x18 */
    s32 end_callback; /* 0x1C */
    volatile s32 end_argument;
    s32 server; /* 0x24: 0 until the bind worked */
};

#define SIF_REG_SMFLAG 4 /* what the IOP is ready for: SIF_STAT_... */

#define SIF_STAT_BOOTEND 0x40000 /* the IOP is done with its reset */

/* An RPC packet: a slot of 64 bytes in a packet table. */
struct SifRpcPacket {
    u8 header[16]; /* 0x00: the SIF command header */
    s32 flags; /* 0x10: bit 0: in use; the slot index << 16 */
    s32 packet_address; /* 0x14 */
    s32 request_id; /* 0x18 */
    s32 client; /* 0x1C */
    s32 rpc_number; /* 0x20 */
    s32 send_size; /* 0x24 */
    s32 receive_address; /* 0x28 */
    s32 receive_size; /* 0x2C */
    s32 completion_mode; /* 0x30 */
    s32 server; /* 0x34 */
    u8 pad_38[8];
};

/* A server on the EE (sceSifServeData): only the fields used here. */
struct SifServeData {
    s32 command; /* 0x00: its id */
    u8 pad_04[52];
    struct SifServeData *link; /* 0x38: the next server of the queue */
    struct SifServeData *next; /* 0x3C */
};

/* A queue of servers (sceSifQueueData). */
struct SifQueueData {
    s32 key; /* 0x00: the thread that serves it, below 0 none */
    s32 active; /* 0x04: not 0: that thread is at work already */
    struct SifServeData *link; /* 0x08: its first server */
    void *start; /* 0x0C */
    void *end; /* 0x10 */
    struct SifQueueData *next; /* 0x14 */
};

#endif /* CORE_SIF_RPC_H */
