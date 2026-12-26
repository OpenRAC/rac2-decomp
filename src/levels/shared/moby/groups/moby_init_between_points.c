#include "common.h"
#include "game/math.h"
#include "vector_math.h"
/* moby_init_between_points (156 bytes; levels 03, 06, 09): copies the two input vectors into the
   object's controller block, interpolates them halfway (lerp_vector), keeps the result at
   the object and stores their distance. The two entry copies are qcopy: across them the
   argument registers are reloaded from their saved copies, as in retail. */
#include "pvars/effect_with.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Sets up an object between two points: it sits at the midpoint and remembers the distance between them. */
void moby_init_between_points(Moby *moby, VecQuad *start, VecQuad *end)
{
    EffectWithVars *vars;

    if (moby == 0)
        return;
    {
        vars = moby->pvars;
        qcopy(vars, start);
        qcopy(vars->end, end);
        lerp_vector(((u8 *)vars + 0x30), start, end, 0.5f);
        *(VecQuad *)moby->position = *(VecQuad *)((u8 *)vars + 0x30);
        vars->length = fast_vec_dist(start, end);
    }
}
