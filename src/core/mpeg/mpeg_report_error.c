#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern void mpeg_report_error(void *, void *);

extern void mpeg_print_error(void *);

extern void mpeg_restore_counter(void *);
extern unsigned int mpeg_alloc_aligned(void *, void *, unsigned int, unsigned int);
/* Fills in nine DMA addresses that point at the three picture buffers and their halves. */
extern void mpeg_fill_buffer_addresses(unsigned int *, unsigned int *, unsigned int *, unsigned int *,
                          unsigned int *, unsigned int *, unsigned int *, unsigned int *,
                          unsigned int *, int, int, int, int, int);

/* rac1-decomp src/core/0012AC80.bufferC: func_0012C468 */
/* Reports bufferA video error through the registered callback, or prints it if there is none. */
void mpeg_report_error(void *mpeg, void *message) {
    MpegDecoder *bytes = mpeg;
    void *callback_owner = bytes->mpeg;
    /* the mpeg null test is retail's, after it has already dereferenced
       mpeg -- one of the "dead-looking guards" that must be written out */
    if (callback_owner != 0 && mpeg != 0 && (int)bytes->handlers[0].func != 0) {
        int event[4];
        event[0] = 0;
        event[1] = (int)message;
        mpeg_dispatch_callback(callback_owner, event);
    } else {
        mpeg_print_error(message);
    }
}

/* rac1-decomp src/core/0012AC80.c: func_0012C4C0 */
/* Store the two sizes and their 16-pixel macroblock counts. (An old note
   here recorded 4/32 with the 0x4/0x8 stores swapped; the function is
   exact under both compilers now.) */
/* Stores a picture width and height and the same sizes counted in 16-pixel blocks. */
int mpeg_set_picture_size(void *size_info, int width, int height) {
    MpegDecoder *bytes = size_info;
    bytes->held_pictures = width;
    bytes->started = height;
    *(int *)&bytes->handlers[0].func = width >> 4;
    *(int *)&bytes->handlers[0].data = height >> 4;
    return 1;
}

extern void r1_func_0012C468();

extern void r1_func_0012C990();

extern char r1_D_00153BE8[];

extern void r1_func_0012C608(void *);

extern void r1_func_0012C990(void *, int, int);

extern int r1_func_00128A58(void *, int);

extern void r1_func_00128E68(void *);

extern void r1_func_00128560(void *, unsigned int);

extern char r1_D_001330C0[];

extern void r1_func_0012C468(void *, void *);

extern void r1_func_0012C468(void *, void *);

extern void r1_func_00128590(void *);

extern char r1_D_00133100[];

/* rac1-decomp src/core/0012AC80.c: func_0012C4E0 */
/*
 * _sequenceHeader (libmpeg.a:init.o): ISO/IEC 13818-2 6.2.2.1
 * sequence_header(), hardware-VLC variant matching mpeg2decode's
 * gethdr.c almost line for line but reading combined bitfields in one
 * Get_Bits (r1_func_00128A58) call each: a 32-bit fetch for
 * horizontal_size/vertical_size/aspect_ratio_information/frame_rate_code
 * (only the two sizes are kept, at +0x124/+0x128; a vertical_size
 * reading >= 0xAF1 is reported through r1_func_0012C468) and a 30-bit fetch
 * for bit_rate_value/marker_bit/vbv_buffer_size/constrained_parameters_
 * flag (bit_rate_value kept at +0x134, vbv_buffer_size at +0x138).
 * load_intra/non_intra_quantizer_matrix (+0x840/+0x844) gate the IPU
 * matrix load (r1_func_00128590/r1_func_00128560) or, when clear, _setDefaultQM
 * (r1_func_0012C990) with the reference decoder's default table. Ends with
 * extensionAndUserData (r1_func_00128E68) and a tail call into _initSeq
 * (r1_func_0012C608) with the object read back from +0x858.
 */
