#include "common.h"
#include "structs.h"
#include "game/gameplay.h"
#include <stdarg.h>

extern int sif_sregs[];

extern int sif_cmd_dmac_handler_id;

extern int sif_cmd_init_done;

extern int kernel_process_queue_entry_c_i(int) __asm__("func_0011B658");

extern int RemoveDmacHandler_i(int, int) __asm__("func_0011A950");

extern void sceSifExitCmd(void);

extern int sif_cmd_data_sys_handlers NOT_SDA;

extern int sif_cmd_data_usr_handlers NOT_SDA;

typedef struct {
    u32 f0 : 8;
    u32 f0_8 : 24;
    u32 f4;
    u32 f8;
} SifCmd;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
} SifDma;

extern u32 sif_command_dma_destination[];

extern s32 isceSifSetDma();

typedef signed int s32_1B4C8;

extern s32_1B4C8 sceSifSendCmd();

/* rac1-decomp src/core/00119D88.c: func_0011A758 */
/* Returns the value saved for one command slot. */
int sif_cmd_get_slot_value(int slot) {
    return sif_sregs[slot];
}

extern int sif_sregs[];
extern int sif_cmd_init_done;
extern int sif_cmd_dmac_handler_id;
typedef struct { void (*f)(void *, void *); void *arg; } Hnd;
typedef struct {
    void *a0;
    void *a1;
    int a2;
    void *a3;
    int a4;
    int a5;
    int a6;
    int *a7;
} CmdData;
typedef struct { char pad[0xC]; int pad2; void *u10; } CmdPkt;
extern void sceSifSetDChain(void);
extern int AddDmacHandler(int, void *, int);
extern void kernel_process_queue_entry_d(int);
extern void sif_process_cmd_queue(void);
extern unsigned char sif_cmd_receive_buffer[];
extern unsigned char sif_cmd_second_buffer[];
extern CmdData sif_cmd_data;
extern Hnd sif_system_handlers[];
extern CmdPkt sif_init_packet;
extern void sif_cmd_store_value(void *arg0, void *arg1);
extern int sif_cmd_copy_value(void *arg0, void *arg1);
extern s32_1B4C8 sceSifSendCmd();

/* rac1-decomp src/core/00119D88.c: func_0011C8D8 */
/* Sets up the command channel to the sound/IO processor once, and tells it we are ready. */
void sceSifInitCmd(void) {
    int i;
    unsigned recv_buffer, send_buffer;
    DIntr();
    if (sif_cmd_init_done != 0) {
        EIntr();
        return;
    }
    sif_cmd_init_done = 1;
    send_buffer = (unsigned)sif_cmd_receive_buffer | 0x20000000;
    recv_buffer = (unsigned)sif_cmd_second_buffer | 0x20000000;
    sif_cmd_data.a0 = (void *)send_buffer;
    sif_cmd_data.a1 = (void *)recv_buffer;
    sif_cmd_data.a2 = 0;
    sif_cmd_data.a3 = sif_system_handlers;
    sif_cmd_data.a4 = 0x20;
    sif_cmd_data.a5 = 0;
    sif_cmd_data.a6 = 0;
    sif_cmd_data.a7 = sif_sregs;
    for (i = 0; i < 32; i++) {
        sif_system_handlers[i].f = 0;
        sif_system_handlers[i].arg = 0;
    }
    for (i = 0; i < 32; i++) {
        sif_sregs[i] = 0;
    }
    sif_system_handlers[0].f = (void (*)(void *, void *))sif_cmd_copy_value;
    sif_system_handlers[1].f = (void (*)(void *, void *))sif_cmd_store_value;
    sif_system_handlers[0].arg = &sif_cmd_data;
    sif_system_handlers[1].arg = &sif_cmd_data;
    EIntr();
    FlushCache(0);
    if (D_STAT & 0x20) {
        D_STAT = 0x20;
    }
    if (!(D5_CHCR & 0x100)) {
        sceSifSetDChain();
    }
    sif_cmd_dmac_handler_id = AddDmacHandler(5, sif_process_cmd_queue, 0);
    kernel_process_queue_entry_d(5);
    sif_cmd_data.a2 = ((int (*)(unsigned))sceSifGetReg)(0x80000000);
    if (sif_cmd_data.a2 != 0) {
        sif_init_packet.u10 = sif_cmd_receive_buffer;
        sceSifSendCmd(0x80000000, (int)&sif_init_packet, 0x14, 0, 0, 0);
        return;
    }
    do {
    } while (!(sceSifGetReg(4) & 0x20000));
    sif_cmd_data.a2 = sceSifGetReg(2);
    sceSifSetReg(0x80000000, sif_cmd_data.a2);
    sceSifSetReg(0x80000001, (int)&sif_cmd_data);
    sif_init_packet.u10 = sif_cmd_receive_buffer;
    sif_init_packet.pad2 = 0;
    sceSifSendCmd(0x80000002, (int)&sif_init_packet, 0x14, 0, 0, 0);
}

