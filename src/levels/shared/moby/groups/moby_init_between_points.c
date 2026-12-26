#include "names.h"
/* func_L03_0042B868 (156 bytes; levels 03, 06, 09): copies the two input vectors into the
   object's controller block, interpolates them halfway (func_00282D08), keeps the result at
   the object and stores their distance. The two entry copies are qcopy: across them the
   argument registers are reloaded from their saved copies, as in retail. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyInit3Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30[4];
} MobyInit3Vars;

typedef int Q128 __attribute__((mode(TI)));

extern void lerp_vector(void *, void *, void *, float);
extern float fast_vec_dist(void *, void *);

/* Sets up an object between two points: it sits at the midpoint and remembers the distance between them. */
void moby_init_between_points(Moby *moby, Q128 *start, Q128 *end)
{
    MobyInit3Vars *vars;

    if (moby == 0)
        return;
    {
        vars = moby->pvars;
        qcopy(vars, start);
        qcopy(vars->unk_10, end);
        lerp_vector(vars->unk_30, start, end, 0.5f);
        *(Q128 *)moby->position = *(Q128 *)vars->unk_30;
        vars->unk_30[3] = fast_vec_dist(start, end);
    }
}