/* Reads the video sequence header: picture size, bit rate and quantizer tables. */
void mpeg_read_sequence_header(void *decoder) {
    MpegDecoder *bytes = decoder;
    unsigned int bits;
    int height;
    unsigned int has_matrix;

    bytes->first_picture_structure = 0;

    bits = r1_func_00128A58(bytes, 0x20);
    bytes->horizontal_size = bits >> 20;
    height = (bits >> 8) & 0xFFF;
    bytes->vertical_size = height;
    if (height >= 0xAF1) {
        r1_func_0012C468(bytes, r1_D_00153BE8);
    }

    bits = r1_func_00128A58(bytes, 0x1E);
    bytes->bit_rate = bits >> 12;
    bytes->vbv_buffer_size = (bits >> 1) & 0x3FF;

    has_matrix = r1_func_00128A58(bytes, 1);
    bytes->load_intra_quantiser_matrix = has_matrix;
    if (has_matrix != 0) {
        r1_func_00128590(bytes);
        r1_func_00128560(bytes, 0x50000000);
        r1_func_00128590(bytes);
    } else {
        r1_func_0012C990(bytes, 0x50000000, (int)r1_D_001330C0);
    }

    has_matrix = r1_func_00128A58(bytes, 1);
    bytes->load_non_intra_quantiser_matrix = has_matrix;
    if (has_matrix != 0) {
        r1_func_00128590(bytes);
        r1_func_00128560(bytes, 0x58000000);
        r1_func_00128590(bytes);
    } else {
        r1_func_0012C990(bytes, 0x58000000, (int)r1_D_00133100);
    }

    r1_func_00128E68(bytes);
    r1_func_0012C608(bytes->mpeg);
}

/* rac1-decomp src/core/0012AC80.c: mpeg_init_seq (func_0012C608) */
/* Works out the picture size in blocks and sets up the picture buffers when the size changes. */
void mpeg_init_seq(sceMpeg *mpeg) {
    int *picture_size = (int *)mpeg;
    MpegDecoder *decoder = mpeg->sys;
    int is_mpeg2 = decoder->is_mpeg2;
    int mb_height, width_pixels, height_pixels;
    unsigned int buffer_size, row_size;
    unsigned int *desc0, *desc1, *desc2, *desc3, *desc4, *desc5, *desc6, *desc7, *desc8;

    if (is_mpeg2 == 0) {
        decoder->picture_structure = 3;
        decoder->progressive_sequence = 1;
        decoder->chroma_format = 1;
        decoder->progressive_frame = 1;
        decoder->frame_pred_frame_dct = 1;
        decoder->matrix_coefficients = 5;
    }
    decoder->mb_width = (*(int *)((char *)decoder + 0x124) + 0xF) >> 4;
    if (is_mpeg2 != 0 && decoder->progressive_sequence == 0)
        mb_height = ((decoder->vertical_size + 0x1F) >> 5) << 1;
    else
        mb_height = (decoder->vertical_size + 0xF) >> 4;
    decoder->mb_height = mb_height;
    height_pixels = mb_height << 4;
    width_pixels = decoder->mb_width << 4;
    {
    unsigned int *out_desc;
    if (width_pixels != picture_size[0]) {
        out_desc = (unsigned int *)&decoder->ref_image_store[8];
    } else {
        if (height_pixels == picture_size[1])
            return;
        out_desc = (unsigned int *)&decoder->ref_image_store[8];
    }
    picture_size[0] = width_pixels;
    picture_size[1] = height_pixels;
    if ((width_pixels & 0xF) && (width_pixels & 0xE))
        out_desc = desc8;
    desc8 = out_desc;
    row_size = height_pixels * 0x180;
    desc0 = (unsigned int *)decoder->ref_image_store;
    desc1 = (unsigned int *)&decoder->ref_image_store[1];
    desc2 = (unsigned int *)&decoder->ref_image_store[2];
    desc3 = (unsigned int *)&decoder->ref_image_store[3];
    desc4 = (unsigned int *)&decoder->ref_image_store[4];
    desc5 = (unsigned int *)&decoder->ref_image_store[5];
    desc6 = (unsigned int *)&decoder->ref_image_store[6];
    desc7 = (unsigned int *)&decoder->ref_image_store[7];
    buffer_size = (width_pixels * row_size) >> 8;
    mpeg_restore_counter(&decoder->heap);
    decoder->frame_buffers[0] = mpeg_alloc_aligned(decoder, &decoder->heap, buffer_size, 0x40);
    decoder->frame_buffers[1] = mpeg_alloc_aligned(decoder, &decoder->heap, buffer_size, 0x40);
    decoder->frame_buffers[2] = mpeg_alloc_aligned(decoder, &decoder->heap, buffer_size, 0x40);
    mpeg_fill_buffer_addresses(desc0, desc1, desc2,
                  desc3, desc4, desc5,
                  desc6, desc7, desc8,
                  decoder->frame_buffers[0], decoder->frame_buffers[1], decoder->frame_buffers[2], width_pixels, height_pixels);
    mpeg_set_picture_size(desc0, width_pixels, height_pixels);
    mpeg_set_picture_size(desc1, width_pixels, height_pixels);
    mpeg_set_picture_size(desc2, width_pixels, height_pixels);
    mpeg_set_picture_size(desc3, width_pixels, height_pixels >> 1);
    mpeg_set_picture_size(desc4, width_pixels, height_pixels >> 1);
    mpeg_set_picture_size(desc5, width_pixels, height_pixels >> 1);
    mpeg_set_picture_size(desc6, width_pixels, height_pixels >> 1);
    mpeg_set_picture_size(desc7, width_pixels, height_pixels >> 1);
    mpeg_set_picture_size(desc8, width_pixels, height_pixels >> 1);
    }
}



