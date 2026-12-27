#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern void sce_ipu_stop_dma(void *arg0);

/* rac1-decomp src/core/0012CC70.c: func_0012CC70 */
/* Stops the picture DMA for this decoder and saves its state. */
void mpeg_stop_dma_rac1(sceMpeg *mpeg) {
    sce_ipu_stop_dma(&mpeg->sys->ipu_dma_state);
}
