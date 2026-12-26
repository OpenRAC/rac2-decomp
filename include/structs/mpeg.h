#ifndef STRUCTS_MPEG_H
#define STRUCTS_MPEG_H

/* The MPEG decoder of libmpeg (the movies). sceMpeg is the public part; the names of its fields come from the public
   libmpeg headers. MpegDecoder is the private part behind sceMpeg.sys. */

#include "common.h"

/* The callbacks of sce_mpeg_add_callback. */
enum MpegCallbackType {
    MPEG_CB_ERROR = 0,
    MPEG_CB_NODATA = 1,
    MPEG_CB_STOP_DMA = 2,
    MPEG_CB_RESTART_DMA = 3,
    MPEG_CB_BACKGROUND = 4,
    MPEG_CB_TIME_STAMP = 5, /* asks for the PTS and DTS of a picture */
    MPEG_CB_STREAM = 6 /* a packet, for a callback of sce_mpeg_add_str_callback */
};

/* The data handed to the callbacks: the first word is the enum MpegCallbackType. */
typedef struct sceMpegCbData {
    s32 type; /* 0x00 */
    u8 *header; /* 0x04 */
    u8 *data; /* 0x08 */
    u32 len; /* 0x0C */
    s64 pts; /* 0x10 */
    s64 dts; /* 0x18 */
} sceMpegCbData;

typedef int (*MpegCallback)(void *mpeg, void *cb_data, void *data);

typedef struct MpegHandler {
    MpegCallback func; /* 0x00 */
    void *data; /* 0x04 */
} MpegHandler;

/* A callback for the packets of one stream (sceMpeg_add_str_callback). */
typedef struct MpegStrCallback {
    u64 key; /* 0x00: mpeg_type2id */
    u64 mask; /* 0x08: which bits of the key the stream has */
    MpegCallback func; /* 0x10 */
    void *data; /* 0x14 */
} MpegStrCallback; /* 0x18 */
#define MPEG_STR_CALLBACKS 64
/* The key of a callback for every private_stream_1 packet: sce_mpeg_demux_pss_ring_buffer sends them the packets no
   other callback takes. */
#define MPEG_KEY_ALL_PRIVATE_1 0xBDFF000000

typedef struct sceMpeg {
    s32 width;
    s32 height;
    s32 frameCount;
    u8 pad_C[4];
    s64 pts;
    s64 dts;
    u64 flags;
    s64 pts2nd;
    s64 dts2nd;
    u64 flags2nd;
    struct MpegDecoder *sys; /* private decoder state */
} sceMpeg;
typedef struct MpegRefImage {
    u8 *data; /* picture base; _getRef0 adds macroblock index * 0x180 */
    s32 width;
    s32 height;
    s32 mb_width; /* 0x0C: in macroblocks */
    s32 mb_height; /* 0x10: in macroblocks; macroblock (x, y) is number x * mb_height + y */
    u8 pad_14[4];
    s64 pts; /* 0x18 */
    s64 dts; /* 0x20 */
    s32 status; /* 0x28: 1: decoded without an error; only such a picture is shown */
    s32 picture_coding_type; /* 0x2C */
    s32 picture_structure;   /* 0x30 */
    s32 progressive_sequence; /* 0x34 */
    s32 progressive_frame;   /* 0x38 */
    s32 top_field_first;     /* 0x3C */
    s32 repeat_first_field;  /* 0x40 */
    s32 frame_centre_horizontal_offset[3]; /* 0x44 */
    s32 frame_centre_vertical_offset[3];   /* 0x50 */
    s32 display_horizontal_size;           /* 0x5C */
    s32 display_vertical_size;             /* 0x60 */
} MpegRefImage;
/* A bump allocator over the work area given to sce_mpeg_create. */
typedef struct MpegWorkArea {
    u32 base; /* 0x00 */
    u32 size; /* 0x04 */
    u32 used; /* 0x08: the next free byte */
    u32 mark; /* 0x0C: mpeg_work_area_reset_to_mark goes back to it */
} MpegWorkArea;

