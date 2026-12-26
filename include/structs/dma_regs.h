#ifndef STRUCTS_DMA_REGS_H
#define STRUCTS_DMA_REGS_H

/* From rac1-decomp (include/structs/dma_regs.h, GPL-3.0). RAC2 has the same. */

/* The registers of the EE that the C code uses itself. */
#define HW_REG(address) (*(volatile unsigned int *)(address))

/* The IPU, which unpacks movies. */
#define IPU_COMMAND 0x10002000
#define IPU_CONTROL 0x10002010 /* bits 4 to 7: rows in its output */
#define IPU_POSITION 0x10002020 /* bits 0 to 6: the bit it reads; 8 to 11 and 16 to 17: rows in its input */
#define IPU_INPUT_TOP 0x10002030 /* the next 32 bits of its input */

/* DMA channels 1 (to and from VIF1) and 2 (to the GIF). */
#define DMA_VIF1_CONTROL 0x10009000
#define DMA_VIF1_ADDRESS 0x10009010
#define DMA_VIF1_COUNT 0x10009020
#define DMA_GIF_CONTROL 0x1000A000
#define DMA_GIF_ADDRESS 0x1000A010
#define DMA_GIF_COUNT 0x1000A020 /* in quadwords */

/* DMA channels 3 (from the IPU) and 4 (to the IPU). */
#define DMA_FROM_IPU_CONTROL 0x1000B000
#define DMA_FROM_IPU_ADDRESS 0x1000B010
#define DMA_FROM_IPU_COUNT 0x1000B020
#define DMA_TO_IPU_CONTROL 0x1000B400
#define DMA_TO_IPU_ADDRESS 0x1000B410
#define DMA_TO_IPU_COUNT 0x1000B420
#define DMA_TO_IPU_TAG 0x1000B430

/* DMA channel 5 (from the IOP). */
#define DMA_CHANNEL_FROM_IOP 5
#define DMA_FROM_IOP_CONTROL 0x1000C000

/* DMA channels 8 (from scratchpad) and 9 (to scratchpad). */
#define DMA_FROM_SPR_CONTROL 0x1000D000
#define DMA_FROM_SPR_ADDRESS 0x1000D010
#define DMA_FROM_SPR_COUNT 0x1000D020
#define DMA_FROM_SPR_SPR_ADDRESS 0x1000D080
#define DMA_TO_SPR_CONTROL 0x1000D400
#define DMA_TO_SPR_ADDRESS 0x1000D410
#define DMA_TO_SPR_COUNT 0x1000D420
#define DMA_TO_SPR_TAG 0x1000D430
#define DMA_TO_SPR_SPR_ADDRESS 0x1000D480

/* The registers of one channel, as sceDmaGetChan of Sony's libdma gives them. */
typedef struct {
    int chcr; /* 0x00 DMA_..._CONTROL */
    int pad04[3];
    int madr; /* 0x10 the address */
    int pad14[3];
    int qwc; /* 0x20 the count */
    int pad24[3];
    int tadr; /* 0x30 the address of the next tag */
    int pad34[3];
    int asr0; /* 0x40 where a call in the chain returns to */
    int pad44[3];
    int asr1; /* 0x50 */
    int pad54[11];
    int sadr; /* 0x80 the address in the scratchpad */
} sceDmaChan;

/* For all channels. */
#define DMA_CONTROL 0x1000E000
#define DMA_STATUS 0x1000E010
#define DMA_STATUS_FROM_IOP 0x20 /* channel 5 is done; writing it clears it */
#define DMA_PRIORITY 0x1000E020 /* D_PCR */
#define DMA_SKIP 0x1000E030 /* D_SQWC */
#define DMA_RING_SIZE 0x1000E040 /* D_RBSR */
#define DMA_RING_ADDRESS 0x1000E050 /* D_RBOR */
#define DMA_HOLD_READ 0x1000F520
#define DMA_HOLD_WRITE 0x1000F590
#define DMA_HOLD_ALL 0x10000

/* DMA_..._CONTROL */
#define DMA_CHAIN_FROM_MEMORY 5
#define DMA_FROM_MEMORY 1
#define DMA_BUSY 0x100
#define DMA_FROM_SCRATCHPAD 0x80000000 /* in an address: it is in the scratchpad */

/* IPU_CONTROL: how much the IPU still has to give to the DMA. */
#define IPU_OUTPUT_LEFT 0xF0
/* IPU_POSITION: the bit in the 16 bytes that the IPU reads, and how many times 16 bytes it has read ahead. */
#define IPU_BIT(position) ((position) & 127)
#define IPU_READ_AHEAD(position) ((((position) >> 16) & 3) + (((position) >> 8) & 15))

/* An address without its bits for the cache, as the DMA wants it. */
#define PHYSICAL_ADDRESS 0x0FFFFFFF
/* The same memory, but not through the cache. */
#define UNCACHED_SEGMENT 0x20000000
#define UNCACHED(address) (((unsigned int)(address) & PHYSICAL_ADDRESS) | UNCACHED_SEGMENT)

#endif /* STRUCTS_DMA_REGS_H */
