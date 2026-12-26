#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern int r1_func_0012AAA8(void *, int);

extern int r1_func_0012AB60(void *arg0, int arg1);

extern int mpeg_skip_system_header();

extern void r1_func_0012C468_a(void *, void *) __asm__("func_00130288");

extern void r1_func_0012ABB0(void *arg0);

extern void r1_func_0012ABF8(void *arg0, int n);

extern char r1_D_00153AC8[];

extern char r1_D_00153AD8[];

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

extern void mpeg_report_error(void *, void *);

extern int r1_func_0011D960(void);

extern void r1_func_0011D9A8(void);

extern void r1_func_0012D068(void);

extern void r1_func_001153FC(void *, int, int);

/* memset returns its pointer: the unused return moves the first temporary
   after the call from $v0 to $v1. */
extern void *r1_func_001153FC_p(void *, int, unsigned int) __asm__("r1_func_001153FC");

extern char r1_D_00153B10[];

extern void mpeg_init_counters(void *, int, int);

extern unsigned int mpeg_alloc_aligned(void *, char *, unsigned int, unsigned int);

extern void mpeg_set_scratchpad_buffers(void *);

extern void sceMpegReset(void *);

extern int mpeg_clear_buffer_flags(void *);

extern void mpeg_copy_counter(void *);

extern void r1_func_0012CC70(void);

extern void r1_func_0012CC80(void);

