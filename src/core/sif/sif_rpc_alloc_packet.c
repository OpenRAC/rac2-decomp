#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>
#include "core/sif/rpc.h"

           /* DI */

       /* sceSifSetReg */
extern void sif_rpc_finish_request(char *);

/*
 * sifrpc's _request_end: the completion handler for a request block. Two
 * command ids do extra work before the common teardown: 0x8000000A (RPC
 * call) runs the client's end callback, 0x80000009 (RPC bind) copies the
 * server, buff and cbuff back into it. Then, whatever the id was,
 * iSignalSema the client's semaphore if it has one, free its packet
 * (sif_rpc_free_packet) and clear the pointer. Exact under both compilers.
 *
 * Two levers (build-sn/try/sif_rpc_finish_request/RESULT.md):
 *  - Retail's dispatch is gcc's case-node decision tree rooted at
 *    0x8000000A, which a two-case switch never builds (at two nodes it
 *    stays a chain). The switch has a third case above 0x8000000A that
 *    shares the default's body: with one shared label the node stays in
 *    the case list, the three-node tree roots at the median, and the
 *    now-redundant test is deleted. Any value above 0x8000000A works;
 *    0x8000000C is ps2sdk's SIF_CMD_RPC_RDATA, a guess.
 *  - `o` is loaded inside each arm and reloaded only after the callback.
 *    (Re-read once after the switch it is also exact under 2.9-ee, whose
 *    -fstrict-aliasing drops the reload after the 0x80000009 stores, but
 *    2.95.3 keeps that reload.)
 */

extern void sif_rpc_handle_read_data(void *, void *);

extern void sif_rpc_handle_bind(void *, void *);

typedef struct {
    int packet;
    int requestId;
    int semaphoreId;
    char pad_C[0x4];
    int unk10;
    char pad_14[0x10];
    int server;
} BindClient;

typedef struct {
    char pad_0[0x14];
    int packetAddress;
    int requestId;
    int client;
    int service_id;
} BindPacket;

extern char sif_rpc_data[];

   /* CreateSema */

     /* DeleteSema */

typedef signed int s32_1B4C8;

extern s32_1B4C8 sceSifSendCmd();

extern void sif_rpc_handle_call(void *, void *);

extern void deci2_process_request(int thread_id);

/* The state of the RPC layer (sif_rpc_data). */
typedef struct {
    int pid; /* 0x00: the last request id */
    struct SifRpcPacket *pkt_table; /* 0x04 */
    int pkt_table_len; /* 0x08 */
    int unk_0C; /* 0x0C: only set to 0, as the next one */
    int unk_10; /* 0x10 */
    struct SifRpcPacket *rdata_table; /* 0x14: the reply packets, used as a ring */
    int rdata_table_len; /* 0x18 */
    void *client_table; /* 0x1C */
    int client_table_len; /* 0x20 */
    int rdata_table_idx; /* 0x24: the next reply packet */
    struct SifQueueData *active_queue; /* 0x28 */
} SifRpcData;

/* rac1-decomp src/core/00119D88.c: func_0011AFE8 */
/* Claim the first free 0x40-byte slot in the table {next_id, base,
   count} at arg0, with interrupts held off across the search. A claimed
   slot records its index and state in +0x10, points +0x14 at itself and
   takes the next id; id 0 is skipped, so after handing out 1 the
   counter jumps straight to 2. Returns the slot, or 0 if the table is
   full.

   Two shapes mattered. `i` must be assigned AFTER the DIntr
   call: initialised in its declaration it is live across the call, so
   it lands in a third callee-saved register and drags in a save/restore
   pair, where retail keeps it in $v1.

   And the id fan-in has to be written as an explicit if/ELSE with a
   separate assignment in each arm. Retail rematerialises `addiu $v1,$0,1`
   in the taken arm even though $v1 already holds that value, and no
   form that computes the value once -- including writing the redundant
   `id = 1;` after the store -- survives: the compiler folds it away and
   the function comes out 4 bytes short. Giving the two arms their own
   assignments to `id` keeps both definitions alive. */
