#include "common.h"
#include "structs/movie.h"
extern int mpeg_dec_print_message(void *, int *);
extern int mpeg_dec_callback_add_dma(void);
extern int mpeg_dec_callback_save_state(void);
extern int mpeg_dec_callback_restore_state(void);
extern int mpeg_dec_callback_get_timestamp(void *, void *);

typedef int (*MpegCallback)(void *mpeg, void *cb_data, void *data);
/* What sce_mpeg_add_callback asks for (the numbers are those of the library). */
enum MpegCallback { MPEG_ERROR = 0, MPEG_NO_DATA = 1, MPEG_STOP_DMA = 2, MPEG_RESTART_DMA = 3, MPEG_TIME_STAMP = 5 };

/* Creates the video decoder at the start of the block, registers its callbacks, resets it and
   initializes the input buffer at +0x48. Always returns 1. */
/* Sets up the video decoder, registers its callbacks and initialises its input buffer. */
/* rac1-decomp src/game/movie/videodec.c: videoDecCreate() */
int mpeg_dec_init(char *dec, unsigned char *data, int size, void *input, void *tags, int count, void *stamps,
                   int stamp_count) {
    sceMpegCreate(dec, data, size);
    sceMpegAddCallback(dec, MPEG_ERROR, (int)mpeg_dec_print_message, 0);
    sceMpegAddCallback(dec, MPEG_NO_DATA, (int)mpeg_dec_callback_add_dma, 0);
    sceMpegAddCallback(dec, MPEG_STOP_DMA, (int)mpeg_dec_callback_save_state, 0);
    sceMpegAddCallback(dec, MPEG_RESTART_DMA, (int)mpeg_dec_callback_restore_state, 0);
    sceMpegAddCallback(dec, MPEG_TIME_STAMP, (int)mpeg_dec_callback_get_timestamp, 0);
    mpeg_dec_reset_state(dec);
    mpeg_vibuf_init(&((VideoDec *)dec)->input, input, tags, count, stamps, stamp_count);
    return 1;
}
