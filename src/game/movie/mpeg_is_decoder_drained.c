#include "include_asm.h"
#include "names.h"

extern int mpeg_dec_get_queued_bytes(unsigned char *);
extern int mpeg_has_no_pictures_decoded(void *);
/* Returns 1 when the video decoder has no queued bytes left and reports no decoded pictures,
   otherwise 0; probably the test that playback has drained. */
int mpeg_is_decoder_drained(void *decoder) { int result = 0; if (!mpeg_dec_get_queued_bytes(decoder)) result = mpeg_has_no_pictures_decoded(decoder) != 0; return result; }
