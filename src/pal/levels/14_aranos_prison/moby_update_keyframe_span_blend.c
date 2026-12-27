#include "common.h"
#include "pal_frames.h"
#include "pvars/keyed_group.h"
#include "structs/moby.h"
#include "vector_math.h"

/* moby_update_keyframe_span_blend_pal, the PAL copy of moby_update_keyframe_span_blend: the same C, where both ends of the
   span are key positions scaled to 50 Hz and the current position stays unscaled. A unit of its
   own: it reads four float constants through $gp (hence -g8), and it is built with -g, whose line
   label in front of the `mul.s` before the second division makes the assembler pad that `div.s`
   with retail's `nop` (the division-floor class of docs/build/compiler-notes.md, as in
   enemy_handle_hit_sparks). math_fabs is `fabs`. The state block is read as a halfword key table at
   +0x00, with the current position at +0x14 and the current key index at +0x16: the span runs
   from the key to the previous one (index != 0), or to one of three words (index == 0). `raw`
   serves two blocks, as the far object's state pointer and as the unscaled key: retail allocates
   it as one multi-block variable. Computing both results before the two stores gives retail's
   store order. */

extern float g_keyframe_blend_bias_a __attribute__((sda));
extern float g_keyframe_blend_bias_b __attribute__((sda));
extern float g_keyframe_blend_scale_a __attribute__((sda));
extern float g_keyframe_blend_scale_b __attribute__((sda));

/* Blends the keyframe span of a group moby: works out how far the current position is between two keys and stores two blend values in the linked moby (PAL: keys scaled to 50 Hz). */
void moby_update_keyframe_span_blend_pal(Moby *self)
{
    KeyedGroupVars *state = self->pvars;
    Moby *linked = state->linked;
    char *linkedVars;
    int span_end;
    int wrapCount;
    int span_start;
    int raw_key;
    u16 position;
    u16 keyIndex;
    float keyStart;
    float span;
    float ratioA;
    float ratioB;
    float blendA;
    float out0;
    float out1;

    if (linked == 0)
        return;
    linkedVars = linked->pvars;
    keyIndex = (u16)state->key_index;
    if (state->key_index == 0) {
        wrapCount = state->wrap_count;
        if (wrapCount > 0) {
            span_end = PAL_FRAMES(wrapCount);
            position = state->timer;
        } else if (state->next_key >= 0) {
            raw_key = *(int *)((state->member) + 0x68);
            position = state->timer;
            span_end = PAL_FRAMES(*(int *)(raw_key + 0x34));
        } else {
            span_end = PAL_FRAMES((s16)state->timer);
            position = state->timer;
        }
    } else {
        span_end = PAL_FRAMES(*(s16 *)((char *)state + state->key_index * 2 - 2));
        position = state->timer;
    }
    raw_key = *(s16 *)((char *)state + (s16)keyIndex * 2);
    span_start = PAL_FRAMES(raw_key);
    keyStart = (float)span_start;
    span = (float)(span_end - span_start);
    ratioA = math_fabs((g_keyframe_blend_bias_a - 1.0f) - (g_keyframe_blend_bias_a + g_keyframe_blend_bias_a - 2.0f) * ((float)(s16)position - keyStart) / span);
    blendA = g_keyframe_blend_bias_a - ratioA;
    ratioB = math_fabs((g_keyframe_blend_bias_b - 1.0f) - (g_keyframe_blend_bias_b + g_keyframe_blend_bias_b - 2.0f) * ((float)(s16)state->timer - keyStart) / span);
    out0 = blendA * g_keyframe_blend_scale_a;
    out1 = (g_keyframe_blend_bias_b - ratioB) * g_keyframe_blend_scale_b;
    *(float *)(linkedVars + 0x40) = out0;
    *(float *)(linkedVars + 0x44) = out1;
}
