#include "common.h"
#include "structs.h"
#include <stdarg.h>

     /* DeleteSema */
extern int r1_func_00118CB0(int);

typedef signed int s32_1B4C8;

extern s32_1B4C8 r1_func_00118CB0();

extern int r1_D_0012FDA0;

extern char r1_D_00157E80[];

extern s32 r1_func_00118C90(s32);

extern s32 r1_func_00118CB0(s32);

extern int r1_func_00118C70(void *);

extern s32_1B4C8 r1_func_00118C70();

extern int r1_D_0012FD9C;

extern void iop_file_init_lock_sema(void);

extern int r1_D_0012FD9C NOT_SDA;

/* rac1-decomp src/core/00119D88.c: func_0011B7F8 */
/* The out-of-range guard comes first and returns 0: 2.9-ee then branches
   to the in-range block on the true side of the sltiu, as retail does
   (bnez). The in-range-first if/else that matched under 2.95.3 is laid
   out the other way round by 2.9-ee. */
/* Returns the file table entry for a file number, or 0 if the number is out of range. */
void *iop_file_get_slot(unsigned int index) {
    void *slot;
    iop_file_init_semaphores();
    r1_func_00118CB0(r1_D_0012FDA0);
    if (index >= 0x20) {
        r1_func_00118C90(r1_D_0012FDA0);
        return 0;
    }
    slot = &r1_D_00157E80[index * 0x10];
    r1_func_00118C90(r1_D_0012FDA0);
    return slot;
}

extern int r1_func_00118CA0(int);
typedef struct {
    s32 v;
} __attribute__((packed)) Word;
typedef struct {
    Word ret;
    Word func;
    Word dest;
    Word size;
} FsRcvHead;
typedef struct {
    void *dest;
} __attribute__((packed)) FsRcvPtr;
typedef struct {
    Word dest;
    Word size;
} FsRcvBuf;
typedef struct {
    s32 first_count;
    s32 second_count;
    u8 *first_dest;
    u8 *second_dest;
    u8 first_bytes[0x40];
    u8 second_bytes[0x40];
} FsRcvRead;
typedef struct {
    u8 b[0x144];
} __attribute__((packed)) FsDirent;
typedef struct {
    u8 b[0x40];
} __attribute__((packed)) FsStat;
extern volatile s32 r1_D_0012FD10[];
extern u32 r1_D_0012FD90[];
extern s32 r1_D_0012FD98[];
extern u8 r1_D_00157600[];
extern void *r1_func_00115248(void *, const void *, u32);


/* rac1-decomp src/core/00119D88.c: func_0011D9C0 */
/* Handles the reply to a file request from the IOP: copies the returned data to its destination and wakes the waiting thread. */
void iop_file_handle_reply(s32 *message) {
    FsRcvHead header;
    FsRcvHead *header_src;
    FsRcvBuf *chunk_src;
    union {
        FsRcvPtr p;
        FsRcvBuf b;
    } target;
    FsRcvRead *read_reply;
    u8 *packet;
    u8 *reply_buffers;
    u8 *copy_dest;
    u32 *bank = r1_D_0012FD90;
    s32 bank_index;
    s32 i;
    s64 ret;
    u32 byte_count;
    u32 packet_addr;

    bank_index = r1_D_0012FD98[0] != 0 ? message[3] : 0;
    *bank = bank_index;
    reply_buffers = r1_D_00157600;
    packet_addr = (u32)reply_buffers;
    packet_addr += (u32)bank_index * 0x440;
    packet = (u8 *)(packet_addr | 0x20000000);
    header_src = (FsRcvHead *)packet;
    header.ret = header_src->ret;
    header.func = header_src->func;
    header.dest = header_src->dest;
    header.size = header_src->size;
    if (header.ret.v >= 0) {
        r1_func_00115248((void *)header.dest.v, packet + 0x10, header.size.v);
    }
    switch (header.func.v) {
    /* A read reply also carries two short runs of bytes to copy by hand, probably the unaligned
       start and end of the destination. */
    case 2:
        read_reply = (FsRcvRead *)(packet + 0x14);
        if (read_reply->first_count > 0) {
            copy_dest = read_reply->first_dest;
            for (i = 0; i < read_reply->first_count; i++) {
                copy_dest[i] = read_reply->first_bytes[i];
            }
        }
        if (read_reply->second_count > 0) {
            copy_dest = read_reply->second_dest;
            for (i = 0; i < read_reply->second_count; i++) {
                copy_dest[i] = read_reply->second_bytes[i];
            }
        }
        break;
    case 11:
        target.p = *(FsRcvPtr *)(packet + 0x14);
        *(FsDirent *)target.p.dest = *(FsDirent *)(packet + 0x18);
        break;
    case 12:
        target.p = *(FsRcvPtr *)(packet + 0x14);
        *(FsStat *)target.p.dest = *(FsStat *)(packet + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        chunk_src = (FsRcvBuf *)(packet + 0x14);
        target.b.dest = chunk_src->dest;
        target.b.size = chunk_src->size;
        byte_count = target.b.size.v;
        if (byte_count > 0x400) {
            target.b.size.v = 0x400;
            byte_count = 0x400;
        }
        r1_func_00115248((void *)target.b.dest.v, packet + 0x1C, byte_count);
        break;
    }
    /* A negative value is a negated semaphore id: its slot in the table is freed and nothing is
       signalled. */
    if (header.ret.v < 0) {
        u32 semaphore = 0u - (u32)header.ret.v;
        ret = (s32)semaphore;
        header.ret.v = (s32)semaphore;
        for (i = 0; i < 32; i++) {
            if (((s32 *)r1_D_0012FD10)[i] == ret) {
                r1_D_0012FD10[i] = -1;
                break;
            }
        }
        return;
    }
    r1_func_00118CA0(header.ret.v);
}

/* rac1-decomp src/core/00119D88.c: func_0011BBF0 */
/* Creates the file system lock the first time it is called. */
void iop_file_init_lock_sema(void) {
    int buf[8];
    if (r1_D_0012FD9C == -1) {
        buf[5] = 0;
        buf[2] = 1;
        buf[1] = 1;
        r1_D_0012FD9C = r1_func_00118C70(buf);
    }
}
