#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

extern int mpeg_get_bits_from_stream(void *arg0, int arg1);

extern int mpeg_skip_system_header();

extern void mpeg_get_bit_from_stream(void *arg0);

extern void mpeg_skip_bit_stream_bytes(void *arg0, int n);

extern char pes_header_skip_bit_counts[];

extern char invalid_pack_header_field_message[];

typedef struct PES_BS {
    unsigned char pad_0[0x18];
    long bit_position;
} PES_BS;

typedef struct PES_HDR {
    long start_code;
    int packet_length;
    int scrambling_control;
    long pts;
    long dts;
    int payload_position;
    int payload_length;
    int start_position;
} PES_HDR;

struct PES_TBL {
    unsigned char v[16];
} __attribute__((packed));

extern void sceIpuInit(void);

/* memset returns its pointer: the unused return moves the first temporary
   after the call from $v0 to $v1. */

extern char mpeg_work_area_too_small_message[];

extern void mpeg_init_counters(void *, void *, int);

extern unsigned int mpeg_alloc_aligned(void *, char *, unsigned int, unsigned int);

extern void mpeg_set_scratchpad_buffers(void *);

extern void sceMpegReset(void *);

extern int mpeg_clear_buffer_flags(void *);

extern void mpeg_copy_counter(void *);

extern void mpeg_stop_ipu_dma(void);

extern void mpeg_stop_dma_rac1(void);

/* rac1-decomp src/core/0012AC80.c: func_0012B250 */
/* Skips the system header of a movie stream. Returns 1. */
int mpeg_skip_system_header(void *stream) {
    mpeg_get_bits_from_stream(stream, 0x38);
    mpeg_get_bits_from_stream(stream, 0x28);
    while (mpeg_peek_top_bits64(stream, 1) == 1) {
        mpeg_get_bits_from_stream(stream, 0x18);
    }
    return 1;
}

/* rac1-decomp src/core/0012AC80.c: func_0012B2C0 */
/* Parse one MPEG-2 PES packet header from the bit stream into hdr (libmpeg _PES_packet).
   Adapted from Lombyte (GPL-3.0) for PAL: src/sdk/library/_PES_packet.c, _PES_packet. */
