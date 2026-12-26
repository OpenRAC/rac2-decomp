#include "common.h"
#include "game/gameplay.h"
#include "structs/movie.h"


/* Returns the next free video output frame, or 0 if there is none. */
/* rac1-decomp src/game/movie/vobuf.c: voBufGetData() */
char *mpeg_vobuf_get_next_frame(VoBuf *buf) {
    if (voBufIsFull(buf)) {
        return 0;
    }
    return buf->frames + buf->put * VO_FRAME_SIZE;
}

/* Returns true when no video output frame is filled. */
s32 mpeg_vobuf_is_empty(u8 *pool) { return *(u32 *)(pool + 0xc) < 1; }
