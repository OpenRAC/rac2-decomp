typedef unsigned char u8;
#include "include_asm.h"
#include "names.h"
extern int moby_step_controller(u8 *owner, u8 *input, float factor);

/* Steps the moby controller toward the moby's own position with the given factor (PAL). */
int moby_step_at_own_position_factor_pal(u8 *moby, float factor)
{
    return moby_step_controller(moby, moby + 0x10, factor);
}
