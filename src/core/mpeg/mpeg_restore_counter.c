#include "common.h"
#include "structs/mpeg.h"


/* Copies one counter in a small state block into the one before it. */
void mpeg_restore_counter(MpegDecoder *state)
{
  state->started = (int)state->handlers[0].func;
}