/* Start codes (ISO/IEC 13818-1 and -2) */
#define MPEG_PACK_START_CODE 0x1BA
#define MPEG_SYSTEM_HEADER_START_CODE 0x1BB
#define MPEG_END_CODE 0x1B9
#define MPEG_PICTURE_START_CODE 0x100
#define MPEG_USER_DATA_START_CODE 0x1B2
#define MPEG_SEQUENCE_HEADER_CODE 0x1B3
#define MPEG_EXTENSION_START_CODE 0x1B5
#define MPEG_SEQUENCE_END_CODE 0x1B7
#define MPEG_GROUP_START_CODE 0x1B8

/* What the IPU gives for macroblock_address_increment, apart from the numbers 1 to 33 */
#define MPEG_MBA_NO_CODE 0
#define MPEG_MBA_STUFFING 34 /* only in MPEG-1: counts for nothing */
#define MPEG_MBA_ESCAPE 35 /* 33 more, and another code follows */

/* sceIpuSync */
enum IpuSyncMode { IPU_SYNC_WAITS = 0, IPU_SYNC_ASKS = 1 };

/* IPU commands that load a quantiser matrix */
#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000

/* MpegDecoder.picture_structure */
#define MPEG_TOP_FIELD 1
#define MPEG_BOTTOM_FIELD 2
#define MPEG_FRAME_PICTURE 3

/* MpegDecoder.picture_coding_type */
#define MPEG_PICTURE_NONE 0 /* mpeg_next_header: the end of the sequence */
#define MPEG_PICTURE_I 1
#define MPEG_PICTURE_P 2
#define MPEG_PICTURE_B 3
#define MPEG_PICTURE_D 4 /* only in MPEG-1 */

/* The bits of the type of a macroblock */
#define MPEG_MB_INTRA 0x1
#define MPEG_MB_PATTERN 0x2 /* it has blocks of its own (coded_block_pattern) */
#define MPEG_MB_BACKWARD 0x4 /* from the picture after it */
#define MPEG_MB_FORWARD 0x8 /* from the picture before it */
#define MPEG_MB_QUANT 0x10 /* a new quantiser_scale_code comes */

/* The bytes of the work area that sce_mpeg_create keeps for the decoder. */
#define MPEG_DECODER_SIZE 4288

