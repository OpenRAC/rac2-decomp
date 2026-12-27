#include "common.h"
#include "structs/mpeg.h"


/* Marks the MPEG picture decoder as finished with the current picture. */
/* rac1-decomp src/core/mpeg/motion_comp.c: mpeg_mark_picture_output() */
int mpeg_finish_reference_image(void *decoder_arg) {
    struct MpegDecoder *decoder = (struct MpegDecoder *)decoder_arg;
    int r = 1;
    if (decoder->started != 2) {
        int v = decoder->frame_count;
        decoder->started = 2;
        decoder->frame_base = v;
    }
    decoder->picture_shown = r;
    return r;
}

/* The MPEG library's picture timestamp and flags: the picture's presentation
   timestamp, its decoding timestamp and a packed word of the picture's coding
   fields. Carried from rac1-decomp's func_00129CA0 (src/core/00125630.c), the
   same library with this image's +0x3E20 core shift; func_00121AB8 is its
   __muldi3. */
extern s64 __muldi3(s64 a, s64 b);

/* Works out the timestamp and flags for an MPEG picture and writes them to the output slots. */
s64 mpeg_get_pts_dts_flags(void *decoder, void *picture, void *pts_out, void *dts_out, void *flags_out) {
    MpegDecoder *dec = decoder;
    MpegRefImage *pic = picture;
    s64 *pts = pts_out;
    s64 value;
    s64 flags;

    if (dec->guess_pts != 0) {
        s32 previous_pts;
        /* A picture without a timestamp probably gets one worked out from the previous
           picture's. */
        value = pic->pts;
        if (value >= 0 || (previous_pts = dec->last_pts) < 0) {
            *pts = value;
        } else {
            s32 field_count = dec->last_fields;
            s64 both_odd = __muldi3(field_count & 1, dec->frame_period & 1);
            s32 odd_count = dec->pts_rounding;
            s32 round_up = __muldi3(both_odd, odd_count & 1);
            *pts = previous_pts + ((s32)(__muldi3(dec->frame_period, field_count) >> 1) + round_up);
            if (__muldi3(field_count & 1, dec->frame_period & 1)) {
                dec->pts_rounding = odd_count + 1;
            }
        }
    } else {
        *pts = pic->pts;
    }
    if (dec->replacement_pts_state == 2 && (value = dec->replacement_pts) >= 0) {
        *pts = value;
        dec->replacement_pts_state = 0;
        dec->replacement_pts = -1;
    }
    *(s64 *)dts_out = pic->dts;
    flags = ((s64)pic->progressive_sequence << 8) | ((s64)pic->progressive_frame << 7)
           | ((s64)pic->top_field_first << 6) | ((s64)pic->repeat_first_field << 5)
           | ((s64)pic->picture_structure << 3) | pic->picture_coding_type;
    *(s64 *)flags_out = flags;
    return flags;
}

extern void mpeg_output_picture();
extern unsigned int display_values_by_picture_flags[];
extern void mpeg_store_reference_image(void *arg0, void *arg1);

/* rac1-decomp src/core/00125630.c: func_0012DC50 */
/* Hands a decoded MPEG picture over to the video output and starts the copy to the screen. */
void mpeg_output_picture(MpegDecoder *dec, MpegRefImage *pic) {
    sceMpeg *transfer;
    long flags;

    transfer = dec->mpeg;
    mpeg_get_pts_dts_flags(dec, pic, &transfer->pts, &transfer->dts, &transfer->flags);
    transfer = dec->mpeg;
    flags = transfer->flags;
    dec->last_pts = transfer->pts;
    dec->last_fields = display_values_by_picture_flags[(int)(flags >> 5) & 0xF];
    dec->out_display_width = pic->display_horizontal_size;
    dec->out_display_height = pic->display_vertical_size;
    dec->out_horizontal_offset[0] = pic->frame_centre_horizontal_offset[0];
    dec->out_horizontal_offset[1] = pic->frame_centre_horizontal_offset[1];
    dec->out_horizontal_offset[2] = pic->frame_centre_horizontal_offset[2];
    dec->out_vertical_offset[0] = pic->frame_centre_vertical_offset[0];
    dec->out_vertical_offset[1] = pic->frame_centre_vertical_offset[1];
    dec->out_vertical_offset[2] = pic->frame_centre_vertical_offset[2];
    if (mpeg_check_picture_fits_heap(dec, pic) == 0) return;
    if (pic->status != 1) return;
    if (dec->csc_output != 0) {
        mpeg_store_reference_image(dec, pic);
    } else {
        mpeg_copy_picture_to_screen(dec, pic);
    }
    mpeg_finish_reference_image(dec);
}

ASM_FUNC("asm/core", mpeg_convert_picture_colors);
