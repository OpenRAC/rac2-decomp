#include "ps2_hw.h"
#include "names.h"
#include "include_asm.h"

extern int WaitSema(int value);

extern void func_00350808_1(int value);

extern void mpeg_start_dma3(int value);

extern void SignalSema(int value);

/* snapshots five hardware registers into a structure, spins while one register's nibble stays set, snapshots five more and returns 1 */
/* Saves the video decoder and DMA channel registers into the buffer, waiting for the decoder to finish first. */
int mpeg_save_ipu_dma_state(int *vibuf)
{
    WaitSema(vibuf[16]);
    vibuf[17] = 0;
    func_00350808_1(5);
    vibuf[7] = ((int)D4_MADR);
    vibuf[8] = ((int)D4_TADR);
    vibuf[9] = ((int)D4_QWC);
    vibuf[10] = ((int)D4_CHCR);
    if (((int)IPU_CTRL) & 0xF0)
        while (((int)IPU_CTRL) & 0xF0)
            ;
    mpeg_start_dma3(0);
    vibuf[11] = ((int)D3_MADR);
    vibuf[12] = ((int)D3_QWC);
    vibuf[13] = ((int)D3_CHCR);
    vibuf[14] = ((int)IPU_BP);
    vibuf[15] = ((int)IPU_CTRL);
    SignalSema(vibuf[16]);
    return 1;
}

extern int mpeg_vibuf_addr_to_slot(void *, int);

struct ipu_fifo {
    unsigned base;
    unsigned link;
    int units;
    int head;
    int count;
    int pad14;
    int pad18;
    unsigned madr;
    unsigned tadr;
    unsigned qwc;
    unsigned chcr;
    unsigned d3_madr;
    unsigned d3_qwc;
    unsigned d3_chcr;
    unsigned ipu_bp;
    unsigned ipu_ctrl;
    int intr;
    int saved;
};

/* restores the saved IPU and DMA channel 3/4 registers (the inverse of func_00350DC8) after rewinding
   the channel 4 address past the bytes the IPU still holds, wrapping inside the ring buffer; each of the
   two ring-index tests is written with its % twice because retail keeps one divide but a zero check
   per use */
/* Puts back the saved video decoder and DMA state after a pause. */
int mpeg_restore_ipu_dma_state(struct ipu_fifo *vibuf)
{
    unsigned ipu_bp = vibuf->ipu_bp;
    unsigned ifc = (ipu_bp >> 8) & 0xF;
    unsigned fp = (ipu_bp >> 16) & 3;
    unsigned held_quadwords = fp + ifc;
    unsigned bit_position = ipu_bp & 0x7F;
    unsigned madr = vibuf->madr - held_quadwords * 16;
    unsigned qwc = vibuf->qwc + held_quadwords;
    unsigned chcr = vibuf->chcr | 0x100;
    unsigned tadr;

    tadr = vibuf->tadr;
    WaitSema(vibuf->intr);
    if (madr < vibuf->base) {
        int units = vibuf->units;
        int size = units << 11;
        int tag;

        qwc = (vibuf->base - madr) >> 4;
        tadr = vibuf->link & 0x0FFFFFFF;
        madr += size;
        tag = (vibuf->madr != vibuf->base && vibuf->madr != vibuf->base + size) ? 3 : 0;
        chcr = ((vibuf->chcr & 0x0FFFFFFF) | (tag << 28)) | 0x100;
        if ((units - vibuf->head) % units < 0 || (units - vibuf->head) % units >= vibuf->count) {
            vibuf->head = units - 1;
            vibuf->count++;
        }
    } else {
        int dma_slot = mpeg_vibuf_addr_to_slot(vibuf, vibuf->madr);
        int resume_slot = mpeg_vibuf_addr_to_slot(vibuf, madr);

        if (dma_slot != resume_slot) {
            int units = vibuf->units;
            unsigned base = vibuf->base;
            unsigned a;
            unsigned b;
            int tag;

            qwc = (base + (dma_slot << 11) - madr) >> 4;
            a = base + (vibuf->madr - base) % (units << 11);
            b = base + (((vibuf->head + vibuf->count) % units) << 11);
            tadr = ((dma_slot << 4) + vibuf->link) & 0x0FFFFFFF;
            tag = (a != b) ? 3 : 0;
            chcr = ((vibuf->chcr & 0x0FFFFFFF) | (tag << 28)) | 0x100;
            if ((resume_slot + units - vibuf->head) % units < 0 || (resume_slot + units - vibuf->head) % units >= vibuf->count) {
                vibuf->head = resume_slot;
                vibuf->count++;
            }
        }
    }
    if (vibuf->d3_madr != 0) {
        if (vibuf->d3_qwc != 0) {
            D3_MADR = vibuf->d3_madr;
            D3_QWC = vibuf->d3_qwc;
            mpeg_start_dma3(vibuf->d3_chcr | 0x100);
        }
    }
    if (vibuf->count != 0) {
        if (((int)IPU_CTRL) < 0)
            while (((int)IPU_CTRL) < 0)
                ;
        IPU_CMD = bit_position;
        if (((int)IPU_CTRL) < 0)
            while (((int)IPU_CTRL) < 0)
                ;
    }
    D4_MADR = madr;
    D4_TADR = tadr;
    D4_QWC = qwc;
    if (vibuf->count != 0)
        func_00350808_1(chcr);
    IPU_CTRL = vibuf->ipu_ctrl;
    vibuf->saved = 1;
    SignalSema(vibuf->intr);
    return 1;
}

extern void DeleteSema(int value);
/* Stops DMA channel 4, clears its addresses and releases the buffer's semaphore. */
int mpeg_vibuf_stop_dma(int *vibuf)
{
    func_00350808_1(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(vibuf[16]);
    return 1;
}