/* Finds a free packet slot in the RPC packet table and hands it out with a fresh id. Returns 0 if the table is full. */
void *sif_rpc_alloc_packet(void *table_ptr) {
    SifRpcData *table = table_ptr;
    int slot_count;
    struct SifRpcPacket *slot;
    int i;
    int slot_id;
    int next_count;

    DIntr();
    slot_count = table->pkt_table_len;
    i = 0;
    slot = table->pkt_table;
    while (i < slot_count) {
        if ((slot->flags & 1) == 0) {
            slot->flags = (i << 16) | 5;
            next_count = table->pid + 1;
            table->pid = next_count;
            if (next_count == 1) {
                table->pid = next_count + 1;
                slot_id = 1;
            } else {
                slot_id = next_count;
            }
            slot->packet_address = (int)slot;
            slot->request_id = slot_id;
            EIntr();
            return slot;
        }
        i++;
        slot++;
    }
    EIntr();
    return 0;
}

/* Gives a packet slot back by clearing its id and its in-use flag. */
/* rac1-decomp src/core/kernel/kprintf.c: sif_rpc_free_packet() */
void sif_rpc_free_packet(void *packet) {
    struct SifRpcPacket *self = packet;
    unsigned int flags = self->flags;
    self->request_id = 0;
    self->flags = flags & ~1;
}


/*
 * REVERTED at 20/48 (same size). Semantics are certain:
 *
 *   int rem = arg0[9] % arg0[6];
 *   arg0[9] = rem + 1;
 *   return arg0[5] + (rem << 6);
 *
 * A wrapping counter: takes the modulo of field 0x24 by field 0x18,
 * writes back rem+1, and returns field 0x14 + rem*64 (a 64-byte-stride
 * table index). Every instruction matches retail including the div trap
 * guard; the residual is the allocator picking the opposite registers
 * for the divisor and the mfhi result ($2/$3 swapped versus retail),
 * which then reorders the tail so the store lands in the jr delay slot
 * where retail puts the addu. Tried: hoisting the base load into a
 * local, and naming rem+1 as a separate local -- neither changed the
 * allocation. Same open scratch-register question as rand.
 */
/* Hand out the next 0x40-byte slot of the ring {.., +0x14 base, +0x18
   count, .., +0x24 next}: take next modulo count, advance next past it,
   return the slot. The slot address has to be formed BEFORE the store of
   the new index: that is what gives retail's allocation (remainder in $v0,
   divisor in $v1) and its tail, `addiu` before `sll` and the `addu` in the
   jr delay slot. Storing first and indexing in the return is 20/48. */
/* The slot address is computed into a local before next = i + 1 is
   stored. */
/* Hands out the next response packet from a ring of packets, wrapping around at the end. */
/* rac1-decomp src/core/kernel/kprintf.c: sif_rpc_get_fpacket() */
void *sif_rpc_get_next_response_packet(void *rpc_data) {
    SifRpcData *p = rpc_data;
    int i = p->rdata_table_idx % p->rdata_table_len;
    struct SifRpcPacket *s = p->rdata_table + i;
    p->rdata_table_idx = i + 1;
    return s;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *client;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} SifRpcFinishRequest;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 sema_id;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
} SifRpcFinishRequestClient;

/* rac1-decomp src/core/00119D88.c: func_0011B0E0 */
/* Finishes an RPC request: runs any end callback, wakes the waiting thread and frees the packet. */
void sif_rpc_finish_request(char *request) {
    SifRpcFinishRequestClient *client;
    int sema_id;

    switch (((SifRpcFinishRequest *)request)->unk_20) {
    case 0x8000000A:
        client = ((SifRpcFinishRequest *)request)->client;
        if (client->unk_1C != 0) {
            (*(void (**)(int))(&client->unk_1C))(client->unk_20);
            client = ((SifRpcFinishRequest *)request)->client;
        }
        break;
    case 0x80000009:
        client = ((SifRpcFinishRequest *)request)->client;
        client->unk_24 = ((SifRpcFinishRequest *)request)->unk_24;
        client->unk_14 = ((SifRpcFinishRequest *)request)->unk_28;
        client->unk_18 = ((SifRpcFinishRequest *)request)->unk_2C;
        break;
    case 0x8000000C:
    default:
        client = ((SifRpcFinishRequest *)request)->client;
        break;
    }
    sema_id = client->sema_id;
    if (sema_id >= 0) {
        iSignalSema(sema_id);
    }
    sif_rpc_free_packet(*(void **)client);
    *(int *)client = 0;
}

