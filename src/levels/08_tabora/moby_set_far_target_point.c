#include "common.h"
#include "pvars/progress.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern int g_far_target_flag __attribute__((nosda));

/* Same body as lens_flare_reset_light_position, with this function's own callees. */
/* Puts the object's target point at a fixed spot far away and clears a level flag. */
void moby_set_far_target_point(Moby *object) {
    ProgressVars *state=object->pvars;
    Vec4 point;
    point.q=0;
    g_far_target_flag=0;
    point.f[0]=7000000.0f;
    point.f[1]=5500000.0f;
    point.f[2]=9000000.0f;
    point.f[3]=1.0f;
    *(VecQuad *)state->start_position=(VecQuad)point.q;
}