/* Reads one packet header of a movie stream and records its type, length and timestamps. */
int mpeg_read_pes_packet_header(int mpeg, PES_BS *bs, PES_HDR *hdr) {
    struct PES_TBL skip_bits_table;
    int mpeg_ctx;
    int escr_flag;
    int header_length;         /* PES_header_data_length */
    int header_start;        /* (int)bs->stamp, captured before the header fields */
    long header_end;         /* the same stamp, re-read at the sync point */
    int pts_dts_flags;          /* PTS_DTS_flags */
    int other_flags;          /* 4-bit length, indexes tbl */
    int extension_flag;          /* PES_extension_flag */

    mpeg_ctx = mpeg;
    hdr->start_position = bs->bit_position;
    skip_bits_table = *(struct PES_TBL *)pes_header_skip_bit_counts;
    mpeg_get_bits_from_stream(bs, 0x18);
    /* The stream id is kept in the upper half; a private stream (0xBD) later gets its first four
       payload bytes in the lower half. */
    hdr->start_code = (long)mpeg_get_bits_from_stream(bs, 8) << 0x20;
    hdr->packet_length = mpeg_get_bits_from_stream(bs, 0x10);
    hdr->dts = -1;
    hdr->pts = -1;
    if (hdr->start_code != ((unsigned long)0xBC00 << 0x18) &&
        hdr->start_code != ((unsigned long)0xBE00 << 0x18) &&
        hdr->start_code != ((unsigned long)0xBF00 << 0x18) &&
        hdr->start_code != ((unsigned long)0xF000 << 0x18) &&
        hdr->start_code != ((unsigned long)0xF100 << 0x18) &&
        hdr->start_code != ((unsigned long)0xFF00 << 0x18) &&
        hdr->start_code != ((unsigned long)0xF200 << 0x18) &&
        hdr->start_code != ((unsigned long)0xF800 << 0x18)) {
        mpeg_get_bits_from_stream(bs, 2);
        hdr->scrambling_control = mpeg_get_bits_from_stream(bs, 2);
        mpeg_get_bits_from_stream(bs, 4);
        pts_dts_flags = mpeg_get_bits_from_stream(bs, 2);
        escr_flag = mpeg_get_bits_from_stream(bs, 1);
        other_flags = mpeg_get_bits_from_stream(bs, 4);
        extension_flag = mpeg_get_bits_from_stream(bs, 1);
        header_length = mpeg_get_bits_from_stream(bs, 8);
        header_start = bs->bit_position;
        if (pts_dts_flags & 2) {
            unsigned int time_high, time_middle, time_low;
            mpeg_get_bits_from_stream(bs, 4);
            time_high = mpeg_get_bits_from_stream(bs, 3);
            mpeg_get_bit_from_stream(bs);
            time_middle = mpeg_get_bits_from_stream(bs, 0xF);
            mpeg_get_bit_from_stream(bs);
            time_low = mpeg_get_bits_from_stream(bs, 0xF);
            mpeg_get_bit_from_stream(bs);
            hdr->pts = ((long)((time_high >> 2) & 1) << 0x20) | (long)(unsigned int)(time_high << 30 | time_middle << 15 | time_low);
        }
        if (pts_dts_flags == 3) {
            unsigned int time_high, time_middle, time_low;
            mpeg_get_bits_from_stream(bs, 4);
            time_high = mpeg_get_bits_from_stream(bs, 3);
            mpeg_get_bit_from_stream(bs);
            time_middle = mpeg_get_bits_from_stream(bs, 0xF);
            mpeg_get_bit_from_stream(bs);
            time_low = mpeg_get_bits_from_stream(bs, 0xF);
            mpeg_get_bit_from_stream(bs);
            hdr->dts = ((long)((time_high >> 2) & 1) << 0x20) | (long)(unsigned int)(time_high << 30 | time_middle << 15 | time_low);
        }
        if (escr_flag == 1) {
            mpeg_get_bits_from_stream(bs, 0x30);
        }
        if (other_flags != 0) {
            mpeg_get_bits_from_stream(bs, skip_bits_table.v[other_flags]);
        }
        if (extension_flag == 1) {
            int private_data_flag;
            int pack_header_flag;
            int sequence_counter_flag;
            int buffer_size_flag;
            int extension2_flag;
            private_data_flag = mpeg_get_bits_from_stream(bs, 1);
            pack_header_flag = mpeg_get_bits_from_stream(bs, 1);
            sequence_counter_flag = mpeg_get_bits_from_stream(bs, 1);
            buffer_size_flag = mpeg_get_bits_from_stream(bs, 1);
            mpeg_get_bits_from_stream(bs, 3);
            extension2_flag = mpeg_get_bits_from_stream(bs, 1);
            if (private_data_flag == extension_flag) {
                mpeg_get_bits_from_stream(bs, 0x30);
                mpeg_get_bits_from_stream(bs, 0x30);
                mpeg_get_bits_from_stream(bs, 0x20);
            }
            if (pack_header_flag == extension_flag) {
                mpeg_report_error(mpeg_ctx, invalid_pack_header_field_message);
                return 0;
            }
            if (sequence_counter_flag == extension_flag) {
                mpeg_get_bits_from_stream(bs, 0x10);
            }
            if (buffer_size_flag == extension_flag) {
                mpeg_get_bits_from_stream(bs, 0x10);
            }
            if (extension2_flag == extension_flag) {
                unsigned int i;
                unsigned int n;
                mpeg_get_bit_from_stream(bs);
                n = mpeg_get_bits_from_stream(bs, 7);
                for (i = 0; i < n; i++) {
                    mpeg_get_bits_from_stream(bs, 8);
                }
            }
        }
        header_end = bs->bit_position;
        {
        int delta = header_length - (int)((header_end - header_start) >> 3);
        if (delta != 0) {
            mpeg_skip_bit_stream_bytes(bs, delta);
        }
        }
        {
        int n = hdr->packet_length - header_length;
        int m;
        hdr->payload_length = n - 3;
        hdr->payload_position = bs->bit_position;
        if (hdr->start_code == ((unsigned long)0xBD00 << 0x18)) {
            hdr->start_code |= (unsigned long)(unsigned int)mpeg_get_bits_from_stream(bs, 0x20);
            m = n - 7;
        } else {
            m = n - 3;
        }
        if (m != 0) {
            mpeg_skip_bit_stream_bytes(bs, m);
        }
        }
    } else if (hdr->start_code == ((unsigned long)0xBC00 << 0x18) ||
               hdr->start_code == ((unsigned long)0xBF00 << 0x18) ||
               hdr->start_code == ((unsigned long)0xF000 << 0x18) ||
               hdr->start_code == ((unsigned long)0xF100 << 0x18) ||
               hdr->start_code == ((unsigned long)0xFF00 << 0x18) ||
               hdr->start_code == ((unsigned long)0xF200 << 0x18) ||
               hdr->start_code == ((unsigned long)0xF800 << 0x18)) {
        int n = hdr->packet_length;
        if (hdr->start_code == ((unsigned long)0xBF00 << 0x18)) {
            n -= 4;
            hdr->start_code |= (unsigned long)(unsigned int)mpeg_get_bits_from_stream(bs, 0x20);
        }
        if (n != 0) {
            mpeg_skip_bit_stream_bytes(bs, n);
        }
    } else if (hdr->start_code == ((unsigned long)0xBE00 << 0x18)) {
        if (hdr->packet_length != 0) {
            mpeg_skip_bit_stream_bytes(bs, hdr->packet_length);
        }
    }
    return 1;
}

