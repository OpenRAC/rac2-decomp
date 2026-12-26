#ifndef CORE_GS_GS_REGS_H
#define CORE_GS_GS_REGS_H

#include "common.h"

/* From rac1-decomp (include/core/gs/gs_regs.h, GPL-3.0): only what the code here uses. */

/* In a tag for the GIF */
#define GIF_TAG_COUNT 0x7FFF /* NLOOP */

/* How often the functions of libgraph and libdma look at a register before they give up */
#define GS_POLL_MAX 0x1000000

#define GS_REG_FINISH 0x61 /* asks for GS_CSR_FINISH */

#endif /* CORE_GS_GS_REGS_H */
