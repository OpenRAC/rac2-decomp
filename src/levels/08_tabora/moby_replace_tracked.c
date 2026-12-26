#include "common.h"
#include "pvars/progress.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char *g_moby_array SDATA(D_L08_001B29DC);
extern void func_002A0F48(void *), DeleteMoby(void *);

/* Replaces a tracked object with a fresh one of another kind that copies its position, rotation and size, then removes the old one. */
void moby_replace_tracked(Moby *object)
{
    ProgressVars *state = object->pvars;
    Moby *source;
    Moby *replacement;
    float scale, numerator, denominator, ratio;
    if (state->linked_moby != -1) {
        source = g_moby_array + state->linked_moby * 256;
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
        *(VecQuad *)replacement->rot = *(VecQuad *)source->rot;
        *(VecQuad *)replacement->position = *(VecQuad *)source->position;
        func_002A0F48(replacement);
        if (state->linked_moby != -1)
            DeleteMoby(g_moby_array + state->linked_moby * 256);
        state->linked_moby = -1;
    }
}
