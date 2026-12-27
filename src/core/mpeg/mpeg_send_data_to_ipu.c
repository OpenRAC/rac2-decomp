#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"


/* rac1-decomp src/core/0012A2F0.c: func_0012A2F0 */
/* _doCSC (libmpeg). Stack-size probe #2: a 32-byte local (two 16-byte
   compiler stack slots) instead of one, since a single int/4-int array
   both land in one slot here (frame still 0x10 short of retail's 0x70,
   see c1-c4). */
/* Sends data to the video chip with DMA for color conversion, then waits until it is done. */
void mpeg_send_data_to_ipu(void *decoder, unsigned int address, int block_count) {
    MpegDecoder *dec = decoder;
    int intr_state;
    int event[8];

    while (((int)IPU_CTRL) < 0) {
    }
    intr_state = DIntr();
    D3_MADR = address & 0x0FFFFFFF;
    D3_QWC = (unsigned int)block_count << 6;
    D3_CHCR = 0x100;
    if (intr_state != 0) {
        EIntr();
    }
    mpeg_send_ipu_command(decoder, block_count | 0x70000000);
    event[0] = 4;
    mpeg_dispatch_callback(dec->mpeg, event);
    while (((D3_CHCR >> 8) & 1) != 0) {
    }
    while (((int)IPU_CTRL) < 0) {
    }
}

ASM_FUNC("asm/core", mpeg_send_chunk_to_ipu);

extern void mpeg_send_chunk_to_ipu(void);
extern char csc_handler_error_msg[];
typedef struct {
    volatile int done; /* 0x00: chunks finished (callback counts) */
    int err;           /* 0x04 */
    int size;          /* 0x08 */
    int next;          /* 0x0C */
    int total;         /* 0x10 */
} CscRec;

/* rac1-decomp src/core/0012A2F0.c: func_0012E378 */
/* libmpeg chunked DMA copy: arm the channel-3 callback with a progress record, start the transfer, wait for all chunks. */
/* Sends a large block to the video chip in chunks using DMA and waits for every chunk to finish. */
void mpeg_send_data_to_ipu_chunked(void *decoder, unsigned int address, int byte_count) {
    MpegDecoder *dec = decoder;
    int event[8];
    CscRec progress;
    CscRec *progress_ptr;
    int handler_id;
    int intr_state;

    progress.total = byte_count / 0x3FF + 1;
    progress.size = byte_count;
    progress.next = (address + 0xFFC00) & 0x0FFFFFFF;
    progress.err = 0;
    progress.done = 0;
    progress_ptr = &progress;
    while (((int)IPU_CTRL) < 0) {
    }
    handler_id = AddDmacHandler2(3, mpeg_send_chunk_to_ipu, 0, progress_ptr);
    D_STAT = 8;
    kernel_process_queue_entry_d(3);
    intr_state = DIntr();
    {
        volatile unsigned int *madr = &D3_MADR;
        volatile unsigned int *qwc = &D3_QWC;
        volatile unsigned int *chcr = &D3_CHCR;
        *madr = address & 0x0FFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (intr_state != 0) {
        EIntr();
    }
    IPU_CMD = 0x700003FF;
    event[0] = 4;
    mpeg_dispatch_callback(dec->mpeg, event);
    while (progress.done < progress.total) {
    }
    if (progress.err != 0) {
        mpeg_report_error(dec, csc_handler_error_msg);
    }
    while (((int)IPU_CTRL) < 0) {
    }
    kernel_process_queue_entry_c(3);
    RemoveDmacHandler(3, handler_id);
}

ASM_FUNC("asm/core", mpeg_wait_dma_chunks);


typedef struct {
    /* 0x00 */ s64 unk_00;
    /* 0x08 */ s32 start_addr;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s64 unk_18;
    /* 0x20 */ s32 buffer_start;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 buffer_size;
} MpegInitBitStreamBs;

/* rac1-decomp src/core/0012A2F0.c: func_0012AA70 */
/* _sysbitInit: points the bit stream at arg0 at the arg3-byte ring buffer
   at arg2, reading from arg1, and resets it. The store order is
   load-bearing (LEVERS.md lever 3): arg1's +0x8 store has to come before
   its +0xC store, after the other fields in retail's order. */
/* Sets up a bit stream reader on a ring buffer and resets it. */
void mpeg_init_bit_stream(void *stream, int start_addr, int buffer_start, int buffer_size) {
    MpegInitBitStreamBs *bs = (char *)stream;
    bs->buffer_size = buffer_size;
    bs->start_addr = start_addr;
    *(long *)(&bs->unk_00) = 0;
    bs->unk_10 = 0;
    *(long *)(&bs->unk_18) = 0;
    bs->buffer_start = buffer_start;
    bs->unk_24 = buffer_start + buffer_size;
    bs->unk_0C = start_addr;
    sysbit_flush(stream, 0);
}

extern void *mpeg_dispatch_callback_result(void *, int *) __asm__("func_0012FA98");
extern void *AddDmacHandler2(int, void *, int, void *);
extern void kernel_process_queue_entry_d(int);
extern void mpeg_send_data_to_ipu_chunked(void *, unsigned int, int);
extern void mpeg_wait_dma_chunks();

/* rac1-decomp src/core/0012A2F0.c: func_0012E608 */
/* Copies a decoded picture to the video chip with DMA, then converts its colors. */
void mpeg_store_reference_image(void *decoder, int *picture) {
    MpegDecoder *dec = decoder;
    int event[8];
    int transfer[4];
    int block_count, is_small, intr_state, pic_addr;
    unsigned int mask;
    void *handler_id;

    event[0] = 2;
    block_count = picture[3] * picture[4];
    mpeg_dispatch_callback_result(dec->mpeg, event);
    if ((IPU_CTRL & 0x4000) != 0) {
        IPU_CTRL = 0x40000000;
    }
    is_small = block_count < 0x400;
    while (((int)IPU_CTRL) < 0) {
    }
    mpeg_send_ipu_command(decoder, 0);
    pic_addr = picture[0];
    while (((int)IPU_CTRL) < 0) {
    }
    mask = 0x0FFFFFFF;
    transfer[1] = pic_addr & mask;
    transfer[0] = block_count * 0x18;
    if ((unsigned int)transfer[0] > 0xFFFF) {
        handler_id = AddDmacHandler2(4, mpeg_wait_dma_chunks, 0, transfer);
        D_STAT = 0x10;
        kernel_process_queue_entry_d(4);
        intr_state = DIntr();
        D4_MADR = transfer[1];
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        if (intr_state != 0) {
            EIntr();
        }
        transfer[1] = (transfer[1] + 0xFFFF0) & mask;
        transfer[0] = transfer[0] - 0xFFFF;
        if (is_small) {
            mpeg_send_data_to_ipu(decoder, dec->out_addr, block_count);
        } else {
            mpeg_send_data_to_ipu_chunked(decoder, dec->out_addr, block_count);
        }
        kernel_process_queue_entry_c(4);
        RemoveDmacHandler(4, (int)handler_id);
    } else {
        intr_state = DIntr();
        D4_MADR = picture[0] & mask;
        D4_QWC = transfer[0];
        D4_CHCR = 0x101;
        if (intr_state != 0) {
            EIntr();
        }
        transfer[0] = 0;
        if (is_small) {
            mpeg_send_data_to_ipu(decoder, dec->out_addr, block_count);
        } else {
            mpeg_send_data_to_ipu_chunked(decoder, dec->out_addr, block_count);
        }
    }
    event[0] = 3;
    mpeg_dispatch_callback_result(dec->mpeg, event);
}
