#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>

typedef struct {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unk0C;
    int unk10;
    void *rdata_table;
    int rdata_table_len;
    void *client_table;
    int client_table_len;
    int rdata_table_idx;
} SifRpcData;

extern int g_sif_cmd_state NOT_SDA;

extern char sif_rpc_request_packets[];

extern char sif_rpc_reply_packets[];

extern char sif_rpc_client_table[];

extern SifRpcData sif_rpc_data;

           /* DI */

          /* EI */
extern void sceSifInitCmd(void);

          /* sceSifInitCmd */

            /* sceSifGetReg */

       /* sceSifSetReg */
extern void sif_rpc_finish_request(char *);

extern void sif_rpc_handle_bind(void *, void *);

extern void sif_rpc_handle_call(void *, void *);

extern void sif_rpc_handle_read_data(void *, void *);

typedef signed int s32_1B4C8;

extern s32_1B4C8 sceSifSendCmd();

/* rac1-decomp src/core/00119D88.c: func_0011AE20 */
/* sceSifInitRpc: once, set up the RPC tables and command handlers, then
   tell the IOP (SIF register 0x80000002) and wait for it. Adapted from
   Lombyte (GPL-3.0) for PAL. */
void sceSifInitRpc(int mode) {
    int *packet;

    DIntr();
    if (g_sif_cmd_state) {
        EIntr();
        return;
    }
    g_sif_cmd_state = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    sif_rpc_data.pkt_table = (void *)((unsigned int)sif_rpc_request_packets | 0x20000000);
    sif_rpc_data.pkt_table_len = 32;
    sif_rpc_data.unk0C = 0;
    sif_rpc_data.unk10 = 0;
    sif_rpc_data.rdata_table = (void *)((unsigned int)sif_rpc_reply_packets | 0x20000000);
    sif_rpc_data.rdata_table_len = 32;
    sif_rpc_data.client_table = (void *)((unsigned int)sif_rpc_client_table | 0x20000000);
    sif_rpc_data.client_table_len = 32;
    sif_rpc_data.rdata_table_idx = 0;
    sif_rpc_data.pid = 1;
    sceSifAddCmdHandler(0x80000008, (int)sif_rpc_finish_request, (int)&sif_rpc_data);
    sceSifAddCmdHandler(0x80000009, (int)sif_rpc_handle_bind, (int)&sif_rpc_data);
    sceSifAddCmdHandler(0x8000000A, (int)sif_rpc_handle_call, (int)&sif_rpc_data);
    sceSifAddCmdHandler(0x8000000C, (int)sif_rpc_handle_read_data, (int)&sif_rpc_data);
    EIntr();
    if (sceSifGetReg(0x80000002)) {
        return;
    }
    packet = (int *)(sif_rpc_request_packets + 64);
    packet[3] = 1;
    sceSifSendCmd(0x80000002, (int)packet, 16, 0, 0, 0);
    while (sif_cmd_get_slot_value(0) == 0) {
    }
    sceSifSetReg(0x80000002, 1);
}
