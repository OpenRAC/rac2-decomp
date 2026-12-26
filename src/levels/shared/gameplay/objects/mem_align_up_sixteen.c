#include "common.h"
#include "vector_math.h"

/* Same body as mem_round_up_to_16, with this function's own callees. */
/* Rounds a size up to the next multiple of 16, so a memory block lines up. */
s32 mem_align_up_sixteen(s32 value) {
    s32 divisor = 16;

    if (value % divisor != 0) {
        f32 q;
        f32 d;

        q = IntToFloat(value);
        d = (f32)divisor;
        q = q / d;
        value = (FloatToInt(q) + 1) << 4;
    }
    return value;
}
