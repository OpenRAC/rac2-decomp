#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

/* func_0012C508 returns a short: its epilogue sign-extends $v0. */
extern short mpeg_read_ipu_vlc_code(int, int);

extern char r1_D_001538A8[];

extern int mpeg_peek_bits(void *, int);

extern void mpeg_skip_bits(void *, int);

extern void r1_func_0012C430(void *, char *, int);

extern int mpeg_read_mb_address_increment(void *);

extern void mpeg_wait_ipu_idle(void *);

extern void r1_func_0012C468(void *, void *);

extern char r1_D_001538E0[];

extern int mpeg_decode_slice_macroblocks(void *, int);

extern int mpeg_wait_block_decode_done(void *);

extern int r1_func_001263A8(void *, int);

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
                r1_func_0012C430(dec, r1_D_001538A8, code);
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
        r1_func_001263A8(dec, (unsigned int)dec->mb_buf_index < 1);
    }

    if ((unsigned int)(ret - 1) < 2) {
        r1_func_0012C468(dec, r1_D_001538E0);
    }

    return (unsigned int)ret < 1;
}