/* rac1-decomp src/core/00119D88.c: func_0011AA00 */
/* kernel_process_queue_entry_c and RemoveDmacHandler both return int; their results decide
   which registers the globals' addresses get. */
/* Shuts the command channel down. */
void sceSifExitCmd(void) {
    kernel_process_queue_entry_c_i(0x5);
    RemoveDmacHandler_i(0x5, sif_cmd_dmac_handler_id);
    sif_cmd_init_done = 0;
}

typedef struct {
    /* 0x00 */ s32 handler;
    /* 0x04 */ s32 handler_data;
} SceSifAddCmdHandlerOffset;

/* rac1-decomp src/core/00119D88.c: func_0011AA38 */
/* Sets slot arg0's two words: sif_cmd_data_usr_handlers's for arg0 >= 0, sif_cmd_data_sys_handlers's
   below. In sif_cmd_remove_handler's shape: reassigning arg0 to the table is what
   puts the base in $a0, as in retail. */
void sceSifAddCmdHandler(int cmd_id, int handler, int handler_data) {
    int offset = cmd_id << 3;
    if (cmd_id < 0) {
        cmd_id = sif_cmd_data_sys_handlers;
    } else {
        cmd_id = sif_cmd_data_usr_handlers;
    }
    offset += cmd_id;
    ((SceSifAddCmdHandlerOffset *)offset)->handler = handler;
    ((SceSifAddCmdHandlerOffset *)offset)->handler_data = handler_data;
}

/* rac1-decomp src/core/00119D88.c: func_0011AA68 */
/* Removes the handler for one command id. */
void sif_cmd_remove_handler(int cmd_id) {
    int offset = cmd_id << 3;
    if (cmd_id < 0) {
        cmd_id = sif_cmd_data_sys_handlers;
    } else {
        cmd_id = sif_cmd_data_usr_handlers;
    }
    offset += cmd_id;
    *(int *)offset = 0;
}

/* rac1-decomp src/core/00119D88.c: func_0011AA90 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/sdk/rpc/sce_sif_send_cmd.c, _sceSifSendCmd. */
/* Builds and starts the transfer that sends one command packet (and optional data) to the other processor. */
s32 _sceSifSendCmd(u32 packet, s32 mode, SifCmd *cmd, s32 size, u32 src, u32 dst, s32 dst_size) {
    SifDma tags[2];
    s32 num;
    register u32 mode44;
    register u32 addr0;

    if ((u32)(size - 0x10) >= 0x61) {
        return 0;
    }
    num = 0;
    if (dst_size > 0) {
        cmd->f0_8 = dst_size;
        tags[0].f0 = src;
        tags[0].f4 = dst;
        cmd->f4 = dst;
        tags[0].f8 = dst_size;
        tags[0].fC = 0;
        num = 1;
        if (mode & 4) {
            sif_process_cmd_queue_b(src, dst_size);
        }
    } else {
        cmd->f4 = 0;
        cmd->f0_8 = 0;
    }
    addr0 = sif_command_dma_destination[0];
    tags[num].f0 = (u32)cmd;
    tags[num].f4 = addr0;
    tags[num].f8 = size;
    cmd->f0 = size;
    cmd->f8 = packet;
    tags[num].fC = 0x44;
    sif_process_cmd_queue_b(cmd, size);
    num++;
    if (mode & 1) {
        return isceSifSetDma(tags, num);
    }
    return sceSifSetDma(tags, num);
}

/* rac1-decomp src/core/00119D88.c: func_0011ABC8 */
/* sceSifSendCmd and isceSifSendCmd: forward to the common sender
   _sceSifSendCmd with the mode (0, or 1 from interrupt context) injected
   as its second argument. EABI passes the first eight integer args in
   $4-$11, so this forwards seven of them.

   Both return the sender's result (it sets $v0 on every path; the packet
   id). That is what keeps 2.9-ee from turning the call into a bare tail
   jump (SIZE 40/60 when void), and its schedule is then retail's: the
   `addiu $sp,$sp,-0x10` fourth, after three argument moves, which
   2.95.3 could not produce (11/60). */

/* Sends a command packet, with optional data, to the other processor from normal (non-interrupt)
   code and returns the transfer id. */
int sceSifSendCmd(int cmd_id, int cmd, int size, int src, int dst, int dstSize) {
    return _sceSifSendCmd(cmd_id, 0, cmd, size, src, dst, dstSize);
}

/* rac1-decomp src/core/00119D88.c: func_0011AC08 */
/* Same as the normal send, but safe to call from an interrupt. */
int isceSifSendCmd(int cmd_id, int cmd, int size, int src, int dst, int dstSize) {
    return _sceSifSendCmd(cmd_id, 0x1, cmd, size, src, dst, dstSize);
}

ASM_FUNC("asm/core", sif_process_cmd_queue);

ASM_FUNC("asm/core", sif_process_cmd_queue_b);
