#include "common.h"

extern void SignalSema(int);
extern int WaitSema(int);

/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */


/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */


extern int mpeg_vibuf_get_queued_bytes(unsigned char *owner);

/* Returns how many bytes are waiting in the video buffer. */
s32 mpeg_vibuf_get_queued_bytes(u8 *buf) {
    s32 bytes;
    WaitSema(*(s32 *)(buf + 0x40));
    bytes = (*(s32 *)(buf + 0x10) << 11) + *(s32 *)(buf + 0x14);
    SignalSema(*(s32 *)(buf + 0x40));
    return bytes;
}
