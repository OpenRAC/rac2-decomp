#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyDraw2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} MobyDraw2Vars;

typedef struct { f32 v[4]; } Vec4 __attribute__((aligned(16)));

extern f32 g_marker_sprite_height_offset __attribute__((sda));
extern s32 g_marker_sprite_texture __attribute__((sda));
extern f32 g_marker_sprite_size __attribute__((sda));

extern unsigned char *effect_create_timed(Vec4 *, u8 *, s32, s32, f32, s32, s32, s32);

/* Draws a small marker sprite just above the object. */
void moby_draw_marker_sprite(Moby *object)
{
    Vec4 frame;
    MobyDraw2Vars *state = object->pvars;

    qcopy(&frame, object->position);
    frame.v[2] = frame.v[2] + g_marker_sprite_height_offset;
    effect_create_timed(&frame, object, state->unk_10 + 2,
                      g_marker_sprite_texture, g_marker_sprite_size, 0x20, 2, 0xFF);
}
