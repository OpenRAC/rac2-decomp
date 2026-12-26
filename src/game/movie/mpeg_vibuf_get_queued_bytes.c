#include "common.h"
#include "structs/movie.h"

extern void SignalSema(int);
extern int WaitSema(int);

/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */


/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */


/* Returns how many bytes are waiting in the video buffer. */
/* rac1-decomp src/game/movie/vibuf.c: viBufCount() */
int mpeg_vibuf_get_queued_bytes(ViBuf *buf) {
    int count;
    WaitSema(buf->sema);
    count = (buf->used_slots << VI_SLOT_LOG2) + buf->new_bytes;
    SignalSema(buf->sema);
    return count;
}
