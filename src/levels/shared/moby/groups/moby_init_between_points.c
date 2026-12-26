#include "names.h"
/* func_L03_0042B868 (156 bytes; levels 03, 06, 09): copies the two input vectors into the
   object's controller block, interpolates them halfway (func_00282D08), keeps the result at
   the object and stores their distance. The two entry copies are qcopy: across them the
   argument registers are reloaded from their saved copies, as in retail. */
#include "common.h"
#include "structs/moby.h"

typedef int Q128 __attribute__((mode(TI)));

extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);

/* Sets up an object between two points: it sits at the midpoint and remembers the distance between them. */
void moby_init_between_points(Moby *moby, Q128 *start, Q128 *end)
{
    char *vars;

    if (moby == 0)
        return;
    {
        vars = moby->pvars;
        qcopy(vars, start);
        qcopy(vars + 0x10, end);
        lerp_vector(vars + 0x30, start, end, 0.5f);
        *(Q128 *)moby->position = *(Q128 *)(vars + 0x30);
        *(float *)(vars + 0x3C) = fast_vec_dist(start, end);
    }
}
