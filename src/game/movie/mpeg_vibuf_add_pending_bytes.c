#include "common.h"
#include "structs/movie.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/movie.h"

/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */

/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */

extern char g_str_mpeg_buf_add_dma[];

/* Adds a number of bytes to the amount of data waiting in the video buffer. */
void mpeg_vibuf_add_pending_bytes(ViBuf *buf, s32 byteCount) {
    WaitSema(*(s32 *)((u8 *)buf+0x40));
    *(s32 *)((u8 *)buf+0x14) += (s32)byteCount;
    *(long *)((u8 *)buf+0x48) = (long)byteCount + *(long *)((u8 *)buf+0x48);
    SignalSema(*(s32 *)((u8 *)buf+0x40));
}
/* Refills the video buffer's DMA tags after the decoder has used up some data, then restarts the transfer. */
int viBufAddDMA(ViBuf *vb) {
    int linkPrev = 0;
    unsigned int chcr;
    int idx;
    int usedSlots;
    int newCount;
    int i;
    int readSlot;
    int writeSlot;

    WaitSema(vb->sema);
    if (vb->is_active == 0) {
        mpeg_set_debug_value(g_str_mpeg_buf_add_dma);
        return 0;
    }
    mpeg_start_dma4(5);
    chcr = D4_CHCR;
    readSlot = mpeg_vibuf_addr_to_slot(vb, D4_MADR);
    usedSlots = (readSlot + vb->slot_count - vb->first_slot) % vb->slot_count;
    vb->first_slot = (vb->first_slot + usedSlots) % vb->slot_count;
    vb->used_slots -= usedSlots;
    writeSlot = (vb->first_slot + vb->used_slots) % vb->slot_count;

    newCount = vb->new_bytes / 0x800;
    vb->new_bytes -= newCount << 11;
    if (newCount > 0) {
        int last = vb->slot_count - 1;
        int prev = (vb->first_slot + vb->used_slots + last) % vb->slot_count;
        scTag2((unsigned long *)(vb->tags + prev * 16), (int)vb->data + (prev << 11), 3, 0x80);
        linkPrev = 1;
    }
    idx = writeSlot;
    for (i = 0; i < newCount; i++) {
        int tagBits = 0;
        if (i != newCount - 1) {
            tagBits = 3;
        }
        scTag2((unsigned long *)(vb->tags + idx * 16), (int)vb->data + (idx << 11), tagBits, 0x80);
        idx = (idx + 1) % vb->slot_count;
    }
    vb->used_slots += newCount;
    if (vb->used_slots != 0) {
        if (linkPrev) {
            chcr = (chcr & 0x0FFFFFFF) | 0x30000000;
        }
        mpeg_start_dma4(chcr | 0x100);
    }
    SignalSema(vb->sema);
    return 1;
}
