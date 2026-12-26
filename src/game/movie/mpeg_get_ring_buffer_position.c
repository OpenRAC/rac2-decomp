#include "common.h"
#include "structs/movie.h"

extern int mpeg_vobuf_is_empty(void *a0);


/* Returns zero when a helper reports non-zero, otherwise combines three fields of the pointed-to block (a difference plus a third term, taken modulo that third term) scaled by a constant and added to the first field. */
/* rac1-decomp src/game/movie/vobuf.c: voBufGetTag() */
char *mpeg_get_ring_buffer_position(VoBuf *buf) {
    if (mpeg_vobuf_is_empty(buf))
        return 0;
    return buf->packets + ((buf->put - buf->count + buf->size) % buf->size) * VO_PACKET_SIZE;
}


/* Counts a timer at offset 0xc down by one, stopping at zero. */
/* rac1-decomp src/game/movie/vobuf.c: voBufDecCount() */
void voBufDecCount(VoBuf *buf) {
    if (buf->count > 0) {
        buf->count--;
    }
}
