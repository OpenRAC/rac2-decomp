#include "ps2_hw.h"
#include "names.h"

/* libgraph StoreImage execution, transcribed from the public RAC1 reconstruction
 * src/core/gs/store_image.c (sceGsExecStoreImage, GPL-3.0), matched there with the
 * same SDK compiler. As in RAC1, the diagnostic's result is unused and declared void
 * (precedent: src/core/cdvd/cd_ncmd_check_ready.c), and the IMR put returns int and the saved IMR is
 * an int: the 64-bit views give other registers or a longer body.
 * The byte tail uses a real 16-byte FIFO buffer, shared with the drain loop.
 */
extern void printf_to_deci2_console(const char *, ...);

typedef int u128_si __attribute__((mode(TI)));
typedef struct {
    unsigned long SBP:14; unsigned long p14:2; unsigned long SBW:6; unsigned long p22:2;
    unsigned long SPSM:6; unsigned long p30:2; unsigned long DBP:14; unsigned long p46:2;
    unsigned long DBW:6; unsigned long p54:2; unsigned long DPSM:6; unsigned long p62:2;
} SiBitbltbuf;
typedef struct {
    unsigned long RRW:12; unsigned long p12:20; unsigned long RRH:12; unsigned long p44:20;
} SiTrxreg;
typedef struct {
    unsigned int vifcode[4];
    unsigned long giftag[2];
    SiBitbltbuf bitbltbuf; long bitbltbufaddr;
    unsigned long trxpos; long trxposaddr;
    SiTrxreg trxreg; long trxregaddr;
    unsigned long finish; long finishaddr;
    unsigned long trxdir; long trxdiraddr;
} SiStoreImage __attribute__((aligned(16)));

extern char g_str_gs_store_image_msg_a[];
extern char g_str_gs_store_image_msg_b[];
extern char g_str_gs_store_image_msg_c[];
extern char g_str_gs_store_image_msg_d[];
extern u128_si g_zero_quad;
extern unsigned long GsGetIMR(void);
extern int GsPutIMR(unsigned long);

/* Reads an image back from graphics memory into dest: most of it by DMA, the last few quadwords
   and odd bytes through the VIF1 FIFO. Returns 0, or -1 if one of the hardware waits times out. */
