#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/aranos_projectile_falling.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern VecQuad g_lens_flare_quads[4] SDATA(g_lens_flare_quads);

/* Fades the object's colour from white toward the base colour as its countdown runs out. */
void moby_fade_colour_by_countdown_pal(Moby *object)
{
    Vec4 colour;
    AranosProjectileFallingVars *data = object->pvars;
    float fraction;
    unsigned int red, green, blue, alpha_green;
    colour.q = 0;
    colour.f[0] = 128.0f;
    colour.f[1] = 128.0f;
    colour.f[2] = 128.0f;
    colour.f[3] = 255.0f;
    fast_dec_word_timer((int *)&data->timer_10);
    fraction = IntToFloat(data->timer_10);
    fraction /= IntToFloat(25);
    red = FloatToInt((colour.f[0] - 255.0f) * fraction + 255.0f);
    green = FloatToInt((colour.f[1] - 64.0f) * fraction + 64.0f);
    blue = FloatToInt((colour.f[2] - 64.0f) * fraction + 64.0f);
    alpha_green = (green << 8) | 0xFF000000;
    object->glow_color = ((blue << 16) | alpha_green) | red;
}
