#include "common.h"
#include "structs/path.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "pvars/protopet.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef unsigned char BatchA_A18_u8;
typedef int BatchA_A18_s32;

/* runs the 0x1E gate and, when it clears, the record query into a local buffer;
   answers whether the query found anything */
BatchA_A18_s32 protopet_find_for_group_pal(Moby *object) {
    BatchA_A18_u8 buf[16];
    ProtopetVars *state;

    if (math_random_int_below(0x19) == 0) {
        state = (BatchA_A18_s32)object->pvars;
        return protopet_count_group((BatchA_A18_s32)state->group, buf) != 0;
    }
    return 0;
}