/* rac1-decomp src/core/0012AC80.c: func_001306D0 */
void mpeg_fill_buffer_addresses(unsigned int *frame0, unsigned int *frame1, unsigned int *frame2, unsigned int *top0,
                   unsigned int *top1, unsigned int *top2, unsigned int *bottom0, unsigned int *bottom1,
                   unsigned int *bottom2, int buffer0, int buffer1, int buffer2, int width, int height) {
    /* Outputs nine uncached addresses: the start of each of the three picture buffers, then the
       start and the halfway point of each one (probably its two fields). */
    unsigned int uncached0 = (buffer0 & 0xFFFFFFF) | 0x20000000;
    unsigned int uncached1 = (buffer1 & 0xFFFFFFF) | 0x20000000;
    unsigned int uncached2 = (buffer2 & 0xFFFFFFF) | 0x20000000;
    int size_units = (width * height) / 512;
    int half0, half1, half2;
    half0 = size_units * 384; half0 += buffer0;
    half1 = size_units * 384; half1 += buffer1;
    half2 = size_units * 384; half2 += buffer2;
    *frame0 = uncached0; *frame1 = uncached1; *frame2 = uncached2; *top0 = uncached0; *top1 = uncached1; *top2 = uncached2;
    *bottom0 = (half0 & 0xFFFFFFF) | 0x20000000;
    *bottom1 = (half1 & 0xFFFFFFF) | 0x20000000;
    *bottom2 = (half2 & 0xFFFFFFF) | 0x20000000;
}

extern int r1_func_0011D960(void);
extern void r1_func_0011D9A8(void);
extern void r1_func_00128590(void *);
extern void r1_func_00128560(void *, unsigned int);
extern void mpeg_load_default_quant_matrix(void *, int, int);

/* rac1-decomp src/core/0012AC80.c: func_001307B0 */
/* _setDefaultQM: tell the callback (type 2) that the default quantiser
   matrix load starts, then with the IPU idle and reset, DMA the matrix
   at addr to IPU_TO (tag 4 qwords, chcr 0x101) with interrupts held
   off, send command cmd and wait, and report type 3. Adapted from
   Lombyte's project (GPL-3.0) for PAL. */
void mpeg_load_default_quant_matrix(void *decoder, int ipu_command, int matrix_address) {
    char *bytes = decoder;
    int event[8];
    int interrupts_were_on;

    event[0] = 2;
    r1_func_0012BC78(*(void **)(bytes + 0x858), event);
    r1_func_00128590(bytes);
    IPU_CMD = 0;
    r1_func_00128590(bytes);
    interrupts_were_on = r1_func_0011D960();
    D4_MADR = matrix_address & 0x0FFFFFFF;
    D4_QWC = 4;
    D4_CHCR = 0x101;
    if (interrupts_were_on != 0) {
        r1_func_0011D9A8();
    }
    r1_func_00128560(bytes, ipu_command);
    r1_func_00128590(bytes);
    event[0] = 3;
    r1_func_0012BC78(*(void **)(bytes + 0x858), event);
}
