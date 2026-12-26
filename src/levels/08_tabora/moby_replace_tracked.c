#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraMobyReplaceVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} TaboraMobyReplaceVars;

typedef int TaboraReplacementQuad __attribute__((mode(TI)));
extern char *g_moby_array SDATA(D_L08_001B29DC);
extern void func_002A0F48(void *), DeleteMoby(void *);

/* Replaces a tracked object with a fresh one of another kind that copies its position, rotation and size, then removes the old one. */
void moby_replace_tracked(Moby *object)
{
    TaboraMobyReplaceVars *state = object->pvars;
    Moby *source;
    Moby *replacement;
    float scale, numerator, denominator, ratio;
    if (state->unk_2C != -1) {
        source = g_moby_array + state->unk_2C * 256;
        replacement = CreateMoby(0x131d /* moby class 4893 */);
        scale = replacement->scale;
        replacement->draw_dist = (unsigned short)source->draw_dist;
        replacement->update_dist = (char)source->update_dist;
        *(long long *)&replacement->light = *(long long *)&source->light;
        replacement->glow_color = source->glow_color;
        numerator = source->scale;
        denominator = source->pclass->scale;
        replacement->in_view = 1;
        ratio = numerator / denominator;
        replacement->scale = scale * ratio;
        *(TaboraReplacementQuad *)replacement->rot = *(TaboraReplacementQuad *)source->rot;
        *(TaboraReplacementQuad *)replacement->position = *(TaboraReplacementQuad *)source->position;
        func_002A0F48(replacement);
        if (state->unk_2C != -1)
            DeleteMoby(g_moby_array + state->unk_2C * 256);
        state->unk_2C = -1;
    }
}
