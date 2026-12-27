#include "common.h"
#include "structs/movie.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

extern long mpeg_make_stream_id(int arg0, int arg1);

typedef struct {
    long key;
    long extra;
    int  cb;
    int  data;
} StrCbEnt;

 /* 0x18 */

typedef struct { char pad[8]; long extra; } Tbl16;

extern Tbl16 mpeg_stream_type_keys[];


extern int mpeg_get_bits_from_stream(void *arg0, int arg1);

extern int mpeg_get_bit_from_stream(void *arg0);

extern int mpeg_skip_system_header();

typedef struct TypeEntry {
    u64 id;
    u64 type;
} TypeEntry;
extern TypeEntry mpeg_stream_type_keys_12AC80[] __asm__("D_00137F78");

/* rac1-decomp src/core/0012AC80.c: func_0012EAA0 */
/* _type2id (libmpeg): for a type below 10, the 64-bit stream key
   mpeg_stream_type_keys[type].id with value shifted into the field its mask selects
   (0, 24 or 32 bits up); 0 for any other type.
   Adapted from Lombyte's project (GPL-3.0): src/sdk/library/type2id.c, _type2id. */
long mpeg_make_stream_id(int id, int value) {
    u64 result = 0;
    s32 shift = 0;

    if ((u32)id < 10) {
        switch (mpeg_stream_type_keys_12AC80[id].type) {
        case 0xFFFFFFFFFF:
            shift = 0;
            break;
        case 0xFFFF000000:
            shift = 24;
            break;
        case 0xFF00000000:
            shift = 32;
            break;
        }
        result = mpeg_stream_type_keys_12AC80[id].id | ((u64)value << shift);
    }
    return result;
}

typedef struct {
    u8 pad0[0x18];
    u64 pos;
    u8 pad20[0x10];
} SysBit;
typedef struct {
    s32 v[6];
} PackHdr;
typedef struct {
    u64 id;
    s32 len;
    s32 scrambling;
    s64 pts;
    s64 dts;
    s32 data;
    s32 datalen;
    s32 header;
    s32 pad2C;
} PesHdr;
typedef struct {
    PackHdr pack;
    PesHdr pes;
} PssHdr;
typedef s32 (*sceMpegCallback)(void *mp, sceMpegCbData *cbstr, void *data);
extern void mpeg_init_bit_stream(SysBit *bs, u8 *start, u8 *bufstart, s32 bufsize);
extern unsigned int mpeg_get_bit_stream_byte_pointer(SysBit *bs, s32 pos);

/* rac1-decomp src/core/0012AC80.c: func_0012EB28 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/sdk/dma/sce_mpeg_demux_pss_ring.c, sceMpegDemuxPssRing. */
/* Walks through a PSS movie stream in a ring buffer and calls the registered handler for each packet. Returns how many bytes it used. */
int sceMpegDemuxPssRing(sceMpeg *mp, u8 *start, int size, u8 *bufstart, int bufsize) {
    SysBit bs;
    PssHdr hdr;
    SysBit *b;
    PssHdr *h;
    sceMpegCbData cb;
    sceMpegCallback cbfunc = 0;
    void *cbdata = 0;
    MpegStrCallback *tbl;
    int ret;
    int i;
    int cont;
    MpegDecoder *sys;
    int headerpos;

    cont = 1;
    h = &hdr;
    sys = mp->sys;
    tbl = sys->str_callbacks;
    mpeg_init_bit_stream(&bs, start, bufstart, bufsize);
    ret = 0;
    i = 0;
    b = &bs;
    if (i < sys->str_callback_count) {
        do {
            if (tbl[i].key == MPEG_KEY_ALL_PRIVATE_1) {
                cbfunc = tbl[i].func;
                cbdata = tbl[i].data;
            }
            if (cbfunc != 0) {
                break;
            }
            i++;
        } while (i < sys->str_callback_count);
    }
    for (;;) {
        if (mpeg_peek_top_bits64(b, 32) == MPEG_PACK_START_CODE) {
            mpeg_read_pack_header(b, &h->pack);
        }
        while (mpeg_peek_top_bits64(b, 24) == 1 && mpeg_peek_top_bits64(b, 32) != MPEG_PACK_START_CODE &&
               mpeg_peek_top_bits64(b, 32) != MPEG_END_CODE && b->pos < size * 8 && cont) {
            mpeg_read_pes_packet_header(sys, b, &h->pes);
            if (b->pos > size * 8) {
                continue;
            }
            for (i = 0; i < sys->str_callback_count; i++) {
                if (tbl[i].key == (h->pes.id & tbl[i].mask)) {
                    headerpos = h->pes.header;
                    cb.type = 6;
                    cb.header = mpeg_get_bit_stream_byte_pointer(b, headerpos);
                    cb.data = mpeg_get_bit_stream_byte_pointer(b, h->pes.data);
                    cb.len = h->pes.datalen;
                    cb.pts = h->pes.pts;
                    cb.dts = h->pes.dts;
                    cont = tbl[i].func(mp, &cb, tbl[i].data);
                    break;
                }
            }
            if (i == sys->str_callback_count && cbfunc != 0) {
                headerpos = h->pes.header;
                cb.type = 6;
                cb.header = mpeg_get_bit_stream_byte_pointer(b, headerpos);
                cb.data = mpeg_get_bit_stream_byte_pointer(b, h->pes.data);
                cb.len = h->pes.datalen;
                cb.pts = h->pes.pts;
                cb.dts = h->pes.dts;
                cont = cbfunc(mp, &cb, cbdata);
            }
            if (cont) {
                ret = b->pos >> 3;
            }
        }
        if (b->pos > size * 8 || mpeg_peek_top_bits64(b, 32) != MPEG_PACK_START_CODE) {
            break;
        }
    }
    return ret;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ void *handlers;
    /* 0x48 */ s32 handler_count;
} SceMpegAddStrCallbackSys;

