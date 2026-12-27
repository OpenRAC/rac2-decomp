#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"


extern int mpeg_peek_bits(void *, int);

extern int mpeg_decode_slice_macroblocks(void *, int);

extern int mpeg_wait_block_decode_done(void *);

extern void mpeg_run_block_callbacks(void *, int);

extern int mpeg_read_slice_header(void *, int, int *, int *, void *);

extern int mpeg_read_mb_address_increment(void *);

extern char too_many_macroblocks_error_message[];

extern int mpeg_decode_macroblock_modes(void *, int *, int *, int *, void *, void *, void *);

extern int mpeg_decode_macroblock_motion(void *, int, int, int, int, void *, void *, void *);

extern char skipped_macroblock_in_i_picture_error_message[];

/* rac1-decomp src/core/00125630.c: func_00127A90 */
/* slice0 (libmpeg.a:mpc.o): the per-picture macroblock loop -- sliceA0
 * (mpeg_read_slice_header) parses the first slice header and starting mb address
 * (local "mbAddr"/"mbInc" pair, plus the zeroed 8-word block-info struct
 * at local0); then while mbAddr < mbCount: waitBdecOut (mpeg_wait_block_decode_done)
 * must succeed; if this macroblock doesn't already have a pending
 * mbAddressIncrement (mbInc==0, i.e. a fresh slice), peek 23 bits looking
 * for the next slice_start_code prefix, and if found read the next
 * mbAddressIncrement (mpeg_read_mb_address_increment) -- both faulting through +0x11C;
 * decode (decMB0, mpeg_decode_macroblock_modes) when mbInc==1, else skip (skipMB0,
 * mpeg_handle_skipped_macroblock) the run of skipped macroblocks; run motion compensation
 * (motionComp0, mpeg_decode_macroblock_motion) on the result; for every macroblock after
 * the first, run the previous macroblock's IPU motion-comp dispatch
 * (doMC, mpeg_run_block_callbacks) using the alternating +0x810 buffer index before
 * flipping it; advance mbAddr and consume one mbInc, looping until the
 * picture's macroblocks are exhausted (return 0) or a fault (1/2/3)
 * happens along the way.
 */
/* Decodes the macroblocks of one picture in order. Returns 0 when done, or a nonzero code if the stream is damaged. */
int mpeg_decode_slice_macroblocks(void *decoder_ptr, int mbCount) {
    MpegDecoder *dec = decoder_ptr;
    int mbAddr = 0;
    int mbInc = 0;
    int mb_type, motion_type, dct_type;
    int pmv[8];
    int mvfs[4];
    int dmvector[4];
    int r;

    r = mpeg_read_slice_header(dec, mbCount, &mbAddr, &mbInc, pmv);
    if (r != 0) {
        return r;
    }
    dec->slice_error = 0;

    for (;;) {
        int mbIdx;
        char *entry;

        if (!(mbAddr < mbCount)) {
            return 0;
        }

        mbIdx = dec->mb_buf_index;
        entry = (char *)dec + mbIdx * 0x140;
        *(int *)(entry + 0x6CC) = 0;
        r = mpeg_wait_block_decode_done(dec);
        if (r == 0) {
            return 2;
        }

        if (mbInc == 0) {
            int peeked = mpeg_peek_bits(dec, 0x17);
            if (peeked == 0) {
                dec->slice_error = 0;
                return 3;
            }
            if (dec->slice_error != 0) {
                dec->slice_error = 0;
                return 3;
            }

            mbInc = mpeg_read_mb_address_increment(dec);
            if (dec->slice_error != 0) {
                dec->slice_error = 0;
                return 1;
            }
        }

        if (!(mbAddr < mbCount)) {
            mpeg_report_error(dec, too_many_macroblocks_error_message);
            return 2;
        }

        if (mbInc == 1) {
            r = mpeg_decode_macroblock_modes(dec, &mb_type, &motion_type, &dct_type, pmv,
                               mvfs, dmvector);
            if (r == 0) {
                dec->slice_error = 0;
                return 1;
            }
        } else {
            r = mpeg_handle_skipped_macroblock(dec, pmv, &motion_type, mvfs, &mb_type);
            if (r == 0) {
                dec->slice_error = 0;
                return 2;
            }
        }

        r = mpeg_decode_macroblock_motion(dec, mbAddr, mbInc, mb_type, motion_type, pmv,
                           mvfs, dmvector);
        if (r == 0) {
            dec->slice_error = 0;
            return 2;
        }

        if (mbAddr != 0) {
            int cur_slot = dec->mb_buf_index;
            mpeg_run_block_callbacks(dec, cur_slot ^ 1);
        }

        mbAddr = mbAddr + 1;
        dec->mb_buf_index ^= 1;
        mbInc = mbInc - 1;
    }
}

/* rac1-decomp src/core/00125630.c: func_00127C80 */
/* arg0 is a moby/entity-ish struct: a table index at +0x810 selects a
 * +0x140-strided sub-entry whose +0x6CC field gets set, and several
 * other struct-pointer outputs get filled from +0x150/+0x174 flags.
 * Ends by clearing bit 0 of *a4, reporting through mpeg_report_error (an
 * already-matched "log to skipped_macroblock_in_i_picture_error_message" family member) first when
 * +0x150 == 1. The mpeg_report_error call takes arg0 -- the moby struct,
 * still live in $4 -- not a4/s0, which is a common trap here. */
/* Handles a skipped macroblock by setting default motion data and clearing its intra flag. Returns 0 on a stream error. */
int mpeg_handle_skipped_macroblock(MpegDecoder *decoder_ptr, int *pmv, int *motion_type, int *mvfs, int *mb_type) {
    int idx;
    char *entry;
    int ret = 1;
    int c;
    int mask;

    idx = decoder_ptr->mb_buf_index;
    entry = (u8 *)decoder_ptr + idx * 0x140;
    *(int *)(entry + 0x6CC) = 1;
    decoder_ptr->dc_reset = 1;

    if (decoder_ptr->picture_coding_type == MPEG_PICTURE_P) {
        *(int *)((char *)pmv + 0x14) = 0;
        *(int *)((char *)pmv + 0x10) = 0;
        *(int *)((char *)pmv + 0x4) = 0;
        *(int *)((char *)pmv + 0x0) = 0;
    }

    if (decoder_ptr->picture_structure == MPEG_FRAME_PICTURE) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        c = (decoder_ptr->picture_structure == MPEG_BOTTOM_FIELD);
        mvfs[1] = c;
        *mvfs = c;
    }

    if (decoder_ptr->picture_coding_type == MPEG_PICTURE_I) {
        mpeg_report_error(decoder_ptr, skipped_macroblock_in_i_picture_error_message);
        ret = 0;
    }
    mask = *mb_type;
    mask &= ~1;
    *mb_type = mask;
    return ret;
}
