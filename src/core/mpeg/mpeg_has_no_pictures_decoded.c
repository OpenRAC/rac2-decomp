#include "common.h"
#include "structs/mpeg.h"
#include "structs.h"

extern void sceMpegReset(void *);

extern void mpeg_reset_hardware(void *arg0);

extern void mpeg_restart_hardware(void *arg0);

extern int mpeg_clear_buffer_flags(sceMpeg *);

/* The callback table at +0x40: {callback, data} pairs from +0xC, one
   per callback type. */
typedef int (*MpegCbFn)(void *, void *, void *);



extern void mpeg_send_event_one(int);

extern void mpeg_init_counters(void *, int, int);

extern void mpeg_copy_counter(void *);

/* rac1-decomp src/core/0012AC80.c: func_0012BB98 */
/* Tells whether the video decoder has not decoded any picture yet. */
int mpeg_has_no_pictures_decoded(void *mpeg) {
    return ((Wrapper *)mpeg)->obj->unk004 == 0;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BBA8 */
/*
 * sceMpegReset (libmpeg.a:mpeg.o): clear the object's decode state
 * (unk000/004/008/0AC, the handler-table slot at +0x80, and +0x118), and
 * the wrapper's own +0x08, then call _clearEach (func_00130178) and hand
 * the object to func_00130088 (zero +0x848, kick the IPU chain via
 * r1_func_00127378).
 */
/* Resets the video decoder back to its starting state. */
void sceMpegReset(void *mpeg) {
    sceMpeg *wrapper = mpeg;
    MpegDecoder *decoder = wrapper->sys;

    decoder->is_end = 0;
    decoder->held_pictures = 0;
    decoder->started = 0;
    wrapper->frameCount = 0;
    decoder->frame_base = 0;
    decoder->last_pts = -1;
    mpeg_reset_hardware(decoder);
    decoder->frame_count = 0;
    mpeg_restart_hardware(decoder);
}

/* rac1-decomp src/core/0012AC80.c: func_0012BBF8 */
/* Clears one field in each of the six picture buffers of the video decoder. */
int mpeg_clear_buffer_flags(sceMpeg *mpeg) {
    MpegDecoder *decoder = mpeg->sys;
    char *buffer;
    buffer = decoder->ref_images[0]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    buffer = decoder->ref_images[4]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    buffer = decoder->ref_images[8]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    buffer = decoder->ref_images[1]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    buffer = decoder->ref_images[5]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    buffer = decoder->ref_images[9]; if (buffer != 0) *(int *)(buffer + 0x28) = 0;
    return 1;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BC50 */
/*
 * sceMpegAddCallback: install (callback arg2, data arg3) for type arg1 and
 * return the old callback.
 *
 * Typing the entry as {function pointer, void *} is the lever: 2.9-ee's
 * type-based alias analysis (-fstrict-aliasing is its default) then knows
 * the `data` store cannot alias the `func` load, so sched1 computes
 * `t + 0xC` before `t + off` and the registers fall as in retail. Under
 * 2.95.3 (no type-based aliasing) the same C is 17/36; the old int-offset
 * spelling was 12/36 under both.
 */
/* Sets the function to call for one kind of video event and returns the previous one. */
int sceMpegAddCallback(sceMpeg *mpeg, int event_type, int callback, int callback_data) {
    MpegDecoder *table = mpeg->sys;
    MpegCbFn old_callback;
    table->handlers[event_type].data = (void *)callback_data;
    old_callback = table->handlers[event_type].func;
    table->handlers[event_type].func = (MpegCbFn)callback;
    return (int)old_callback;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BC78 */
/*
 * Dispatch the callback registered for *arg1 (the callback data's type
 * field) with its data; returns the callback's result, 0 if none.
 *
 * The table entry is indexed afresh for each use (test `.func`, call
 * `.func(arg0, arg1, .data)`) instead of through one `entry` pointer. CSE
 * merges the two `.func` loads, but the `.data` address is rebuilt after
 * the branch, which is retail's second `addu` in a plain beqz slot, and
 * `ret` then lands in $a3 with the table in $a2. Exact under both
 * compilers (one `entry` pointer is SIZE 84/80; the old spelling 12/80).
 */
/* Calls the function registered for a video event, if there is one, and returns its result. */
void *mpeg_dispatch_callback(sceMpeg *mpeg, int *event) {
    int result = 0;
    if (mpeg != 0) {
        MpegDecoder *table = mpeg->sys;
        if (table != 0) {
            if (table->handlers[*event].func != 0) {
                result = table->handlers[*event].func(mpeg, event, table->handlers[*event].data);
            }
        }
    }
    return (void *)result;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BCC8 */
/* No declaration needed: the definition above precedes this caller. The
   extern that used to sit here guessed `void (int, void *)` and now
   conflicts with the real signature. */
/* Sends video event number 1 to the registered callback. */
void mpeg_send_event_one(int mpeg) {
    int event[8];
    event[0] = 1;
    mpeg_dispatch_callback(mpeg, event);
}

/* rac1-decomp src/core/0012AC80.c: func_0012BD28 */
/* Sets up four counters of a small state block from a start value and a size. */
void mpeg_init_counters(void *state, int start_value, int size) {
    int *words = (int *)state;
    words[1] = size;
    words[0] = start_value;
    words[2] = start_value;
    words[3] = start_value;
}

/* rac1-decomp src/core/0012AC80.c: func_0012BD40 */
/* Copies one counter in a small state block into the one next to it. */
void mpeg_copy_counter(void *state) {
    MpegDecoder *bytes = state;
    *(int *)&bytes->handlers[0].func = bytes->started;
}
