#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

/* libgraph's sceGsGParam, as far as this reads it. */
typedef struct {
    short interlace; /* 0x00 */
    short omode;     /* 0x02 */
    short ffmode;    /* 0x04 */
    short version;   /* 0x06 */
    int unk_08;      /* 0x08 */
} GsGParam;


extern void WaitVblankStartIntc(void);

extern long wait_vblank_csr(void);


extern char gs_load_image_dma_timeout_message[];

typedef struct {
    long q[12];
} GsLoadImage;

/* rac1-decomp src/core/001224B0.c: func_00122598 */
/* Returns the current field, bit 13 of the GS CSR (read directly at
   0x12001000, or through wait_vblank_csr), when the display is
   interlaced, and 1 otherwise. In the second arm the bit is taken from
   the call's result before the interlace test, as retail does. */
/* The libgraph interface carries a 32-bit mode argument. This retail graph011
   body ignores it; callers pass zero. Independent interface witness:
   https://github.com/open-goal/jak-project/blob/master/game/graphics/sceGraphicsInterface.h
   (sceGsSyncV(u32 mode)). Only the signature is used, with no HLE code copied. */
/* Returns which screen field is being drawn when the picture is interlaced, otherwise 1. */
int sceGsSyncV(int unused_mode) {
    GsGParam *g_param = gfx_get_data_block_address();
    long csr;

    if (g_param->unk_08 == 0) {
        WaitVblankStartIntc();
        if (g_param->interlace != 1) {
            return 1;
        }
        return (GS_CSR >> 13) & 1;
    }
    csr = (wait_vblank_csr() >> 13) & 1;
    if (g_param->interlace != 1) {
        return 1;
    }
    return csr;
}

ASM_FUNC("asm/core", func_00126284);

/* rac1-decomp src/core/00122818.c: func_00122958 */
/* sceGsExecLoadImage(src, dst): waits for the GS transfer unit
 * (0x1000A000 bit 8) to go idle, starts an image load from src (its
 * 0x70000000 scratchpad segment tagged with bit 31) sized by the 15-bit
 * field in src->q[10], waits again and starts the transfer to dst.
 * Returns -1 after 0x1000000 polls in total. The abort is written out in
 * each loop, not shared through a goto: the compiler merges the two copies
 * into retail's single call, where a shared label needs an extra branch. */
/* Copies an image into the graphics chip with two transfers and waits for the channel each time. */
int sceGsExecLoadImage(GsLoadImage *src, void *dst) {
    unsigned int poll_count = 0;

    while (D2_CHCR & 0x100) {
        if (poll_count++ > 0x1000000) {
            printf_to_deci2_console(gs_load_image_dma_timeout_message);
            return -1;
        }
    }

    D2_QWC = 6;
    if (((unsigned int)src & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)src & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (unsigned int)src & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;

    while (D2_CHCR & 0x100) {
        if (poll_count++ > 0x1000000) {
            printf_to_deci2_console(gs_load_image_dma_timeout_message);
            return -1;
        }
    }

    D2_QWC = (unsigned int)(int)(src->q[10] & 0x7FFF);
    if (((unsigned int)dst & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)dst & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (unsigned int)dst & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}


extern int kernel_process_queue_entry(int);
extern int RemoveIntcHandler(int, int);
extern int AddIntcHandler(int, void *, int);
extern void kernel_process_queue_entry_b(int);

/* rac1-decomp src/core/00123168.c: func_00123168 */
/* sceGsSyncVCallback: install (or, called with arg0 == 0, uninstall) the
   V-sync handler at offset 8/0xC of the GParam block, under
   DisableIntc/EnableIntc of INTC 2 (VBLANK start) around the
   AddIntcHandler/RemoveIntcHandler syscalls. Returns the previous
   handler. */
/* Sets or removes the handler that runs on each screen refresh and returns the old one. */
int sceGsSyncVCallback(void *handler) {
    char *g_param = (char *)gfx_get_data_block_address();
    int intc_line = 2;
    int prev_handler = *(int *)(g_param + 8);

    if (handler == 0) {
        kernel_process_queue_entry(intc_line);
        RemoveIntcHandler(intc_line, *(int *)(g_param + 0xC));
        *(int *)(g_param + 0xC) = 0;
        *(int *)(g_param + 8) = 0;
    } else {
        if (prev_handler != 0) {
            kernel_process_queue_entry(intc_line);
            RemoveIntcHandler(intc_line, *(int *)(g_param + 0xC));
        }
        *(int *)(g_param + 8) = (int)handler;
        *(int *)(g_param + 0xC) = AddIntcHandler(intc_line, handler, -1);
        kernel_process_queue_entry_b(intc_line);
    }
    return prev_handler;
}
