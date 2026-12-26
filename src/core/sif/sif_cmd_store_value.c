#include "common.h"

/* Third lot: nine further bodies shared with RAC1 and measured identical in
   RAC2's boot. Each was located by exact byte search, compiled with the
   qualified RAC2 profile, and compared byte for byte before entering the
   catalogue. The bodies carry no data or call reference; all operands are
   parameters, so nothing needed re-anchoring. */

/* A SIF command: the header, then its data. */
typedef struct {
    char header[12];
    int opt; /* 0x0C */
    void *data; /* 0x10: first word */
    int data2; /* 0x14 */
} CmdPkt;
/* The state of the SIF command layer (sif_cmd_data). */
typedef struct {
    void *pktbuf; /* 0x00: the receive buffer */
    void *cmdbuf; /* 0x04: a second buffer; only stored */
    int iopbuf; /* 0x08: the IOP's receive buffer */
    void *sys_handlers; /* 0x0C */
    int nr_sys_handlers; /* 0x10 */
    int usr_handlers; /* 0x14 */
    int nr_usr_handlers; /* 0x18 */
    int *sregs; /* 0x1C */
} CmdData;

/* Stores a value from a received command into the client's result table. */
/* rac1-decomp src/core/kernel/kprintf.c: sif_cmd_set_sreg_handler() */
void sif_cmd_store_value(void *packet, void *cmd_data) {
    int idx = (int)((CmdPkt *)packet)->data;
    int val = ((CmdPkt *)packet)->data2;
    int *arr = ((CmdData *)cmd_data)->sregs;
    arr[idx] = val;
}

/* Copies a value from a received command into the client data and returns it. */
s32 sif_cmd_copy_value(s32 *command, s32 *client_data) {
    s32 value;

    value = *(s32 *)((u8 *)command + 0x10);
    *(s32 *)((u8 *)client_data + 0x8) = value;
    return value;
}
