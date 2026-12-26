#include "common.h"
#include "structs/gs_packet.h"

extern int g_shadow_splice_enabled[] __attribute__((sda));
extern int g_shadow_splice_tag[] __attribute__((sda));
extern int g_shadow_splice_dma_cursor[] __attribute__((sda));
extern char g_shadow_group_list[];
extern void shadow_prepare_drawing(void);
extern void gfx_shadow_list_draw(void *);

/* Splice graphics setup commands into the DMA chain, or close its tag.
 * Advance an integer cursor before publishing it to keep the saved tag address.
 */
void ConfigureGraphicsSetupDmaChain(void)
{
    unsigned int *saved;
    int next;
    if (!g_shadow_splice_enabled[0]) {
        ((unsigned int *)g_shadow_splice_tag[0])[0] = DMA_CNT(0);
        ((unsigned int *)g_shadow_splice_tag[0])[1] = 0;
        ((unsigned int *)g_shadow_splice_tag[0])[2] = 0;
        ((unsigned int *)g_shadow_splice_tag[0])[3] = 0;
    } else {
        next = g_shadow_splice_dma_cursor[0];
        saved = (unsigned int *)next;
        next += 16;
        g_shadow_splice_dma_cursor[0] = next;
        ((unsigned int *)g_shadow_splice_tag[0])[0] = 0x20000000;
        ((unsigned int *)g_shadow_splice_tag[0])[1] = (unsigned int)g_shadow_splice_dma_cursor[0];
        ((unsigned int *)g_shadow_splice_tag[0])[2] = 0;
        ((unsigned int *)g_shadow_splice_tag[0])[3] = 0;
        shadow_prepare_drawing();
        gfx_shadow_list_draw(g_shadow_group_list);
        ((unsigned int *)g_shadow_splice_dma_cursor[0])[0] = 0x20000000;
        ((unsigned int *)g_shadow_splice_dma_cursor[0])[1] = (unsigned int)(g_shadow_splice_tag[0] + 16);
        ((unsigned int *)g_shadow_splice_dma_cursor[0])[2] = 0;
        ((unsigned int *)g_shadow_splice_dma_cursor[0])[3] = 0;
        g_shadow_splice_dma_cursor[0] += 16;
        saved[0] = 0x20000000;
        saved[1] = (unsigned int)g_shadow_splice_dma_cursor[0];
        saved[2] = 0;
        saved[3] = 0;
    }
}
