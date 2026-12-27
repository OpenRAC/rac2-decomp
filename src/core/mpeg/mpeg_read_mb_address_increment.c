#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

/* mpeg_read_ipu_vlc_code returns a short: its epilogue sign-extends $v0. */
extern short mpeg_read_ipu_vlc_code(int, int);

extern char str_mpeg_invalid_mb_addr_inc[];

extern int mpeg_peek_bits(void *, int);

extern void mpeg_skip_bits(void *, int);


extern int mpeg_read_mb_address_increment(void *);

extern void mpeg_wait_ipu_idle(void *);


extern char skip_to_next_picture_error_message[];

extern int mpeg_decode_slice_macroblocks(void *, int);

extern int mpeg_wait_block_decode_done(void *);

extern void mpeg_run_block_callbacks(void *, int);

extern int mpeg_decode_picture(void *);

/* rac1-decomp src/core/00125630.c: func_00127748 */
/* Reads how many macroblocks to advance, adding 33 for each escape code in the stream. */
int mpeg_read_mb_address_increment(void *decoder_ptr) {
    MpegDecoder *dec = decoder_ptr;
    unsigned int code;
    int val = 0;
    int cont;
    int ret;

    do {
        code = mpeg_read_ipu_vlc_code((int)dec, 0);
        switch (code) {
        case 35:
            cont = 1;
            val += 33;
            break;
        case 0:
            ret = mpeg_peek_bits(dec, 11);
            if (dec->is_mpeg2 != 0 && ret == 15) {
                mpeg_skip_bits(dec, 11);
                cont = 1;
            } else {
                mpeg_format_error(dec, str_mpeg_invalid_mb_addr_inc, code);
                dec->slice_error = 1;
                return 1;
            }
            break;
        case 34:
            cont = 1;
            break;
        default:
            val += code;
            cont = 0;
            break;
        }
    } while (cont);

    return val;
}

/* rac1-decomp src/core/00125630.c: func_00127858 */
/* Decodes every macroblock of one picture and returns 1 on success, 0 on a stream error. */
int mpeg_decode_picture(void *decoder_ptr) {
    MpegDecoder *dec = decoder_ptr;
    int mb_count;
    int ret;

    dec->mb_buf_index = 0;
    dec->unk_814 = 0;

    mb_count = dec->mb_width * dec->mb_height;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        mb_count >>= 1;
    }

    do {
        ret = mpeg_decode_slice_macroblocks(dec, mb_count);
    } while (ret == 1 || ret == 3);

    mpeg_wait_ipu_idle(dec);
    if (mpeg_wait_block_decode_done(dec) == 0) {
        ret = 2;
    }

    while (((D9_CHCR >> 8) & 1) != 0)
        ;

    if (ret == 0) {
        mpeg_run_block_callbacks(dec, (unsigned int)dec->mb_buf_index < 1);
    }

    if ((unsigned int)(ret - 1) < 2) {
        mpeg_report_error(dec, skip_to_next_picture_error_message);
    }

    return (unsigned int)ret < 1;
}