/* rac1-decomp src/core/00119D88.c: func_0011B198 */
/* _request_rdata (libkernl.a:sifrpc.o): the sifcmd system handler for
   SIF_CMD_RPC_RDATA (0x8000000c). Grabs a free response packet
   (sif_rpc_get_next_response_packet = _rpc_get_fpacket), copies the requester's pkt_addr
   and recvbuf pointer (rdata's words 5 and 7) into the response, tags
   the response SIF_CMD_RPC_RDATA (word 8), then forwards the
   requester's src/dest/size (words 8/9/10) to the IOP as
   isceSifSendCmd(SIF_CMD_RPC_END, ...) (isceSifSendCmd). Void: the
   trailing call is a tail jump. Both copied fields have to be read into
   their own locals before either store: that is what puts pkt_addr in
   $a1 and recvbuf in $a0, matching retail (any other shape -- inline
   reads, one field hoisted, or reversed declaration order -- swaps that
   allocation or reloads recvbuf late). */
/* Answers a data request from the IOP by building a reply packet and sending it back. */
void sif_rpc_handle_read_data(void *rdata, void *data) {
    int *request = (int *)rdata;
    int *response = (int *)sif_rpc_get_next_response_packet(data);
    int pkt_addr = request[5];
    int recvbuf = request[7];

    response[5] = pkt_addr;
    response[7] = recvbuf;
    response[8] = 0x8000000C;
    isceSifSendCmd(0x80000008, (int)response, 0x40, request[8], request[9], request[10]);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *server_data;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ void *queue;
} SifRpcFindServerByIdQueue;

/* rac1-decomp src/core/00119D88.c: func_0011B1F8 */
/* Searches the list of servers for the one with the given id. Returns 0 if none is found. */
void *sif_rpc_find_server_by_id(int key, void *data_table) {
    SifRpcFindServerByIdQueue *queue = *(void **)((char *)data_table + 0x28);
    while (queue != 0) {
        void *server_data = queue->server_data;
        while (server_data != 0) {
            if (*(int *)server_data == key) {
                return server_data;
            }
            server_data = *(void **)((char *)server_data + 0x38);
        }
        queue = queue->queue;
    }
    return 0;
}

/* rac1-decomp src/core/00119D88.c: func_0011B248 */
/* _request_bind (libkernl.a:sifrpc.o): the sifcmd system handler for
   SIF_CMD_RPC_BIND (0x80000009). Grabs a free response packet
   (sif_rpc_get_next_response_packet = _rpc_get_fpacket), copies the requester's pkt_addr
   and cd (bind's words 5 and 7) into it, tags it SIF_CMD_RPC_BIND,
   looks up the requested service id (bind's word 8, search_svdata =
   sif_rpc_find_server_by_id) and fills in the server/buf/cbuf fields (words 9-11)
   from it if found, zeroing them otherwise, then forwards to the IOP as
   isceSifSendCmd(SIF_CMD_RPC_END, ...) (isceSifSendCmd). Matches
   ps2sdk's _request_bind field-for-field sifrpc.c.

   Two shapes mattered: pkt_addr and cd need their own locals declared
   in that order (pkt_addr first) even though cd is stored first --
   reversed, the two loads swap registers (sif_rpc_handle_read_data's lever again);
   and the not-found case has to be the `if` arm, sd-found the `else`
   (retail branches on `sd == 0` being false, i.e. `bnel`; writing the
   found case first inverts the branch, as in sif_rpc_handle_call). */
/* Answers a bind request from the IOP by looking up the server and sending its details back. */
void sif_rpc_handle_bind(void *bind, void *data) {
    int *request = (int *)bind;
    int *response = (int *)sif_rpc_get_next_response_packet(data);
    int pkt_addr = request[5];
    int cd = request[7];
    int *server_data;

    response[7] = cd;
    response[5] = pkt_addr;
    response[8] = 0x80000009;
    server_data = (int *)sif_rpc_find_server_by_id(request[8], data);
    if (server_data == 0) {
        response[9] = 0;
        response[10] = 0;
        response[11] = 0;
    } else {
        response[9] = (int)server_data;
        response[10] = server_data[2];
        response[11] = server_data[5];
    }
    isceSifSendCmd(0x80000008, (int)response, 0x40, 0, 0, 0);
}

/* rac1-decomp src/core/00119D88.c: func_0011B2F8 */
      /* WaitSema */