int sceGsExecStoreImage(SiStoreImage *packet, u128_si *dest)
{
    unsigned int poll_count = 0;
    int dma_qwords = 0, fifo_qwords = 0, tail_bytes = 0, discard_qwords = 0;
    int width, height, pixel_format, total_bytes, i, padded_size;
    int old_imr;
    int padded_height;
    union { u128_si q; unsigned char c[16]; } tail;

    width = packet->trxreg.RRW;
    height = packet->trxreg.RRH;
    pixel_format = packet->bitbltbuf.SPSM;
    padded_height = 0;
    switch (pixel_format) {
    case 0x00:
    case 0x30:
        total_bytes = width * height * 4;
        tail_bytes = total_bytes & 0xF;
        dma_qwords = (total_bytes >> 4) & ~7u;
        fifo_qwords = (total_bytes >> 4) & 7;
        if (!tail_bytes) {
            padded_height = height;
            discard_qwords = 0;
        } else {
            padded_height = (height + 3) & ~3;
            padded_size = width * padded_height;
            discard_qwords = (padded_size >> 2) - dma_qwords - fifo_qwords - 1;
        }
        break;
    case 0x01:
    case 0x31:
        total_bytes = width * height * 3;
        tail_bytes = total_bytes & 0xF;
        dma_qwords = (total_bytes >> 4) & ~7u;
        fifo_qwords = (total_bytes >> 4) & 7;
        if (!tail_bytes) {
            padded_height = height;
            discard_qwords = 0;
        } else {
            padded_height = (height + 15) & ~15;
            padded_size = width * padded_height;
            padded_size = ((padded_size * 3) >> 4) - dma_qwords;
            discard_qwords = padded_size - fifo_qwords - 1;
        }
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        total_bytes = width * height * 2;
        tail_bytes = total_bytes & 0xF;
        fifo_qwords = (total_bytes >> 4) & 7;
        dma_qwords = (total_bytes >> 4) & ~7u;
        if (!tail_bytes) {
            padded_height = height;
            discard_qwords = 0;
        } else {
            padded_height = (height + 7) & ~7u;
            padded_size = width * padded_height;
            discard_qwords = (padded_size >> 3) - dma_qwords - fifo_qwords - 1;
        }
        break;
    case 0x13:
    case 0x1B:
        total_bytes = width * height;
        tail_bytes = total_bytes & 0xF;
        fifo_qwords = (total_bytes >> 4) & 7;
        dma_qwords = (total_bytes >> 4) & ~7u;
        if (!tail_bytes) {
            padded_height = height;
            discard_qwords = 0;
        } else {
            padded_height = (height + 7) & ~7u;
            padded_size = width * padded_height;
            discard_qwords = (padded_size >> 4) - dma_qwords - fifo_qwords - 1;
        }
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        total_bytes = (width * height) >> 1;
        tail_bytes = total_bytes & 0xF;
        fifo_qwords = (total_bytes >> 4) & 7;
        dma_qwords = (total_bytes >> 4) & ~7u;
        if (!tail_bytes) {
            padded_height = height;
            discard_qwords = 0;
        } else {
            padded_height = (height + 7) & ~7u;
            padded_size = width * padded_height;
            discard_qwords = (padded_size >> 5) - dma_qwords - fifo_qwords - 1;
        }
        break;
    }

    if (tail_bytes) {
        *(long *)((unsigned int)&packet->trxreg | 0x20000000) = (long)(int)packet->trxreg.RRW | ((long)padded_height << 32);
    }

    while (D1_CHCR & 0x100) {
        if (poll_count++ > 0x1000000) {
            printf_to_deci2_console(g_str_gs_store_image_msg_a);
            return -1;
        }
    }

    old_imr = GsPutIMR(GsGetIMR() | 0x200);
    GS_CSR = 2;
    D1_QWC = 7;
    if (((unsigned int)packet & 0x70000000) == 0x70000000) {
        D1_MADR = ((unsigned int)packet & 0x0FFFFFFF) | 0x80000000;
    } else {
        D1_MADR = (unsigned int)packet & 0x0FFFFFFF;
    }
    D1_CHCR = 0x101;
    while (D1_CHCR & 0x100) {
        if (poll_count++ > 0x1000000) {
            printf_to_deci2_console(g_str_gs_store_image_msg_a);
            return -1;
        }
    }

    while (!(GS_CSR & 2)) {
        if (poll_count++ > 0x1000000) {
            printf_to_deci2_console(g_str_gs_store_image_msg_b);
            VIF1_FIFO = g_zero_quad;
            return -1;
        }
    }

    VIF1_STAT = 0x800000;
    GS_BUSDIR = 1;

    if (dma_qwords) {
        D1_QWC = dma_qwords;
        if (((unsigned int)dest & 0x70000000) == 0x70000000) {
            D1_MADR = ((unsigned int)dest & 0x0FFFFFFF) | 0x80000000;
        } else {
            D1_MADR = (unsigned int)dest & 0x0FFFFFFF;
        }
        D1_CHCR = 0x100;
        while (D1_CHCR & 0x100) {
            if (poll_count++ > 0x1000000) {
                printf_to_deci2_console(g_str_gs_store_image_msg_c);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
    }

    for (i = 0; i < fifo_qwords; i++) {
        while (!(VIF1_STAT & 0x1F000000)) {
            if (poll_count++ > 0x1000000) {
                printf_to_deci2_console(g_str_gs_store_image_msg_d);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        dest[dma_qwords + i] = VIF1_FIFO;
    }

    if (tail_bytes) {
        while (!(VIF1_STAT & 0x1F000000)) {
            if (poll_count++ > 0x1000000) {
                printf_to_deci2_console(g_str_gs_store_image_msg_d);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        tail.q = VIF1_FIFO;
        for (i = 0; i < tail_bytes; i++) {
            ((unsigned char *)&dest[dma_qwords + fifo_qwords])[i] = tail.c[i];
        }
        for (i = 0; i < discard_qwords; i++) {
            while (!(VIF1_STAT & 0x1F000000)) {
                if (poll_count++ > 0x1000000) {
                    printf_to_deci2_console(g_str_gs_store_image_msg_d);
                    GS_CSR = 0x100;
                    GS_BUSDIR = 0;
                    GIF_CTRL = 1;
                    VIF1_FBRST = 1;
                    return -1;
                }
            }
            tail.q = VIF1_FIFO;
        }
    }

    VIF1_STAT = 0;
    GS_BUSDIR = 0;
    GsPutIMR(old_imr);
    {
        u128_si zero_quad = g_zero_quad;
        GS_CSR = 2;
        VIF1_FIFO = zero_quad;
    }
    return 0;
}