/* rac1-decomp src/core/0012AC80.c: func_0012B870 */
/*
 * sceMpegInit (libmpeg.a:mpeg.o): one-time IOP/EE SIF hardware bring-up.
 * DIntr presumably queries the DMA/SIF state, gating whether
 * EIntr (a kick) runs; the SIF flag register at 0x1000F590 is set
 * then cleared (bit 0x10000, re-reading 0x1000F520 fresh each time), two
 * DMA channel control registers (0x1000B000/0x1000B400) have bit 0x100
 * masked off, and two more (0x1000B020/0x1000B420) are zeroed before the
 * tail call into sceIpuInit.
 */
/* Starts up the movie player by resetting its DMA channels. */
void sceMpegInit(void) {
    int intr_state = DIntr();

    D_ENABLEW =
        D_ENABLER | 0x10000;
    D3_CHCR &= ~0x100;
    D4_CHCR &= ~0x100;
    D_ENABLEW =
        D_ENABLER & ~0x10000;

    if (intr_state != 0) {
        EIntr();
    }

    D3_QWC = 0;
    D4_QWC = 0;
    sceIpuInit();
}

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s64 unk_10;
    /* 0x18 */ s64 unk_18;
    /* 0x20 */ s64 unk_20;
    /* 0x28 */ s64 unk_28;
    /* 0x30 */ s64 unk_30;
    /* 0x38 */ s64 unk_38;
    /* 0x40 */ s32 decoder;
} SceMpegCreateMpegPtr;

/* rac1-decomp src/core/0012AC80.c: func_0012B918 */
/*
 * sceMpegCreate (libmpeg.a:mpeg.o): clear the caller's work area
 * (memset), align it up to 4 and carve the decoder object out of it. Less
 * than 0x10C0 usable bytes is reported through mpeg_report_error and returns
 * 0. Otherwise: wrapper->0x40 = the object; a heap descriptor at +0x108
 * (mpeg_init_counters) covers the space past 0x10C0; the fields are reset
 * (-1 "unset" sentinels or 0); 0x600 bytes are allocated from that heap
 * (mpeg_alloc_aligned) into +0x44; handler slots +0x1C/+0x24 get the two
 * callback trampolines (mpeg_stop_ipu_dma/mpeg_stop_dma_rac1); mpeg_set_scratchpad_buffers,
 * sceMpegReset (sceMpegReset) and mpeg_clear_buffer_flags run; the three 0x10-byte
 * entries at +0x1B8 get pointers into nine 0x68-byte regions; and
 * mpeg_copy_counter closes the heap. Success falls off the end (retail
 * leaves 0x70003600 in $v0).
 *
 * The trampoline store at +0x24 is written before the allocation so it
 * fills that call's delay slot, and the last four stores are in the
 * order that schedules as retail's.
 */
