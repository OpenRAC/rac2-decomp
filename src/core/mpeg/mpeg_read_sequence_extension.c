#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern void mpeg_set_control_flag(int arg0);

extern void mpeg_report_error(void *, void *);

extern int mpeg_read_bits(void *, int);

extern char unsupported_chroma_format_message[];

extern char unsupported_profile_level_message[];

extern void libc_fflush(void);

extern void mpeg_report_error(void *, void *);

/* rac1-decomp src/core/0012AC80.c: func_0012CA70 */
/*
 * _sequenceExtension (libmpeg.a:init.o): ISO/IEC 13818-2 6.2.2.3
 * sequence_extension(), matching mpeg2decode's gethdr.c almost line for
 * line but reading two combined bitfields with mpeg_read_bits: a 28-bit
 * fetch covers profile_and_level_indication(8) + progressive_sequence(1)
 * + chroma_format(2) + horizontal_size_extension(2) +
 * vertical_size_extension(2) + bit_rate_extension(12) + marker_bit(1); a
 * 16-bit fetch covers vbv_buffer_size_extension(8) + low_delay(1) +
 * frame_rate_extension_n(2) + frame_rate_extension_d(5) (the last three
 * read and dropped). chroma_format must be 1 (4:2:0) and
 * profile_and_level_indication one of three literal bytes (0x48/0x58/
 * 0x44); either failing reports through mpeg_report_error. Ends by folding
 * the extension bits into sequenceHeader's fields exactly as the
 * reference decoder's
 * `horizontal_size = (horizontal_size_extension<<12) | (horizontal_size&0xfff)`
 * et al.
 */
void mpeg_read_sequence_extension(void *decoder) {
    MpegDecoder *bytes = decoder;
    unsigned int bits1, bits2;
    unsigned int chroma_format, h_ext, v_ext, bitrate_ext;
    unsigned int progressive, profile, vbv_ext;

    bytes->is_mpeg2 = 1;
    mpeg_set_control_flag(0);

    bits1 = mpeg_read_bits(bytes, 0x1C);
    bitrate_ext = (bits1 >> 1) & 0xFFF;
    chroma_format = (bits1 >> 17) & 3;
    v_ext = (bits1 >> 13) & 3;
    h_ext = (bits1 >> 15) & 3;

    bytes->chroma_format = chroma_format;
    if (chroma_format != 1) {
        mpeg_report_error(bytes, unsupported_chroma_format_message);
    }

    progressive = (bits1 >> 19) & 1;
    bytes->progressive_sequence = progressive;
    profile = bits1 >> 20;

    bits2 = mpeg_read_bits(bytes, 0x10);
    vbv_ext = bits2 >> 8;

    if (profile != 0x48 && profile != 0x58 && profile != 0x44) {
        mpeg_report_error(bytes, unsupported_profile_level_message);
    }

    bytes->horizontal_size = (h_ext << 12) | (bytes->horizontal_size & 0xFFF);
    bytes->vertical_size = (v_ext << 12) | (bytes->vertical_size & 0xFFF);
    bytes->bit_rate += bitrate_ext << 18;
    bytes->vbv_buffer_size += vbv_ext << 10;
}

/* rac1-decomp src/core/0012AC80.c: func_0012CBA0 */
/*
 * MPEG-2 sequence_display_extension(): video_format (3 bits), then
 * colour_description (1) and, when set, colour_primaries,
 * transfer_characteristics and matrix_coefficients (8 each; the last is
 * kept at +0x144); display_horizontal_size (14) to +0x148, a marker
 * bit, display_vertical_size (14) to +0x14C.
 *
 * Plain C, exact under 2.9-ee. (Under 2.95.3 it needed the marker bit's
 * read to go through a void view of the reader, `_nextBit_v`: as a
 * value call it reset $v0's readers and the +0x148 store lost the
 * scheduler tie to the next call's argument setup, 8/140.)
 */
void mpeg_read_sequence_display_ext(void *decoder) {
    MpegDecoder *bytes = decoder;

    mpeg_read_bits(bytes, 3);
    if (mpeg_read_bits(bytes, 1) != 0) {
        mpeg_read_bits(bytes, 8);
        mpeg_read_bits(bytes, 8);
        bytes->matrix_coefficients = mpeg_read_bits(bytes, 8);
    }
    bytes->display_horizontal_size = mpeg_read_bits(bytes, 0xE);
    mpeg_read_bits(bytes, 1);
    bytes->display_vertical_size = mpeg_read_bits(bytes, 0xE);
}

/* rac1-decomp src/core/00113A70.c: func_00113AC8 */
/* Retail is a bare tail jump: Sony's 2.9-ee, which builds this SDK object,
   emits it for a void function that ends in a call. */
/* Hands the object on to a handler together with a fixed callback. */
void mpeg_call_handler_with_callback(void *mpeg) {
    mpeg_report_error(mpeg, libc_fflush);
}
extern void mpeg_report_error_fixed_a(void *arg0);
extern char g_str_mpeg_error_a[];

/* Reports a fixed video error message. */
void mpeg_report_error_fixed_a(void *decoder) {
    mpeg_report_error(decoder, g_str_mpeg_error_a);
}

extern void mpeg_report_error_fixed_b(void *arg0);
extern char g_str_mpeg_error_b[];

/* Reports a fixed video error message. */
void mpeg_report_error_fixed_b(void *decoder) {
    mpeg_report_error(decoder, g_str_mpeg_error_b);
}

extern void mpeg_report_error_fixed_c(void *arg0);
extern char g_str_mpeg_error_c[];

/* Reports a fixed video error message. */
void mpeg_report_error_fixed_c(void *decoder) {
    mpeg_report_error(decoder, g_str_mpeg_error_c);
}


/* Its entry is four bytes into the catalogued row, after one word of 0xCDCDCDCD fill. */
extern void sceIpuStopDMA(void *arg0);

/* Stops the picture DMA for this decoder and saves its state. */
void mpeg_stop_dma(sceMpeg *mpeg) {
    sceIpuStopDMA(&mpeg->sys->ipu_dma_state);
}
