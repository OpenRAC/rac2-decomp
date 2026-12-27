#include "common.h"
#include "pvars/progress.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

extern Moby *g_moby_pool_start_l08 SDATA(D_L08_001B29DC);

/* Replaces a tracked object with a fresh one of another kind that copies its position, rotation and size, then removes the old one. */
void moby_replace_tracked(Moby *object)
{
    ProgressVars *state = object->pvars;
    Moby *source;
    Moby *replacement;
    float scale, numerator, denominator, ratio;
    if (state->linked_moby != -1) {
        source = &g_moby_pool_start_l08[state->linked_moby];
        replacement = CreateMoby(0x131d /* moby class 4893 */);
        scale = replacement->scale;
        replacement->draw_dist = (unsigned short)source->draw_dist;
        replacement->update_dist = (char)source->update_dist;
        replacement->light = source->light;
        replacement->glow_color = source->glow_color;
        numerator = source->scale;
        denominator = source->pclass->scale;
        replacement->in_view = 1;
        ratio = numerator / denominator;
        replacement->scale = scale * ratio;
        vec_copy(replacement->rot, source->rot);
        vec_copy(replacement->position, source->position);
        refresh_moby_spatial_bounds(replacement);
        if (state->linked_moby != -1)
            DeleteMoby(&g_moby_pool_start_l08[state->linked_moby]);
        state->linked_moby = -1;
    }
}
