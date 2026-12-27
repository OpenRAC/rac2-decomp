#include "common.h"
#include "structs/gs_packet.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

extern void mpeg_wait_ipu_idle(void *);


extern int mpeg_read_bits(void *, int);


extern void mpeg_read_quant_matrix_extension(void *);

extern char chroma_intra_matrix_error_message[];

extern char str_mpeg_load_chroma_non_intra_qm[];

extern void mpeg_read_picture_display_extension(void *);


extern void mpeg_skip_copyright_extension(void *);

extern int mpeg_decode_picture(void *);

extern char odd_field_picture_count_error_message[];

extern char unknown_picture_structure_error_message[];

extern void mpeg_output_picture();

extern void mpeg_output_field_pair();

extern char str_mpeg_buffer_too_small_fmt[];



/* rac1-decomp src/core/00125630.c: func_001292E0 */
/* quantMatrixExtension (libmpeg.a:mpc.o): ISO/IEC 13818-2 6.2.3.2
 * quant_matrix_extension(). Unlike the reference decoder's 64-coefficient
 * software copy loops, this hardware-assisted port just flags the IPU to
 * pull the following intra/non-intra matrix straight off the bitstream
 * (waitIpuIdle, sendIpuCommand(0x50000000 / 0x58000000), waitIpuIdle) when
 * load_intra/non_intra_quantizer_matrix is set, storing the flag at
 * +0x840/+0x844 either way. The chroma variants aren't hardware-supported:
 * setting either just logs a warning through mpeg_report_error.
 */
/* Reads the quantizer matrix flags of an MPEG video header and tells the video chip to load the matrices. */
void mpeg_read_quant_matrix_extension(void *decoder) {
    MpegDecoder *dec = decoder;
    int load_flag;

    load_flag = mpeg_read_bits(dec, 1);        /* load_intra_quantizer_matrix */
    dec->load_intra_quantiser_matrix = load_flag;
    if (load_flag != 0) {
        mpeg_wait_ipu_idle(dec);
        mpeg_send_ipu_command(dec, 0x50000000);
        mpeg_wait_ipu_idle(dec);
    }

    load_flag = mpeg_read_bits(dec, 1);        /* load_non_intra_quantizer_matrix */
    dec->load_non_intra_quantiser_matrix = load_flag;
    if (load_flag != 0) {
        mpeg_wait_ipu_idle(dec);
        mpeg_send_ipu_command(dec, 0x58000000);
        mpeg_wait_ipu_idle(dec);
    }

    if (mpeg_read_bits(dec, 1) != 0) {    /* load_chroma_intra_quantizer_matrix */
        mpeg_report_error(dec, chroma_intra_matrix_error_message);
    }

    if (mpeg_read_bits(dec, 1) != 0) {    /* load_chroma_non_intra_quantizer_matrix */
        mpeg_report_error(dec, str_mpeg_load_chroma_non_intra_qm);
    }
}

/* rac1-decomp src/core/00125630.c: func_001293A8 */
/* Reads the display offsets of an MPEG picture header into the video decoder. */
void mpeg_read_picture_display_extension(void *decoder_arg) {
    MpegDecoder *dec = decoder_arg;
    int offset_count;
    int i;

    if (dec->progressive_sequence != 0) {
        if (dec->repeat_first_field == 0) {
            offset_count = 1;
        } else {
            offset_count = dec->top_field_first != 0 ? 3 : 2;
        }
    } else {
        if (dec->picture_structure != MPEG_FRAME_PICTURE) {
            offset_count = 1;
        } else {
            offset_count = dec->repeat_first_field != 0 ? 3 : 2;
        }
    }

    for (i = 0; i < offset_count; i++) {
        dec->frame_centre_horizontal_offset[i] = mpeg_read_bits(dec, 0x10);
        mpeg_read_bits(dec, 1);
        dec->frame_centre_vertical_offset[i] = mpeg_read_bits(dec, 0x10);
        mpeg_read_bits(dec, 1);
    }
}

/* rac1-decomp src/core/00125630.c: func_001294A0 */
/* copyrightExtension (libmpeg.a:mpc.o) -- ISO/IEC 13818-2 6.2.3.6: skip the
 * copyright_extension() fields with mpeg_read_bits (nextBit, "get n bits").
 * Reference decoder (mpeg2decode gethdr.c copyright_extension()) assigns
 * each field to a local only used by its VERBOSE printf, which this port
 * drops entirely, so every nextBit's result is a dead store the compiler
 * elides -- the sequence is bare `nextBit(s, width)` calls, and the final
 * one, its value discarded, becomes 2.9-ee's bare tail jump.
 */
