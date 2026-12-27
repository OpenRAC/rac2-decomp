#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

/* mpeg_read_ipu_vlc_code returns a short: its epilogue sign-extends $v0. */
extern short mpeg_read_ipu_vlc_code(int, int);

extern int IpuCommandTable[];


extern int mpeg_peek_bits(void *, int);

extern void mpeg_skip_bits(MpegDecoder *, int);

extern int mpeg_read_bits(void *, int);

/* rac1-decomp src/core/00125630.c: func_001286E8 */
/* _ipuVdec (libmpeg). Adapted from Lombyte (GPL-3.0) for PAL. */
/* Reads one code from the video stream using one of the chip lookup tables, and sets the error flag if nothing matched. */
short mpeg_read_ipu_vlc_code(int decoder_addr, int tbl) {
    MpegDecoder *d = (MpegDecoder *)decoder_addr;
    int i;
    int j;
    unsigned int cmd;
    long r;
    long top;
    unsigned int bp;

    i = 0;
    j = 0;
    while ((IPU_CTRL & 0x80004000) == 0x80000000) {
        if (j++ > 5000) {
            mpeg_send_event_one((int)d->mpeg);
            j = 0;
        }
    }
    cmd = (tbl << 26) | 0x30000000;
    IPU_CMD = cmd;
    d->ipu_cmd_status = IpuCommandTable[(int)cmd >> 28];
    r = IPU_CMD64;
    while (r < 0) {
        if (i++ > 5000) {
            mpeg_send_event_one((int)d->mpeg);
            i = 0;
        }
        r = IPU_CMD64;
    }
    bp = IPU_BP;
    top = IPU_TOP;
    d->bit_buffer = top;
    if (top < 0) {
        d->bit_count = -(bp & 0x1F) & 0x1F;
    } else {
        d->bit_count = 32;
    }
    d->slice_error = (int)r == 0;
    return (short)r;
}
extern int mpeg_peek_bits(void *arg, int count);
extern int mpeg_peek_bits(void *, int);
extern int IpuCommandTable[];
extern long mpeg_wait_ipu_command_done(void *arg0);

/* rac1-decomp src/core/00125630.c: func_0012C680 */
/* _peepBit: return the next count bits of the IPU bit stream without
   consuming them, refilling the 32-bit window from the IPU (FDEC) when
   it runs short and nudging the callback while the IPU stays busy.
   Adapted from Lombyte's project (GPL-3.0) for PAL. */
int mpeg_peek_bits(void *decoder_ptr, int count) {
    MpegDecoder *ctx = decoder_ptr;
    int counter;

    if (ctx->ipu_cmd_status != 0 || ctx->bit_count < count) {
        counter = 0;
        if ((IPU_CTRL & 0x80004000) == 0x80000000) {
            do {
                if (counter++ >= 0x1389) {
                    mpeg_send_event_one(ctx->mpeg);
                    counter = 0;
                }
            } while ((IPU_CTRL & 0x80004000) == 0x80000000);
        }
        IPU_CMD = 0x40000000;
        ctx->ipu_cmd_status = IpuCommandTable[4];
        ctx->bit_buffer = mpeg_wait_ipu_command_done(ctx);
        ctx->bit_count = 0x20;
    }
    return (unsigned int)ctx->bit_buffer >> (0x20 - count);
}

extern void mpeg_skip_bits(MpegDecoder *arg0, int arg1);
extern long mpeg_wait_ipu_command_done();


/* rac1-decomp src/core/00125630.c: func_00128968 */
/*
 * IPU command send: mpeg_wait_ipu_idle's wait (IPU_CTRL & 0x80004000 ==
 * 0x80000000, a mpeg_send_event_one kick every 5001 spins) inlined, then
 * cmd = arg1 | 0x40000000 to IPU_CMD, s+0x818 = IpuCommandTable[cmd >> 28]
 * (mpeg_send_ipu_command inlined), s+0x838 = the narrowed mpeg_wait_ipu_command_done result,
 * s+0x83C = 0x20.
 *
 * Written plainly it is exact under 2.9-ee, which rematerialises the
 * MMIO constants inside the loop and keeps only %hi(IpuCommandTable) in $18,
 * like retail; 2.95.3 hoists them into saved registers (SIZE 252/240).
 * The stores go in source order 0x838 then 0x83C.
 */
/* Skips a given number of bits in the video stream. */
void mpeg_skip_bits(MpegDecoder *decoder_ptr, int bit_count) {
    int counter = 0;
    unsigned int cmd;

    while ((((int)IPU_CTRL) & 0x80004000) == 0x80000000) {
        if (counter++ >= 0x1389) {
            mpeg_send_event_one((int)decoder_ptr->mpeg);
            counter = 0;
        }
    }
    cmd = bit_count | 0x40000000;
    IPU_CMD = cmd;
    decoder_ptr->ipu_cmd_status = IpuCommandTable[cmd >> 28];
    decoder_ptr->bit_buffer = mpeg_wait_ipu_command_done(decoder_ptr);
    decoder_ptr->bit_count = 0x20;
}

extern int mpeg_read_bits(void *arg0, int n);


/* rac1-decomp src/core/00125630.c: func_00128A58 */
/* _nextBit (libmpeg.a:mpc.o), Get_Bits: waits for the IPU, refills the
 * bit cache when it is empty or short, returns the top n bits and tells
 * the IPU to consume them. The IpuCommandTable index needs its own local,
 * computed before the command store, or the allocator swaps $v1 and $a0.
 */
/* Reads the given number of bits from the video stream and moves past them. */
int mpeg_read_bits(void *decoder_ptr, int n) {
    MpegDecoder *s = decoder_ptr;
    int counter = 0;
    unsigned int cmd;
    unsigned int idx;
    unsigned int oldBits;
    unsigned int result;

    while ((((int)IPU_CTRL) & 0x80004000) == 0x80000000) {
        if (counter++ >= 0x1389) {
            mpeg_send_event_one((int)s->mpeg);
            counter = 0;
        }
    }

    if (s->ipu_cmd_status != 0 || s->bit_count < n) {
        IPU_CMD = 0x40000000;
        s->ipu_cmd_status = IpuCommandTable[4];
        s->bit_buffer = mpeg_wait_ipu_command_done(s);
    }

    s->bit_count = 0x20;
    oldBits = s->bit_buffer;
    cmd = n | 0x40000000;
    idx = cmd >> 28;
    IPU_CMD = cmd;
    result = oldBits >> (0x20 - n);
    s->ipu_cmd_status = IpuCommandTable[idx];
    s->bit_buffer = mpeg_wait_ipu_command_done(s);
    return result;
}
