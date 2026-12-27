#include "common.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "structs.h"
#include "game/gameplay.h"


extern void ipu_start_dma_channel4_transfer();


extern void ipu_start_dma_channel4_transfer(unsigned int chcr);

extern volatile VecQuad ipu_default_quantization_matrices[];

extern VecQuad ipu_default_vq_table[];

/* rac1-decomp src/core/0012CC90.c: func_0012CCF8 */
/* Starts a DMA transfer on channel 4 and waits for the hardware pause bit to be set and cleared. */
void ipu_start_dma_channel4_transfer(unsigned int chcr) {
    DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    EIntr();
}

/* rac1-decomp src/core/0012CC90.c: func_0012D068 */
/* sceIpuInit: reset the IPU, load its two fixed FIFO command tables, reset again. Adapted from Lombyte (GPL-3.0) for PAL: src/sdk/dma/sce_ipu_init.c, sceIpuInit. */
/* Resets the image decoder chip (IPU) and loads its start-up tables. */
void sceIpuInit(void) {
    ipu_start_dma_channel4_transfer(1);
    IPU_CTRL = 0x40000000;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = ipu_default_quantization_matrices[0];
    IPU_IN_FIFO = ipu_default_quantization_matrices[1];
    IPU_IN_FIFO = ipu_default_quantization_matrices[2];
    IPU_IN_FIFO = ipu_default_quantization_matrices[3];
    IPU_IN_FIFO = ipu_default_quantization_matrices[4];
    IPU_IN_FIFO = ipu_default_quantization_matrices[4];
    IPU_IN_FIFO = ipu_default_quantization_matrices[4];
    IPU_IN_FIFO = ipu_default_quantization_matrices[4];
    IPU_CMD = VIF_DIRECT(0);
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CMD = 0x58000000;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = ipu_default_vq_table[0];
    IPU_IN_FIFO = ipu_default_vq_table[1];
    IPU_CMD = 0x60000000;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CMD = 0x90000000;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CTRL = 0x40000000;
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while ((int)IPU_CTRL < 0) {
    }
}

/* math_sqrt_double (e_sqrt) is transcribed in src/core/libc/math_sqrt_double.c */