/* sceSifBindRpc. Adapted from Lombyte (GPL-3.0) for PAL. */
/* Connects a client to a server on the IOP and waits until the server answers. */
int sceSifBindRpc(void *client_arg, int service_id, int mode) {
    BindClient *client = client_arg;
    int sema_param[6];
    int sema_id;
    BindPacket *packet;

    client->unk10 = 0;
    client->server = 0;
    packet = (BindPacket *)sif_rpc_alloc_packet(sif_rpc_data);
    if (packet == 0) {
        return -1;
    }
    client->requestId = packet->requestId;
    client->packet = (int)packet;
    packet->service_id = service_id;
    packet->packetAddress = (int)packet;
    packet->client = (int)client;
    if (!(mode & 1)) {
        sema_param[1] = 1;
        sema_param[2] = 0;
        sema_id = CreateSema(sema_param);
        client->semaphoreId = sema_id;
        if (sema_id < 0) {
            sif_rpc_free_packet(packet);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, (int)packet, 0x40, 0, 0, 0) == 0) {
            sif_rpc_free_packet(packet);
            DeleteSema(client->semaphoreId);
            return -2;
        }
        WaitSema(client->semaphoreId);
        DeleteSema(client->semaphoreId);
        return 0;
    }
    client->semaphoreId = -1;
    if (sceSifSendCmd(0x80000009, (int)packet, 0x40, 0, 0, 0) != 0) {
        return 0;
    }
    sif_rpc_free_packet(packet);
    return -2;
}

/* rac1-decomp src/core/00119D88.c: func_0011B438 */
/* _request_call (libkernl.a:sifrpc.o): the sifcmd system handler for
   SIF_CMD_RPC_CALL (0x8000000a). Queues the request's server object
   (request->sd, word 13) onto its data queue's (sd->base, word 16)
   linked list of pending calls -- append to the current end if the
   queue is non-empty (base->start, word 3), else start a new list --
   then copies the request's fields into the server object (pkt_addr,
   client/cd, rpc_number, size/send_size, recvbuf, rsize/recv_size,
   rmode, rid/rec_id), and finally wakes the queue's worker thread
   (iWakeupThread, deci2_process_request) unless it is already running or has
   none. Matches ps2sdk's _request_call field-for-field sifrpc.c.

   Three shapes mattered: the empty-queue arm has to come first (retail
   tests and branches on it, not on the append case); and the first two
   copied fields (pkt_addr, client) need their own locals, both declared
   right there (not hoisted to the top, which pulls their loads into the
   queue-splice code) and both declared before either store -- the same
   allocator lever as sif_rpc_handle_read_data -- or the pair's load/store order
   swaps or its two registers trade places. */
/* Adds an incoming call request to its server queue and wakes the server thread. */
void sif_rpc_handle_call(void *request, void *data) {
    int *req = (int *)request;
    int *sd = (int *)req[13];
    int *base = (int *)sd[16];

    if (base[3] == 0) {
        base[3] = (int)sd;
    } else {
        int *end = (int *)base[4];
        end[15] = (int)sd;
    }
    base[4] = (int)sd;
    {
        int pkt_addr = req[5];
        int client = req[7];
        sd[8] = pkt_addr;
        sd[7] = client;
    }
    sd[9] = req[8];
    sd[3] = req[9];
    sd[10] = req[10];
    sd[11] = req[11];
    sd[12] = req[12];
    sd[13] = req[4];

    if (base[0] < 0 || base[1] != 0) return;
    deci2_process_request(base[0]);
}

extern char sif_rpc_data[];
typedef unsigned char u8_1B4C8;
struct SifRpcClient_1B4C8
{
  volatile s32_1B4C8 packet;
  volatile s32_1B4C8 request_id;
    s32_1B4C8 semaphore_id;
    u8_1B4C8 pad_C[0x8];
    s32_1B4C8 server_buffer;
    u8_1B4C8 pad_18[0x4];
    s32_1B4C8 end_callback;
  volatile s32_1B4C8 end_argument;
    s32_1B4C8 server;
};
struct SifRpcPacket_1B4C8 {
    u8_1B4C8 pad_0[0x14];
    s32_1B4C8 packet_address;
    s32_1B4C8 request_id;
    s32_1B4C8 client;
    s32_1B4C8 rpc_number;
    s32_1B4C8 send_size;
    s32_1B4C8 receive_address;
    s32_1B4C8 receive_size;
    s32_1B4C8 completion_mode;
    s32_1B4C8 server;
};
extern s32_1B4C8 sceSifSendCmd();

