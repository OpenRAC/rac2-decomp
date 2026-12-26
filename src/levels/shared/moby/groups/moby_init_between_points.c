#include "names.h"
/* func_L03_0042B868 (156 bytes; levels 03, 06, 09): copies the two input vectors into the
   object's controller block, interpolates them halfway (func_00282D08), keeps the result at
   the object and stores their distance. The two entry copies are qcopy: across them the
   argument registers are reloaded from their saved copies, as in retail. */
#include "common.h"
#include "pvars/effect_with.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);

/* Sets up an object between two points: it sits at the midpoint and remembers the distance between them. */
void moby_init_between_points(Moby *moby, VecQuad *start, VecQuad *end)
{
    EffectWithVars *vars;

    if (moby == 0)
        return;
    {
        vars = moby->pvars;
        qcopy(vars, start);
        qcopy(vars->unk_10, end);
        lerp_vector(((u8 *)vars + 0x30), start, end, 0.5f);
        *(VecQuad *)moby->position = *(VecQuad *)((u8 *)vars + 0x30);
        vars->unk_3C = fast_vec_dist(start, end);
    }
}