typedef void (*MpegMcFunc)(void *);
typedef struct MpegMcFetch {
    u8 *addr;
    s32 x;
    s32 n0;
    s32 n1;
    s32 step;
    u8 *p0;
    u8 *p1;
} MpegMcFetch;
typedef struct MpegMbBuffer {
    u32 spr_base; /* SPR 0x70000000 or 0x70001B00; fetch n at + n * 0x600 */
    u32 ipu_out; /* spr_base + 0x1800; 0x300 bytes received from the IPU (_decMB0) */
    u8 *luma_ref[4]; /* reference picture luma source per fetch */
    u8 *chroma_ref[4]; /* reference picture chroma source per fetch */
    MpegMcFunc luma_func[4]; /* from mpeg_luma_mc_functions, one for each fetch */
    MpegMcFunc chroma_func[4]; /* from mpeg_chroma_mc_functions */
    struct MpegMcFetch luma[4];
    struct MpegMcFetch chroma[4];
    s32 dest; /* 0x128: where the macroblock goes in the picture */
    s32 fetch_count; /* queued fetches; loop count in _doMC */
    s32 intra; /* 0x130: no prediction: the IPU output is the macroblock */
    s32 unk_134; /* 0x134: 1: the last macroblock came right after the one before and has mbType & 2; only written */
    s32 predicted; /* 0x138: the fetches are to run */
    s32 skipped; /* 0x13C: no coefficients (skipped, or no block coded): the prediction alone */
} MpegMbBuffer;
typedef struct MpegDecoder {
    s32 is_end; /* 0x00: the stream is over (sceMpeg_is_end) */
    s32 held_pictures; /* 0x04: +1 for each picture, 0 again at a reset and after the last one is shown. Not 0: there
                          is an older picture, which _outputFrame shows */
    s32 started; /* 0x08: since sce_mpeg_reset: 1: a picture was decoded, 2: one was shown */
    MpegHandler handlers[7]; /* 0x0C: by enum MpegCallbackType */
    struct MpegStrCallback *str_callbacks; /* 0x44: MPEG_STR_CALLBACKS of them (sceMpeg_add_str_callback) */
    s32 str_callback_count; /* 0x48 */
    u8 ipu_dma_state; /* 0x4C: where sce_ipu_stop_dma keeps the DMA, for sce_ipu_restart_dma */
    u8 pad_4D[35];
    s32 guess_pts; /* 0x70: non-zero: a picture with no PTS gets one from last_pts; only set to 0 here */
    u8 pad_74[4];
    s64 frame_period; /* 0x78: time of one frame, in PTS ticks; only set to 0 here */
    s32 last_pts; /* 0x80: PTS of the picture last shown; -1: none */
    u8 pad_84[4];
    u64 last_fields; /* 0x88: fields that picture lasts (display_values_by_picture_flags) */
    s32 pts_rounding; /* 0x90: how often half a tick was left over; every second time one tick is added */
    s32 i_max; /* 0x94: 0: skip the I pictures; -1 (or more): decode them */
    s32 p_max; /* 0x98: how many P pictures after an I picture are decoded; -1: all, the rest are skipped */
    s32 b_max; /* 0x9C: the same for B pictures */
    s32 i_count; /* 0xA0: counts from the last I picture, as p_count and b_count */
    s32 p_count; /* 0xA4 */
    s32 b_count; /* 0xA8 */
    s32 frame_base; /* sceMpeg.frameCount = frame_count - frame_base (_sceMpegFlush) */
    s32 csc_output; /* 0xB0: non-zero: _dispRefImage converts to RGB with _csc_storeRefImage, else _cpr8 copies */
    s32 out_horizontal_offset[3]; /* 0xB4: frame_centre offsets of the picture shown */
    s32 out_vertical_offset[3]; /* 0xC0 */
    s32 out_display_width; /* 0xCC: display size of the picture shown */
    s32 out_display_height; /* 0xD0 */
    s32 first_picture_structure; /* 0xD4: picture_structure of the first picture; 0 in _sequenceHeader */
    s32 out_addr; /* 0xD8: where the picture goes (_cpr8 masks it to physical) */

    /* Output size limits, checked by _isOutSizeOK against the picture. */
    s32 out_max_width; /* >= picture width when out_max_height != 0 */
    s32 out_max_height; /* >= picture height; 0: check out_max_size */
    s32 out_max_size; /* >= macroblocks of the picture (16 by 16 pixels each) */

    s32 unk_E8; /* 0xE8: only set to 0; if it were not, it would do the same as broken_link */
    s32 pad_EC; /* 0xEC */
    s64 replacement_pts; /* 0xF0: for the picture shown in state 2; -1 none, the only value set here */
    s32 replacement_pts_state; /* 0xF8: 1 becomes 2 in _outputFrame, but it is only set to 0 here */
    s32 frame_buffers[3]; /* reserved in _sequenceHeader, passed to _initRefImages */
    struct MpegWorkArea heap; /* 0x108: the rest of the work area, after MPEG_DECODER_SIZE */
    s32 frame_count; /* +1 per frame or pair of fields, decoded or skipped */
    s32 slice_error; /* 0x11C: set when a macroblock or slice could not be read */
    s32 second_field; /* 1 between the two fields of a picture (_decodeOrSkipField); still 1 at
                         _lastFrame: "the second field is missing" */

    /* sequence_header (_sequenceHeader) */
    u32 horizontal_size; /* 12 bits, and 2 more from the sequence_extension */
    s32 vertical_size; /* the same; above 2800 (of the 12 bits) is an error */
    s32 mb_width; /* (horizontal_size + 15) >> 4 */
    s32 mb_height;
    u32 bit_rate; /* 18 bits, and 12 more */
    s32 vbv_buffer_size; /* 10 bits, and 8 more */
    s32 progressive_sequence; /* 0: mb_height rounded to 32-line pairs (_initSeq) */
    s32 chroma_format; /* 1: 4:2:0 */

    /* sequence_display_extension */
    s32 matrix_coefficients; /* 3rd 8-bit colour_description field */
    s32 display_horizontal_size; /* 14 bits */
    s32 display_vertical_size; /* 14 bits */

    s32 picture_coding_type; /* 1 I, 2 P (_skipMB0 zeroes motion), 3 B (_outputFrame) */
    s32 full_pel_forward_vector; /* 0x154: MPEG-1 */
    s32 forward_f_code; /* 0x158 */
    s32 full_pel_backward_vector; /* 0x15C */
    s32 backward_f_code; /* 0x160 */

    /* picture_coding_extension */
    s32 f_code_forward_h;
    s32 f_code_forward_v;
    s32 f_code_backward_h;
    s32 f_code_backward_v;
    s32 picture_structure; /* MPEG_FRAME_PICTURE, or one field (1 top, 2 bottom) */
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_motion_vectors;
    s32 repeat_first_field;
    s32 progressive_frame;

    /* picture_display_extension */
    s32 frame_centre_horizontal_offset[3]; /* 0x18C */
    s32 frame_centre_vertical_offset[3]; /* 0x198 */
    s32 closed_gop; /* 0x1A4 */
    s32 broken_link; /* 0x1A8 */
    s32 temporal_reference_framenum; /* 0x1AC */
    s32 dc_reset; /* DCR bit of the IPU BDEC command (_decMB0): 1 at the start of a slice and after a macroblock
                     that is not intra */
    s32 quantiser_scale_code; /* 5 bits, from the slice header (_sliceB) or a macroblock; QSC of BDEC */
    struct MpegRefImage *ref_images[12]; /* frames: 0 the older and 1 the newer reference picture, 2 the one that is
                                            decoded, 3 the B picture; 4 to 7 the same for top fields, 8 to 11 for
                                            bottom fields */
    struct MpegRefImage ref_image_store[9]; /* 0x1E8: what ref_images point to */
    struct MpegMbBuffer mb_buf[2];
    s32 mb_buf_index; /* toggled per macroblock in _slice0 */
    s32 unk_814; /* 0x814: only set to 0 */
    s32 ipu_cmd_status; /* 0x818: set from IpuCommandTable */
    u8 *mc_work; /* _getRef0: destination of the queued fetches */
    s32 picture_shown; /* 0x820: set by mpeg_mark_picture_output; ends the loop that gets a picture */
    s32 pad_824; /* 0x824 */
    s64 pts;
    s64 dts;
    s32 bit_buffer; /* 0x838: top bits cached from IPU */
    s32 bit_count; /* 0x83C: bits left in bit_buffer (0x20 = 32) */

    /* quant_matrix_extension / sequence_header */
    s32 load_intra_quantiser_matrix; /* set -> IPU SETIQ intra (0x50000000) */
    s32 load_non_intra_quantiser_matrix; /* set -> IPU SETIQ non-intra (0x58000000) */
    s32 is_mpeg2; /* 0x848: 0 for MPEG-1, where _initSeq loads frame-picture defaults */
    s32 temporal_reference_base;
    s32 true_framenum_max;
    s32 temporal_reference_gop_reset;
    struct sceMpeg *mpeg; /* owning sceMpeg (_dispRefImage writes its pts/dts/flags) */
} MpegDecoder;


/* The bitstream reader's state (sysbit_init sets it up). */
typedef struct BitStream {
    unsigned long acc; /* 0x00: the next bits, top-aligned */
    unsigned char *start0; /* 0x08 */
    unsigned char *cur; /* 0x0C: next byte to load */
    unsigned int bits; /* 0x10: valid bits in acc */
    unsigned long total; /* 0x18: bits consumed so far */
    unsigned char *start; /* 0x20: the ring buffer */
    unsigned char *end; /* 0x24 */
    int len; /* 0x28 */
} BitStream;

#endif /* STRUCTS_MPEG_H */