/* rac1-decomp src/core/0012AC80.c: func_0012B250 */
/* Skips the system header of a movie stream. Returns 1. */
int mpeg_skip_system_header(void *stream) {
    r1_func_0012AB60(stream, 0x38);
    r1_func_0012AB60(stream, 0x28);
    while (r1_func_0012AAA8(stream, 1) == 1) {
        r1_func_0012AB60(stream, 0x18);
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
    hdr->start_position = (int)bs->bit_position;
    skip_bits_table = *(struct PES_TBL *)r1_D_00153AC8;
    r1_func_0012AB60(bs, 0x18);
    /* The stream id is kept in the upper half; a private stream (0xBD) later gets its first four
       payload bytes in the lower half. */
    hdr->start_code = (long)r1_func_0012AB60(bs, 8) << 0x20;
    hdr->packet_length = r1_func_0012AB60(bs, 0x10);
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
        r1_func_0012AB60(bs, 2);
        hdr->scrambling_control = r1_func_0012AB60(bs, 2);
        r1_func_0012AB60(bs, 4);
        pts_dts_flags = r1_func_0012AB60(bs, 2);
        escr_flag = r1_func_0012AB60(bs, 1);
        other_flags = r1_func_0012AB60(bs, 4);
        extension_flag = r1_func_0012AB60(bs, 1);
        header_length = r1_func_0012AB60(bs, 8);
        header_start = bs->bit_position;
        if (pts_dts_flags & 2) {
            unsigned int time_high, time_middle, time_low;
            r1_func_0012AB60(bs, 4);
            time_high = r1_func_0012AB60(bs, 3);
            r1_func_0012ABB0(bs);
            time_middle = r1_func_0012AB60(bs, 0xF);
            r1_func_0012ABB0(bs);
            time_low = r1_func_0012AB60(bs, 0xF);
            r1_func_0012ABB0(bs);
            hdr->pts = ((long)((time_high >> 2) & 1) << 0x20) | (long)(unsigned int)(time_high << 30 | time_middle << 15 | time_low);
        }
        if (pts_dts_flags == 3) {
            unsigned int time_high, time_middle, time_low;
            r1_func_0012AB60(bs, 4);
            time_high = r1_func_0012AB60(bs, 3);
            r1_func_0012ABB0(bs);
            time_middle = r1_func_0012AB60(bs, 0xF);
            r1_func_0012ABB0(bs);
            time_low = r1_func_0012AB60(bs, 0xF);
            r1_func_0012ABB0(bs);
            hdr->dts = ((long)((time_high >> 2) & 1) << 0x20) | (long)(unsigned int)(time_high << 30 | time_middle << 15 | time_low);
        }
        if (escr_flag == 1) {
            r1_func_0012AB60(bs, 0x30);
        }
        if (other_flags != 0) {
            r1_func_0012AB60(bs, skip_bits_table.v[other_flags]);
        }
        if (extension_flag == 1) {
            int private_data_flag;
            int pack_header_flag;
            int sequence_counter_flag;
            int buffer_size_flag;
            int extension2_flag;
            private_data_flag = r1_func_0012AB60(bs, 1);
            pack_header_flag = r1_func_0012AB60(bs, 1);
            sequence_counter_flag = r1_func_0012AB60(bs, 1);
            buffer_size_flag = r1_func_0012AB60(bs, 1);
            r1_func_0012AB60(bs, 3);
            extension2_flag = r1_func_0012AB60(bs, 1);
            if (private_data_flag == extension_flag) {
                r1_func_0012AB60(bs, 0x30);
                r1_func_0012AB60(bs, 0x30);
                r1_func_0012AB60(bs, 0x20);
            }
            if (pack_header_flag == extension_flag) {
                r1_func_0012C468_a(mpeg_ctx, r1_D_00153AD8);
                return 0;
            }
            if (sequence_counter_flag == extension_flag) {
                r1_func_0012AB60(bs, 0x10);
            }
            if (buffer_size_flag == extension_flag) {
                r1_func_0012AB60(bs, 0x10);
            }
            if (extension2_flag == extension_flag) {
                unsigned int i;
                unsigned int n;
                r1_func_0012ABB0(bs);
                n = r1_func_0012AB60(bs, 7);
                for (i = 0; i < n; i++) {
                    r1_func_0012AB60(bs, 8);
                }
            }
        }
        header_end = bs->bit_position;
        {
        int delta = header_length - (int)((header_end - header_start) >> 3);
        if (delta != 0) {
            r1_func_0012ABF8(bs, delta);
        }
        }
        {
        int n = hdr->packet_length - header_length;
        int m;
        hdr->payload_length = n - 3;
        hdr->payload_position = (int)bs->bit_position;
        if (hdr->start_code == ((unsigned long)0xBD00 << 0x18)) {
            hdr->start_code |= (unsigned long)(unsigned int)r1_func_0012AB60(bs, 0x20);
            m = n - 7;
        } else {
            m = n - 3;
        }
        if (m != 0) {
            r1_func_0012ABF8(bs, m);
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
            hdr->start_code |= (unsigned long)(unsigned int)r1_func_0012AB60(bs, 0x20);
        }
        if (n != 0) {
            r1_func_0012ABF8(bs, n);
        }
    } else if (hdr->start_code == ((unsigned long)0xBE00 << 0x18)) {
        if (hdr->packet_length != 0) {
            r1_func_0012ABF8(bs, hdr->packet_length);
        }
    }
    return 1;
}

/* rac1-decomp src/core/0012AC80.c: func_0012B870 */
/*
 * sceMpegInit (libmpeg.a:mpeg.o): one-time IOP/EE SIF hardware bring-up.
 * r1_func_0011D960 presumably queries the DMA/SIF state, gating whether
 * r1_func_0011D9A8 (a kick) runs; the SIF flag register at 0x1000F590 is set
 * then cleared (bit 0x10000, re-reading 0x1000F520 fresh each time), two
 * DMA channel control registers (0x1000B000/0x1000B400) have bit 0x100
 * masked off, and two more (0x1000B020/0x1000B420) are zeroed before the
 * tail call into r1_func_0012D068.
 */
/* Starts up the movie player by resetting its DMA channels. */
void sceMpegInit(void) {
    int intr_state = r1_func_0011D960();

    D_ENABLEW =
        D_ENABLER | 0x10000;
    D3_CHCR &= ~0x100;
    D4_CHCR &= ~0x100;
    D_ENABLEW =
        D_ENABLER & ~0x10000;

    if (intr_state != 0) {
        r1_func_0011D9A8();
    }

    D3_QWC = 0;
    D4_QWC = 0;
    r1_func_0012D068();
}

/* rac1-decomp src/core/0012AC80.c: func_0012B918 */
/*
 * sceMpegCreate (libmpeg.a:mpeg.o): clear the caller's work area
 * (memset), align it up to 4 and carve the decoder object out of it. Less
 * than 0x10C0 usable bytes is reported through func_00130288 and returns
 * 0. Otherwise: wrapper->0x40 = the object; a heap descriptor at +0x108
 * (func_0012FB48) covers the space past 0x10C0; the fields are reset
 * (-1 "unset" sentinels or 0); 0x600 bytes are allocated from that heap
 * (func_0012FB80) into +0x44; handler slots +0x1C/+0x24 get the two
 * callback trampolines (r1_func_0012CC70/r1_func_0012CC80); func_00130118,
 * sceMpegReset (func_0012F9C8) and func_0012FA18 run; the three 0x10-byte
 * entries at +0x1B8 get pointers into nine 0x68-byte regions; and
 * func_0012FB60 closes the heap. Success falls off the end (retail
 * leaves 0x70003600 in $v0).
 *
 * The trampoline store at +0x24 is written before the allocation so it
 * fills that call's delay slot, and the last four stores are in the
 * order that schedules as retail's.
 */
/* Sets up a movie player in a work area. Returns 0 if the area is too small. */
int sceMpegCreate(void *mpeg, void *workarea, int size) {
    char *mpeg_ptr = (char *)mpeg;
    unsigned int work_addr = (unsigned int)workarea;
    MpegDecoder *decoder;
    char *heap;
    unsigned int avail_bytes;
    int unset;

    r1_func_001153FC_p(workarea, 0, size);

    decoder = (char *)(((work_addr + 3) >> 2) << 2);
    avail_bytes = (unsigned int)size - ((unsigned int)decoder - work_addr);

    if (avail_bytes < 0x10C0) {
        mpeg_report_error(decoder, r1_D_00153B10);
        return 0;
    }

    heap = &decoder->heap;
    *(int *)(mpeg_ptr + 0x40) = (int)decoder;
    avail_bytes -= 0x10C0;
    mpeg_init_counters(heap, (int)((char *)decoder + 0x10C0), (int)avail_bytes);
    unset = -1;

    *(int *)(mpeg_ptr + 0x0) = 0;
    *(int *)(mpeg_ptr + 0x4) = 0;
    *(int *)(mpeg_ptr + 0x8) = 0;
    *(long *)(mpeg_ptr + 0x10) = -1;
    *(long *)(mpeg_ptr + 0x18) = -1;
    *(long *)(mpeg_ptr + 0x20) = 0;
    *(long *)(mpeg_ptr + 0x28) = -1;
    *(long *)(mpeg_ptr + 0x30) = -1;
    *(long *)(mpeg_ptr + 0x38) = 0;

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
    *(int *)&decoder->handlers[0].func = 0;
    *(int *)&decoder->handlers[1].func = 0;
    *(int *)&decoder->handlers[4].func = 0;
    *(int *)&decoder->handlers[5].func = 0;
    *(int *)&decoder->handlers[6].func = 0;
    *(long *)((char *)decoder + 0xF0) = -1;
    *(int *)&decoder->handlers[2].func = (int)r1_func_0012CC70;
    *(int *)&decoder->handlers[3].func = (int)r1_func_0012CC80;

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

    *(int *)&decoder->ref_images[0] = (int)decoder->ref_image_store;
    *(int *)&decoder->ref_images[1] = (int)&decoder->ref_image_store[1];
    *(int *)&decoder->ref_images[3] = (int)&decoder->ref_image_store[2];
    *(int *)&decoder->ref_images[4] = (int)&decoder->ref_image_store[3];
    *(int *)&decoder->ref_images[5] = (int)&decoder->ref_image_store[4];
    *(int *)&decoder->ref_images[7] = (int)&decoder->ref_image_store[5];
    *(int *)&decoder->ref_images[8] = (int)&decoder->ref_image_store[6];
    *(int *)&decoder->ref_images[9] = (int)&decoder->ref_image_store[7];
    *(int *)&decoder->ref_images[11] = (int)&decoder->ref_image_store[8];

    mpeg_copy_counter(heap);

    decoder->true_framenum_max = unset;
    decoder->temporal_reference_base = 0;
    *(int *)&decoder->mc_work = 0x70003600;
    decoder->temporal_reference_gop_reset = 0;
}