/* Skips over the copyright information in an MPEG video header. */
void mpeg_skip_copyright_extension(void *decoder) {
    mpeg_read_bits(decoder, 1);   /* copyright_flag */
    mpeg_read_bits(decoder, 8);   /* copyright_identifier */
    mpeg_read_bits(decoder, 1);   /* original_or_copy */
    mpeg_read_bits(decoder, 7);   /* reserved */
    mpeg_read_bits(decoder, 1);   /* marker_bit */
    mpeg_read_bits(decoder, 20);  /* copyright_number_1 */
    mpeg_read_bits(decoder, 1);   /* marker_bit */
    mpeg_read_bits(decoder, 22);  /* copyright_number_2 */
    mpeg_read_bits(decoder, 1);   /* marker_bit */
    mpeg_read_bits(decoder, 22);  /* copyright_number_3 */
}

/* rac1-decomp src/core/00125630.c: func_00129530 */
/*
 * Decoder state step: if the picture state (s+0x174) is 3 and s+0x120 is
 * set, report odd_field_picture_count_error_message through mpeg_report_error, clear s+0x120 and re-read
 * the state; pick the target pointer by state (3 -> +0x1C0, 1 -> +0x1D0,
 * 2 -> +0x1E0, anything else -> +0x1C0 plus a unknown_picture_structure_error_message report; the
 * field is a POINTER, the target of the final +0x28 write); then
 * r = mpeg_decode_picture(s), and if r, target->+0x28 = 1. Exact under both
 * compilers.
 *
 * It is a `switch`, with the case bodies in the order 3, 1, 2, default.
 * GCC's decision tree is fixed (==2, <3, ==1 / ==3), but the body that
 * follows the dispatch is the first case in source order, and jump.c
 * then turns `beq 3,case3; b default` into retail's `bne 3,default` plus
 * fall-through (the nested-if decode was 200 against 204). The state is
 * re-read into the local after the report, as 2.95.3 needs; switching on
 * the memory re-read is exact under 2.9-ee too.
 */
/* Picks the frame buffer for the current MPEG picture, decodes it and marks it ready. */
int mpeg_decode_picture_data(void *decoder) {
    MpegDecoder *dec = decoder;
    int state = dec->picture_structure;
    MpegRefImage *target;
    int result;

    if (state == 3 && dec->second_field != 0) {
        mpeg_report_error(dec, odd_field_picture_count_error_message);
        dec->second_field = 0;
        state = dec->picture_structure;
    }
    switch (state) {
    case 3:
        target = dec->ref_images[2];
        break;
    case 1:
        target = dec->ref_images[6];
        break;
    case 2:
        target = dec->ref_images[10];
        break;
    default:
        target = dec->ref_images[2];
        mpeg_report_error(dec, unknown_picture_structure_error_message);
        break;
    }
    result = mpeg_decode_picture(dec);
    if (result != 0) {
        target->status = 1;
    }
    return result;
}

/* rac1-decomp src/core/00125630.c: func_00129600 */
/* Decodes the pending MPEG picture into its frame buffer and advances the decoder state. */
void mpeg_finish_picture_decode(void *decoder, int slice_count, int do_decode) {
    MpegDecoder *dec = decoder;
    MpegRefImage *buf_a;
    MpegRefImage *buf_b;

    if (do_decode != 0) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (dec->picture_coding_type == MPEG_PICTURE_B) {
                buf_a = dec->ref_images[3];
            } else {
                buf_a = dec->ref_images[0];
            }
            mpeg_output_picture(dec, (int)buf_a, slice_count - 1);
        } else {
            if (dec->picture_coding_type == MPEG_PICTURE_B) {
                buf_a = dec->ref_images[7];
                buf_b = dec->ref_images[11];
            } else {
                buf_a = dec->ref_images[4];
                buf_b = dec->ref_images[8];
            }
            mpeg_output_field_pair(dec, (int)buf_a, (int)buf_b, slice_count - 1);
        }
    }
    if (dec->replacement_pts_state == 1) {
        dec->replacement_pts_state = 2;
    }
}

#define PP_(o) (*(char **)((char *)p + (o)))
#define RDY_(o) (*(int *)(PP_(o) + 0x28))

