#include "common.h"
#include "structs.h"
#include <stdarg.h>

extern int r1_D_00155080[];

extern void r1_func_001193F8(int);

extern void r1_func_00118AD0(int, int);

extern int r1_D_00154F54;

extern int r1_D_0012FD04;

extern int r1_func_001193F8_i(int) __asm__("r1_func_001193F8");

extern int r1_func_00118AD0_i(int, int) __asm__("r1_func_00118AD0");

extern void sceSifExitCmd(void);

extern int r1_D_00154F64 NOT_SDA;

extern int r1_D_00154F6C NOT_SDA;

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

extern u32 r1_D_00154F60[];

extern void r1_func_0011AD70(void *addr, s32 size);

extern s32 r1_func_00118E20();

extern s32 r1_func_00118E30();

extern void r1_func_0011AD70(void *, s32);

typedef signed int s32_1B4C8;

extern s32_1B4C8 sceSifSendCmd();

/* rac1-decomp src/core/00119D88.c: func_0011A758 */
/* Returns the value saved for one command slot. */
int sif_cmd_get_slot_value(int slot) {
    return r1_D_00155080[slot];
}

extern int r1_D_00155080[];
extern int r1_D_0012FD04;
extern int r1_D_00154F54;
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
extern int r1_func_0011D960(void);
extern void r1_func_0011D9A8(void);
extern void r1_func_00118D80(int);
extern void r1_func_00118E40(void);
extern int r1_func_00118AB0(int, void *, int);
extern void r1_func_00119460(int);
extern void r1_func_0011AC48(void);
extern unsigned char r1_D_00154E80[];
extern unsigned char r1_D_00154F00[];
extern CmdData r1_D_00154F58;
extern Hnd r1_D_00154F80[];
extern CmdPkt r1_D_00154F40;
extern int r1_func_00118E60(int, int);
extern int r1_func_00118E70(int);
extern void r1_func_0011A728(void *arg0, void *arg1);
extern int r1_func_0011A748(void *arg0, void *arg1);
extern s32_1B4C8 r1_func_0011ABC8();

/* rac1-decomp src/core/00119D88.c: func_0011C8D8 */
/* Sets up the command channel to the sound/IO processor once, and tells it we are ready. */
void sceSifInitCmd(void) {
    int i;
    unsigned recv_buffer, send_buffer;
    r1_func_0011D960();
    if (r1_D_0012FD04 != 0) {
        r1_func_0011D9A8();
        return;
    }
    r1_D_0012FD04 = 1;
    send_buffer = (unsigned)r1_D_00154E80 | 0x20000000;
    recv_buffer = (unsigned)r1_D_00154F00 | 0x20000000;
    r1_D_00154F58.a0 = (void *)send_buffer;
    r1_D_00154F58.a1 = (void *)recv_buffer;
    r1_D_00154F58.a2 = 0;
    r1_D_00154F58.a3 = r1_D_00154F80;
    r1_D_00154F58.a4 = 0x20;
    r1_D_00154F58.a5 = 0;
    r1_D_00154F58.a6 = 0;
    r1_D_00154F58.a7 = r1_D_00155080;
    for (i = 0; i < 32; i++) {
        r1_D_00154F80[i].f = 0;
        r1_D_00154F80[i].arg = 0;
    }
    for (i = 0; i < 32; i++) {
        r1_D_00155080[i] = 0;
    }
    r1_D_00154F80[0].f = (void (*)(void *, void *))r1_func_0011A748;
    r1_D_00154F80[1].f = (void (*)(void *, void *))r1_func_0011A728;
    r1_D_00154F80[0].arg = &r1_D_00154F58;
    r1_D_00154F80[1].arg = &r1_D_00154F58;
    r1_func_0011D9A8();
    r1_func_00118D80(0);
    if (D_STAT & 0x20) {
        D_STAT = 0x20;
    }
    if (!(D5_CHCR & 0x100)) {
        r1_func_00118E40();
    }
    r1_D_00154F54 = r1_func_00118AB0(5, r1_func_0011AC48, 0);
    r1_func_00119460(5);
    r1_D_00154F58.a2 = ((int (*)(unsigned))r1_func_00118E70)(0x80000000);
    if (r1_D_00154F58.a2 != 0) {
        r1_D_00154F40.u10 = r1_D_00154E80;
        r1_func_0011ABC8(0x80000000, (int)&r1_D_00154F40, 0x14, 0, 0, 0);
        return;
    }
    do {
    } while (!(r1_func_00118E70(4) & 0x20000));
    r1_D_00154F58.a2 = r1_func_00118E70(2);
    r1_func_00118E60(0x80000000, r1_D_00154F58.a2);
    r1_func_00118E60(0x80000001, (int)&r1_D_00154F58);
    r1_D_00154F40.u10 = r1_D_00154E80;
    r1_D_00154F40.pad2 = 0;
    r1_func_0011ABC8(0x80000002, (int)&r1_D_00154F40, 0x14, 0, 0, 0);
}

/* rac1-decomp src/core/00119D88.c: func_0011AA00 */
/* r1_func_001193F8 and r1_func_00118AD0 both return int; their results decide
   which registers the globals' addresses get. */
/* Shuts the command channel down. */
void sceSifExitCmd(void) {
    r1_func_001193F8_i(0x5);
    r1_func_00118AD0_i(0x5, r1_D_00154F54);
    r1_D_0012FD04 = 0;
}

/* rac1-decomp src/core/00119D88.c: func_0011AA38 */
/* Sets slot arg0's two words: r1_D_00154F6C's for arg0 >= 0, r1_D_00154F64's
   below. In func_0011CBC0's shape: reassigning arg0 to the table is what
   puts the base in $a0, as in retail. */
void sceSifAddCmdHandler(int cmd_id, int handler, int handler_data) {
    int offset = cmd_id << 3;
    if (cmd_id < 0) {
        cmd_id = r1_D_00154F64;
    } else {
        cmd_id = r1_D_00154F6C;
    }
    offset += cmd_id;
    *(int *)(offset + 0) = handler;
    *(int *)(offset + 4) = handler_data;
}

/* rac1-decomp src/core/00119D88.c: func_0011AA68 */
/* Removes the handler for one command id. */
void sif_cmd_remove_handler(int cmd_id) {
    int offset = cmd_id << 3;
    if (cmd_id < 0) {
        cmd_id = r1_D_00154F64;
    } else {
        cmd_id = r1_D_00154F6C;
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
            r1_func_0011AD70(src, dst_size);
        }
    } else {
        cmd->f4 = 0;
        cmd->f0_8 = 0;
    }
    addr0 = r1_D_00154F60[0];
    tags[num].f0 = (u32)cmd;
    tags[num].f4 = addr0;
    tags[num].f8 = size;
    cmd->f0 = size;
    cmd->f8 = packet;
    tags[num].fC = 0x44;
    r1_func_0011AD70(cmd, size);
    num++;
    if (mode & 1) {
        return r1_func_00118E30(tags, num);
    }
    return r1_func_00118E20(tags, num);
}

/* rac1-decomp src/core/00119D88.c: func_0011ABC8 */
/* sceSifSendCmd and isceSifSendCmd: forward to the common sender
   func_0011CBE8 with the mode (0, or 1 from interrupt context) injected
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

ASM_FUNC("asm/core", func_0011CDA0);

ASM_FUNC("asm/core", func_0011CEC8);

