#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"
#include "game/gameplay.h"

extern void mpeg_send_event_one(int);

extern int mpeg_read_headers_until_picture(void *);

extern int mpeg_stop_decoding(void *);


extern int mpeg_decode_field(void *, int, int);


typedef struct MpegHandle
{
  unsigned char pad_0[0x8];
  int unk8;
  unsigned char pad_C[0x34];
  MpegDecoder *unk40;
} MpegHandle;


/* rac1-decomp src/core/0012AC80.c: func_0012C0A0 */
/* _decodeOrSkipField (libmpeg). Adapted from Lombyte (GPL-3.0) for PAL. */
/* Decodes or skips one video field and moves the field counters forward. */
int mpeg_decode_field(void *mpeg, int field_index, int field_limit)
{
  MpegHandle *wrapper = mpeg;
  MpegDecoder *decoder;
  int should_decode;
  unsigned int ref;
  int wanted_mode;
  long status;
  int result;
  int has_reference;
  should_decode = 0;
  decoder = wrapper->unk40;
  decoder->second_field = 0;
  if ((field_limit == (-1)) || (field_index < field_limit))
  {
    should_decode = 1;
  }
  if (decoder->started == 0)
  {
    wrapper->unk8 = 0;
    decoder->started = 1;
  }
  status = mpeg_prepare_frame_buffers(decoder, 0);
  if ((status != 0) && (should_decode != 0))
  {
    mpeg_decode_picture_data(decoder);
  }
  decoder->second_field = 1;
  status = mpeg_read_headers_until_picture(decoder);
  if (status == 0)
  {
    mpeg_stop_decoding(wrapper);
    decoder->is_end = 1;
    return 0;
  }
  wanted_mode = 2;
  if (decoder->first_picture_structure != MPEG_TOP_FIELD)
  {
    wanted_mode = 1;
  }
  if (decoder->picture_structure != wanted_mode)
  {
    return -1;
  }
  ref = mpeg_prepare_frame_buffers(decoder, 1);
  has_reference = 0;
  if (ref != 0)
  {
    has_reference = 1;
  }
  result = 0;
  if (has_reference != 0)
  {
    if (should_decode != 0) {
        status = mpeg_decode_picture_data(decoder);
        if (status != 0)
        {
          result = 1;
        }
    }
  }
  mpeg_finish_picture_decode(decoder, decoder->frame_count, decoder->held_pictures);

  decoder->second_field = 0;
  wrapper->unk8 = decoder->frame_count - decoder->frame_base;
  decoder->frame_count = decoder->frame_count + 1;
  decoder->held_pictures = (unsigned long long) (decoder->held_pictures + 1);
  if (should_decode == 0)
  {
    mpeg_send_event_one((int)wrapper);
  }
  return result;
}