/* rac1-decomp src/core/00119D88.c: func_0011D620 */
/* Sends a call to a server on the IOP, and waits for the answer unless asked not to. */
s32_1B4C8 sceSifCallRpc(struct SifRpcClient_1B4C8 *client, s32_1B4C8 rpc_number, s32_1B4C8 mode, s32_1B4C8 send_buf, s32_1B4C8 send_size,
                          s32_1B4C8 recv_buf, s32_1B4C8 recv_size, s32_1B4C8 end_func, s32_1B4C8 end_data) {
    s32_1B4C8 semaphore_parameters[6];
    struct SifRpcPacket_1B4C8 *packet;
    s32_1B4C8 semaphore_id;
    s32_1B4C8 skip_cache_writeback;
    s32_1B4C8 request_id;
    s32_1B4C8 allocation_failure_result;
    packet = (struct SifRpcPacket_1B4C8 *)sif_rpc_alloc_packet(sif_rpc_data);
    allocation_failure_result = -1;
    if (packet == 0) {
        return allocation_failure_result;
    }
    request_id = packet->request_id;
    skip_cache_writeback = mode & 2;
    client->end_argument = end_data;
    client->packet = (s32_1B4C8)packet;
    client->request_id = request_id;
    client->end_callback = end_func;
    packet->rpc_number = rpc_number;
    packet->send_size = send_size;
    packet->receive_address = recv_buf;
    packet->receive_size = recv_size;
    packet->packet_address = (s32_1B4C8)packet;
    packet->server = client->server;
    packet->client = (s32_1B4C8)client;
    if (!skip_cache_writeback) {
        if (send_buf == recv_buf) {
            sif_process_cmd_queue_b(send_buf, (send_size >= recv_size) ? send_size : recv_size);
        } else {
            if (send_size > 0) {
                sif_process_cmd_queue_b(send_buf, send_size);
            }
            if (recv_size > 0) {
                sif_process_cmd_queue_b(recv_buf, recv_size);
            }
        }
    }
    if (mode & 1) {
        if (end_func == 0) {
            packet->completion_mode = 0;
        } else {
            packet->completion_mode = 1;
        }
        client->semaphore_id = -1;
        if (sceSifSendCmd(0x8000000A, packet, 0x40, send_buf, client->server_buffer, send_size) != 0) {
            return 0;
        } else {
            sif_rpc_free_packet(packet);
            return -2;
        }
    } else {
        semaphore_parameters[1] = 1;
        semaphore_parameters[2] = 0;
        semaphore_id = CreateSema(semaphore_parameters);
        client->semaphore_id = semaphore_id;
        if (semaphore_id < 0) {
            sif_rpc_free_packet(packet);
            return -3;
        }
        packet->completion_mode = 1;
        if (sceSifSendCmd(0x8000000A, packet, 0x40, send_buf, client->server_buffer, send_size) == 0) {
            DeleteSema(client->semaphore_id);
            sif_rpc_free_packet(packet);
            return -2;
        }
        WaitSema(client->semaphore_id);
        DeleteSema(client->semaphore_id);
        return 0;
    }
}

/*
 * REVERTED: size mismatch, 56 bytes against retail's 60. Semantics are
 * certain:
 *
 *   char *p = *(char **)arg0;
 *   if (p == 0) return 0;
 *   if (arg0[1] != p[6]) return 0;
 *   if (p[4] & 1) return 1;
 *   return 0;
 *
 * Retail keeps TWO exit blocks -- a shared `return 0` and a separate
 * `return 1`, each with its own `jr` -- which is 15 instructions. This
 * compiler merges them into a single exit and sets $v0 in the branch
 * delay slots, 14 instructions. Tried both the && chain and explicit
 * early returns; both merge. The exit structure is not expressible from
 * C here.
 */
/* Is the handle {slot, id} at arg0 still live: the slot is set, its id at
   +0x18 still matches the handle's, and its in-use bit (+0x10 bit 0) is
   set. Written as one inverted guard that returns 0, then `return 1`:
   that keeps retail's two exits (shared `return 0` block the tests fall
   into, a separate `return 1`), and gcc leaves all three branch slots to
   the assembler, which fills them with nops as retail has them. The &&
   form returning 1 merges the exits; early returns give bnel. */
/* One test for the three failure cases, then return 1. */
/* Checks that an RPC handle still points to a packet that is in use. */
/* rac1-decomp src/core/kernel/kprintf.c: sce_sif_check_stat_rpc() */
int sif_rpc_is_handle_valid(void *client) {
    struct SifRpcClient *p = client;
    struct SifRpcPacket *q = (struct SifRpcPacket *)p->packet;

    if (q == 0 || p->request_id != q->request_id || !(q->flags & 1)) {
        return 0;
    }
    return 1;
}