/* rac1-decomp src/core/0012AC80.c: func_0012B008 */
/*
 * sceMpegAddStrCallback (libmpeg.a:pack.o): key = mpeg_make_stream_id(arg1,
 * arg2) (a 64-bit stream/type key); linear-search the object's callback
 * table (handlers[7] reused as {table pointer, count} -- raw offsets,
 * not the Handler struct, per this file's warning about that array
 * overlapping) for a matching key, remembering its old callback (0 if
 * none found). Whether found or not (index lands on the match, or one
 * past the end), if there's room (< 0x40 entries), overwrite the slot
 * with the new key/data/callback and the type's extra 8 bytes from
 * mpeg_stream_type_keys[arg1], and bump the stored count unconditionally. Returns
 * the previous callback.
 */
/* Registers a handler for one kind of movie stream and returns the previous handler. */
int sceMpegAddStrCallback(VideoDec *mpeg, int stream_type, int stream_index, int callback, int user_data) {
    int old = 0;
    SceMpegAddStrCallbackSys *sys = *(char **)((u8 *)mpeg + 0x40);
    StrCbEnt *handlers = sys->handlers;
    long key = mpeg_make_stream_id(stream_type, stream_index);
    int handler_count = sys->handler_count;
    int i;

    for (i = 0; i < handler_count; i++) {
        if (key == handlers[i].key) {
            old = handlers[i].cb;
            break;
        }
    }
    if (i < 0x40) {
        sys->handler_count = handler_count + 1;
        handlers[i].key = key;
        handlers[i].data = user_data;
        handlers[i].cb = callback;
        handlers[i].extra = mpeg_stream_type_keys[stream_type].extra;
    }
    return old;
}

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ s32 unk_0C;
} MpegReadPackHeaderHdr;

/* rac1-decomp src/core/0012AC80.c: func_0012B100 */
/*
 * _pack_header (libmpeg.a:pack.o): ISO/IEC 11172-1 2.4.3.3 pack_header().
 * mpeg_get_bits_from_stream is nextBit ("get n bits"), mpeg_get_bit_from_stream a marker-bit
 * skip, mpeg_peek_top_bits64 a 32-bit peek (nextStartCode-style). Reads the pack
 * start code's fixed fields (34 then 3, marker, 15, marker, 15, marker,
 * 9, marker), discarding the SCR/mux_rate pieces except for three: the
 * low bit of the first 3-bit group goes to +0x8, and the three groups
 * combine into +0x4 as (first<<30)|(second<<15)|third. The last field
 * read (3 bits) is pack_stuffing_length: that many stuffing bytes are
 * then skipped. Peeks the next 32 bits; a system_header_start_code
 * (0x1BB) sets +0xC and hands off into mpeg_skip_system_header (system_header
 * parsing -- called prototype-less here since retail's call site passes
 * it a second, unused argument, the same K&R situation as mpeg_output_field_pair
 * elsewhere in this file), otherwise clears +0xC. Always returns 1.
 */
/* Reads a movie stream pack header and stores the timing values. Returns 1. */
int mpeg_read_pack_header(void *stream, void *header) {
    MpegReadPackHeaderHdr *hdr = (char *)header;
    unsigned int time_high, time_mid, time_low, stuffing;
    unsigned int i;

    mpeg_get_bits_from_stream(stream, 0x22);
    time_high = mpeg_get_bits_from_stream(stream, 3);
    mpeg_get_bit_from_stream(stream);
    time_mid = mpeg_get_bits_from_stream(stream, 0xF);
    mpeg_get_bit_from_stream(stream);
    time_low = mpeg_get_bits_from_stream(stream, 0xF);
    mpeg_get_bit_from_stream(stream);
    hdr->unk_00 = mpeg_get_bits_from_stream(stream, 9);
    mpeg_get_bits_from_stream(stream, 0x1E);
    stuffing = mpeg_get_bits_from_stream(stream, 3);

    hdr->unk_08 = (time_high >> 2) & 1;
    hdr->unk_04 = (time_high << 30) | (time_mid << 15) | time_low;

    for (i = 0; i < stuffing; i++) {
        mpeg_get_bits_from_stream(stream, 8);
    }

    if (mpeg_peek_top_bits64(stream, 0x20) == MPEG_SYSTEM_HEADER_START_CODE) {
        hdr->unk_0C = 1;
        mpeg_skip_system_header(stream, hdr);
    } else {
        hdr->unk_0C = 0;
    }
    return 1;
}
