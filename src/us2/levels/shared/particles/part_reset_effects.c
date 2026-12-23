#include "include_asm.h"
#include "names.h"

extern void resident_msg_box_init_localized(void);

/* Resets the particle effects. */
void part_reset_effects_us2(void)
{
    resident_msg_box_init_localized();
}