/* rac1-decomp src/core/00125630.c: func_0012D4B0 */
/* Picks and prepares the next MPEG frame buffers, then fills in the picture record. Returns 1 when a picture is ready. */
int mpeg_prepare_frame_buffers(MpegDecoder *p, int swap_buffers) {
    char *record;
    int ready;
    int field_count;
    char *swap_tmp;
    char *cur_buf;

    record = 0;
    ready = 0;
    field_count = (p->picture_structure == MPEG_FRAME_PICTURE) ? 2 : 4;
    if (p->picture_coding_type == MPEG_PICTURE_B) {
        PP_(0x1C0) = PP_(0x1C4);
        PP_(0x1D0) = PP_(0x1D4);
        PP_(0x1E0) = PP_(0x1E4);
        if (p->i_count + p->p_count >= field_count) {
            p->unk_E8 = 0;
            p->broken_link = 0;
            p->closed_gop = 0;
        }
        if ((p->unk_E8 != 0 || p->broken_link != 0) && p->closed_gop == 0) {
            RDY_(0x1B8) = 0;
            RDY_(0x1C8) = 0;
            RDY_(0x1D8) = 0;
        }
        p->unk_E8 = 0;
        p->broken_link = 0;
        if (p->picture_structure == MPEG_FRAME_PICTURE) {
            if (RDY_(0x1B8) == 1 || p->closed_gop != 0) {
                if (RDY_(0x1BC) == 1) {
                    ready = 1;
                }
            }
        } else {
            if ((RDY_(0x1C8) == 1 && RDY_(0x1D8) == 1) || p->closed_gop != 0) {
                if (RDY_(0x1CC) == 1) {
                    if (RDY_(0x1DC) == 1) {
                        ready = 1;
                    }
                }
            }
        }
    } else {
        if (swap_buffers == 0) {
            swap_tmp = PP_(0x1B8);
            PP_(0x1B8) = PP_(0x1BC);
            PP_(0x1BC) = swap_tmp;
            swap_tmp = PP_(0x1C8);
            PP_(0x1C8) = PP_(0x1CC);
            PP_(0x1CC) = swap_tmp;
            swap_tmp = PP_(0x1D8);
            PP_(0x1D8) = PP_(0x1DC);
            PP_(0x1DC) = swap_tmp;
        }
        PP_(0x1C0) = PP_(0x1BC);
        PP_(0x1D0) = PP_(0x1CC);
        PP_(0x1E0) = PP_(0x1DC);
        if (p->picture_structure == MPEG_FRAME_PICTURE) {
            if (p->picture_coding_type != MPEG_PICTURE_P || RDY_(0x1B8) == 1) {
                ready = 1;
            }
        } else {
            cur_buf = (p->picture_structure == MPEG_TOP_FIELD) ? PP_(0x1E0) : PP_(0x1D0);
            if (p->picture_coding_type != MPEG_PICTURE_P || (swap_buffers != 0 && *(int *)(cur_buf + 0x28) == 1) ||
                (RDY_(0x1C8) == 1 && RDY_(0x1D8) == 1)) {
                ready = 1;
            }
        }
    }
    switch (p->picture_structure) {
    case 3:
        record = PP_(0x1C0);
        break;
    case 1:
        record = PP_(0x1D0);
        break;
    case 2:
        record = PP_(0x1E0);
        break;
    }
    ((MpegRefImage *)record)->status = 0;
    *(long *)(record + 0x18) = p->pts;
    ((MpegRefImage *)record)->picture_coding_type = p->picture_coding_type;
    ((MpegRefImage *)record)->dts = GS_VALUE(p, 262);
    ((MpegRefImage *)record)->picture_structure = p->picture_structure;
    ((MpegRefImage *)record)->progressive_sequence = p->progressive_sequence;
    ((MpegRefImage *)record)->progressive_frame = p->progressive_frame;
    ((MpegRefImage *)record)->top_field_first = p->top_field_first;
    ((MpegRefImage *)record)->repeat_first_field = p->repeat_first_field;
    ((MpegRefImage *)record)->frame_centre_horizontal_offset[0] = p->frame_centre_horizontal_offset[0];
    ((MpegRefImage *)record)->frame_centre_horizontal_offset[1] = p->frame_centre_horizontal_offset[1];
    ((MpegRefImage *)record)->frame_centre_horizontal_offset[2] = p->frame_centre_horizontal_offset[2];
    ((MpegRefImage *)record)->frame_centre_vertical_offset[0] = p->frame_centre_vertical_offset[0];
    ((MpegRefImage *)record)->frame_centre_vertical_offset[1] = p->frame_centre_vertical_offset[1];
    ((MpegRefImage *)record)->frame_centre_vertical_offset[2] = p->frame_centre_vertical_offset[2];
    ((MpegRefImage *)record)->display_horizontal_size = p->display_horizontal_size;
    ((MpegRefImage *)record)->display_vertical_size = p->display_vertical_size;
    return ready;
}

/* rac1-decomp src/core/00125630.c: func_00129948 */
/* Does the request at arg1 fit the heap described by arg0? A sized
   request (+0xE0 non-zero) has to fit both the byte budget at +0xDC and
   the entry budget at +0xE0; an unsized one has to fit width * height
   against +0xE4. On a refusal, format the two figures into the message
   at str_mpeg_buffer_too_small_fmt and report it. Returns whether it fits. */
/* Checks that a picture fits in the decoder memory and reports an error if not. */
int mpeg_check_picture_fits_heap(void *decoder, void *picture) {
    char buf[0x100];
    MpegDecoder *dec = decoder;
    MpegRefImage *pic = picture;
    int budget = dec->out_max_height;
    int fits;

    if (budget != 0) {
        fits = dec->out_max_width >= pic->width &&
             budget >= pic->height;
    } else {
        fits = dec->out_max_size >= pic->mb_width * pic->mb_height;
    }
    if (fits == 0) {
        sprintf(buf, str_mpeg_buffer_too_small_fmt, pic->width,
                        pic->height);
        mpeg_report_error(decoder, buf);
    }
    return fits;
}
