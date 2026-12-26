#include "common.h"
#include "pvars/hint_triggers.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern int g_lens_flare_light_position_flag __attribute__((nosda));
/* Puts the lens flare's light source at a far-away point in the sky. */
void lens_flare_reset_light_position(Moby *object) {
    HintTriggersVars *state=object->pvars;
    Vec4 point;
    point.q=0;
    g_lens_flare_light_position_flag=0;
    point.f[0]=80000.0f;
    point.f[1]=-70000.0f;
    point.f[2]=140000.0f;
    point.f[3]=1.0f;
    *(VecQuad *)state->hint_position=(VecQuad)point.q;
}
