#include "common.h"
#include "enums/level.h"

/* A unit of its own for -mno-split-addresses (config/cflags.txt): the resident words is then
   one assembler operand, which the assembler expands to the retail's absolute lui + load
   through the destination register, never in a delay slot. -G0 splits the address into a
   high-part register of its own; the flag would change the other bodies of the old unit. */

extern s32 g_current_map_index;
extern s16 g_orb_counter;
extern s32 g_mode_setting_value;

/* Two values of the resident word 0x001A79F0 select a shared byte or word. */
/* Returns a setting value that depends on the current mode, or 0 for other modes. */
s32 mode_get_setting(void)
{
    s32 v = g_current_map_index;

    if (v == LEVEL_TABORA)
        return g_orb_counter;
    if (v == LEVEL_GRELBIN)
        return g_mode_setting_value;
    return 0;
}
