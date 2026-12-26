#include "common.h"
#include "structs/mpeg.h"


/* Copied mechanically from Lombyte sdk/library/update_temp_track_data.c; current source and actual
 * SDK-built full object/ref body pinned in donor-proof.json. Algorithm,
 * layout, signedness, expressions and source order preserved. Function
 * rename and duplicate EE scalar-type/include context removal only.
 * The donor SDK compiler b9aef69 differs; RAC2 acceptance requires its own qualification. */
/*
MIT License

Copyright (c) 2026 Mateusz Kłysz

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

/* Keeps track of the frame order numbers of pictures so they stay in step when a new group starts. */
/* rac1-decomp src/core/mpeg/motion_comp.c: update_temp_track_data() */
void mpeg_update_temporal_tracking(void *decoder_arg, int temporal_reference) {
    struct MpegDecoder *decoder = (struct MpegDecoder *)decoder_arg;
    int wrapped = 0;
    int old_reference = 0;
    int max;

    if (decoder->picture_coding_type != MPEG_PICTURE_B) {
        if (temporal_reference != 0) {
            if (temporal_reference < 0) {
                wrapped = decoder->temporal_reference_gop_reset == 0;
            }
            decoder->temporal_reference_gop_reset = 0;
            old_reference = temporal_reference;
        }
    }

    decoder->temporal_reference_framenum = decoder->temporal_reference_base + temporal_reference;

    if (wrapped) {
        if (old_reference >= temporal_reference) {
            decoder->temporal_reference_framenum += 0x400;
        }
    }

    max = decoder->true_framenum_max;
    if (max < decoder->temporal_reference_framenum) {
        max = decoder->temporal_reference_framenum;
    }
    decoder->true_framenum_max = max;
}

extern int mpeg_read_bits(void *, int);
extern void mpeg_read_extension_data(void *);

/* Reads a group of pictures header and resets the frame order tracking. */
void mpeg_read_gop_header(MpegDecoder *decoderBytes) {
    decoderBytes->unk_E8 = 0;
    decoderBytes->temporal_reference_gop_reset = 1;
    decoderBytes->temporal_reference_base = decoderBytes->true_framenum_max + 1;
    mpeg_read_bits(decoderBytes, 1);
    mpeg_read_bits(decoderBytes, 5);
    mpeg_read_bits(decoderBytes, 6);
    mpeg_read_bits(decoderBytes, 1);
    mpeg_read_bits(decoderBytes, 6);
    mpeg_read_bits(decoderBytes, 6);
    decoderBytes->closed_gop = mpeg_read_bits(decoderBytes, 1);
    decoderBytes->broken_link = mpeg_read_bits(decoderBytes, 1);
    mpeg_read_extension_data(decoderBytes);
}
