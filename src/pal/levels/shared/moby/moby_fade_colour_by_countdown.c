#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyFadeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
} MobyFadeVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad bits; float f[4]; } Vector;
extern int fast_dec_word_timer(int *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern Quad g_lens_flare_quads[4] SDATA(D_L00_001AECC0);

/* Fades the object's colour from white toward the base colour as its countdown runs out. */
void moby_fade_colour_by_countdown_pal(Moby *object)
{
    Vector colour;
    MobyFadeVars *data = object->pvars;
    float fraction;
    unsigned int r, g, b, c;
    colour.bits = 0;
    colour.f[0] = 128.0f;
    colour.f[1] = 128.0f;
    colour.f[2] = 128.0f;
    colour.f[3] = 255.0f;
    fast_dec_word_timer((int *)&data->timer);
    fraction = IntToFloat(data->timer);
    fraction /= IntToFloat(25);
    r = FloatToInt((colour.f[0] - 255.0f) * fraction + 255.0f);
    g = FloatToInt((colour.f[1] - 64.0f) * fraction + 64.0f);
    b = FloatToInt((colour.f[2] - 64.0f) * fraction + 64.0f);
    c = (g << 8) | 0xFF000000;
    object->glow_color = ((b << 16) | c) | r;
}