/* Sets up a movie player in a work area. Returns 0 if the area is too small. */
int sceMpegCreate(void *mpeg, void *workarea, int size) {
    SceMpegCreateMpegPtr *mpeg_ptr = mpeg;
    unsigned int work_addr = (unsigned int)workarea;
    MpegDecoder *decoder;
    MpegWorkArea *heap;
    unsigned int avail_bytes;
    int unset;

    memset(workarea, 0, size);

    decoder = (char *)(((work_addr + 3) >> 2) << 2);
    avail_bytes = (unsigned int)size - ((unsigned int)decoder - work_addr);

    if (avail_bytes < 0x10C0) {
        mpeg_report_error(decoder, mpeg_work_area_too_small_message);
        return 0;
    }

    heap = &decoder->heap;
    mpeg_ptr->decoder = (int)decoder;
    avail_bytes -= 0x10C0;
    mpeg_init_counters(heap, ((char *)decoder + 0x10C0), (int)avail_bytes);
    unset = -1;

    mpeg_ptr->unk_00 = 0;
    mpeg_ptr->unk_04 = 0;
    mpeg_ptr->unk_08 = 0;
    *(long *)(&mpeg_ptr->unk_10) = -1;
    *(long *)(&mpeg_ptr->unk_18) = -1;
    *(long *)(&mpeg_ptr->unk_20) = 0;
    *(long *)(&mpeg_ptr->unk_28) = -1;
    *(long *)(&mpeg_ptr->unk_30) = -1;
    *(long *)(&mpeg_ptr->unk_38) = 0;

    decoder->out_horizontal_offset[0] = 0;
    decoder->out_horizontal_offset[1] = 0;
    decoder->out_horizontal_offset[2] = 0;
    decoder->out_vertical_offset[0] = 0;
    decoder->out_vertical_offset[1] = 0;
    decoder->out_vertical_offset[2] = 0;
    decoder->out_display_width = 0;
    decoder->out_display_height = 0;
    decoder->first_picture_structure = 0;
    decoder->out_addr = 0;
    decoder->out_max_width = 0;
    decoder->out_max_height = 0;
    decoder->out_max_size = 0;
    decoder->unk_E8 = 0;
    decoder->replacement_pts_state = 0;
    decoder->handlers[0].func = 0;
    decoder->handlers[1].func = 0;
    decoder->handlers[4].func = 0;
    decoder->handlers[5].func = 0;
    decoder->handlers[6].func = 0;
    *(long *)((char *)decoder + 0xF0) = -1;
    *(int *)&decoder->handlers[2].func = (int)mpeg_stop_ipu_dma;
    *(int *)&decoder->handlers[3].func = (int)mpeg_stop_dma_rac1;

    *(int *)&decoder->str_callbacks = (int)mpeg_alloc_aligned(decoder, heap, 0x600, 8);

    decoder->str_callback_count = 0;
    decoder->frame_buffers[0] = 0;
    decoder->frame_buffers[1] = 0;
    decoder->frame_buffers[2] = 0;
    decoder->guess_pts = 0;
    decoder->frame_period = 0;
    decoder->last_pts = unset;
    decoder->last_fields = 0;
    decoder->pts_rounding = 0;
    decoder->frame_base = 0;
    decoder->i_max = unset;
    decoder->p_max = unset;
    decoder->b_max = unset;
    *(int *)&decoder->mpeg = (int)mpeg_ptr;
    decoder->csc_output = 1;

    mpeg_set_scratchpad_buffers(decoder);
    sceMpegReset(mpeg_ptr);
    mpeg_clear_buffer_flags(mpeg_ptr);

    decoder->ref_images[0] = decoder->ref_image_store;
    decoder->ref_images[1] = &decoder->ref_image_store[1];
    decoder->ref_images[3] = &decoder->ref_image_store[2];
    decoder->ref_images[4] = &decoder->ref_image_store[3];
    decoder->ref_images[5] = &decoder->ref_image_store[4];
    decoder->ref_images[7] = &decoder->ref_image_store[5];
    decoder->ref_images[8] = &decoder->ref_image_store[6];
    decoder->ref_images[9] = &decoder->ref_image_store[7];
    decoder->ref_images[11] = &decoder->ref_image_store[8];

    mpeg_copy_counter(heap);

    decoder->true_framenum_max = unset;
    decoder->temporal_reference_base = 0;
    *(int *)&decoder->mc_work = 0x70003600;
    decoder->temporal_reference_gop_reset = 0;
}
