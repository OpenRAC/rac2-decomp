#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

extern void mpeg_report_error(void *, void *);

extern unsigned int mpeg_alloc_aligned(void *, MpegWorkArea *, unsigned int, unsigned int);

extern char work_area_too_small_message[];

extern void mpeg_send_event_one(int);


extern int mpeg_decode_or_skip_frame(void *, int, int);


/* rac1-decomp src/core/0012AC80.c: func_0012BD60 */
/* Bump allocator out of a region {base, size, used}: round `used` up to
   `align`, reserve `size` bytes, and hand back the aligned offset. On
   overflow it reports through mpeg_report_error and returns 0 WITHOUT
   touching `used`.

   The fitting case is written first (`>=`): 2.9-ee then branches to the
   report on the true side (bnel) and puts the `used` store in the slot
   of the fall-through `b`, as retail. Written overflow-first, as 2.95.3
   needed, 2.9-ee inverts the test and puts the store in a beql slot,
   one instruction short (SIZE 104/108). */
/* Hands out an aligned chunk of memory from a region and reports an error if it is full. */
unsigned int mpeg_alloc_aligned(void *mpeg, MpegWorkArea *region, unsigned int size,
                           unsigned int align) {
    unsigned int aligned;
    unsigned int end;

    aligned = ((region->used + align - 1) / align) * align;
    end = aligned + size;
    if (*(unsigned int *)((char *)region + 0x0) + region->size >= end) {
        region->used = end;
        return aligned;
    }
    mpeg_report_error(mpeg, work_area_too_small_message);
    return 0;
}

extern int mpeg_decode_pictures(void *);
extern int mpeg_read_headers_until_picture(void *);
extern int mpeg_stop_decoding(void *);
extern int mpeg_decode_picture_2(void *, int, int);
extern char image_buffer_alignment_error_format[];

/* rac1-decomp src/core/0012AC80.c: func_0012FBF0 */
/*
 * _getpic (libmpeg.a:mpeg.o): fetch and start decoding one picture.
 * The image buffer (inner +0xD8) must be 64-byte aligned; if not, it is
 * reported through _errMessage with the address and the call fails with
 * -1. Otherwise loop: fetch headers (mpeg_read_headers_until_picture) until one yields no
 * picture (0), the picture counter reaches its target (+0x174 == +0xD4)
 * or the fault flag (+0x848) clears, skipping the fetch when the last
 * decode returned -1. picture_coding_type 1/2/3 call mpeg_decode_picture_2 with
 * that type's running index (+0xA0/+0xA4/+0xA8, I resetting all three)
 * and slot (+0x94/+0x98/+0x9C) and bump the index; type 4 shares the B
 * arm (retail's jump table maps 3 and 4 to one handler); 0 ends the
 * stream through mpeg_stop_decoding and sets inner->0; anything above 4 does
 * nothing. Returns 1 once +0x820 or inner->0 is set.
 *
 * pictureType's initializer and lastResult declared first put both in
 * retail's saved registers and hoist lastResult's 0 into the prologue.
 */
/* Reads the video stream and starts decoding pictures until one is ready or the stream ends. */
int mpeg_decode_pictures(void *mpeg) {
    int pictureType = 1;
    int lastResult = 0;
    sceMpeg *wrapper = mpeg;
    MpegDecoder *decoder = wrapper->sys;

    *(int *)decoder = 0;
    if ((decoder->out_addr & 0x3F) != 0) {
        mpeg_format_error(decoder, image_buffer_alignment_error_format, decoder->out_addr);
        return -1;
    }
    decoder->picture_shown = 0;

    do {
        if (lastResult != -1) {
            for (;;) {
                pictureType = mpeg_read_headers_until_picture(decoder);
                if (pictureType == 0) break;
                if (decoder->picture_structure == decoder->first_picture_structure) break;
                if (decoder->is_mpeg2 == 0) break;
            }
        }

        switch (pictureType) {
        case 0:
            mpeg_stop_decoding(wrapper);
            *(int *)decoder = 1;
            break;
        case 1:
            decoder->b_count = 0;
            decoder->p_count = 0;
            decoder->i_count = 0;
            lastResult = mpeg_decode_picture_2(wrapper, 0, decoder->i_max);
            decoder->i_count = decoder->i_count + 1;
            break;
        case 2:
            lastResult = mpeg_decode_picture_2(wrapper, decoder->p_count, decoder->p_max);
            decoder->p_count = decoder->p_count + 1;
            break;
        case 3:
        case 4:
            lastResult = mpeg_decode_picture_2(wrapper, decoder->b_count, decoder->b_max);
            decoder->b_count = decoder->b_count + 1;
            break;
        }

        if (decoder->picture_shown != 0) {
            return 1;
        }
    } while (*(int *)decoder == 0);

    return 1;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BF40 */
/* _decodeOrSkipFrame (libmpeg): sibling of mpeg_decode_field
   (_decodeOrSkipField), for the frame-picture path. Adapted from
   Lombyte (GPL-3.0) for PAL. */
/* Decodes or skips one full video frame and moves the frame counters forward. */
int mpeg_decode_or_skip_frame(void *mpeg, int frame_index, int frame_limit) {
    Wrapper *wrapper = (Wrapper *)mpeg;
    Obj40 *decoder = wrapper->obj;
    int skipped = 0;
    int decoded_ok;
    int result;

    if (frame_limit == -1 || frame_index < frame_limit) {
        if (decoder->unk008 == 0) {
            wrapper->unk08 = 0;
            decoder->unk008 = 1;
        }
        if (mpeg_prepare_frame_buffers(decoder, 0) == 0) {
            decoded_ok = 0;
        } else {
            decoded_ok = 0;
            decoded_ok = mpeg_decode_picture_data(decoder) != decoded_ok;
        }
        result = decoded_ok;
    } else {
        skipped = 1;
        result = mpeg_prepare_frame_buffers(decoder, 0);
        mpeg_send_event_one((int)wrapper);
    }
    mpeg_finish_picture_decode(decoder, decoder->unk118, decoder->unk004);
    if (decoder->unk174 != 3 && skipped == 0) {
        decoder->unk120 = (decoder->unk120 == 0);
    }
    wrapper->unk08 = decoder->unk118 - decoder->unk0AC;
    if (decoder->unk120 == 0) {
        decoder->unk118 = decoder->unk118 + 1;
        decoder->unk004 = decoder->unk004 + 1;
    }
    return result;
}
