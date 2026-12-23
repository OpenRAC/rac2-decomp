#include "common.h"

/* A unit of its own for -mno-split-addresses (config/cflags.txt): the resident bytes is then
   one assembler operand, which the assembler expands to the retail's absolute lui + load
   through the destination register, never in a delay slot. -G0 splits the address into a
   high-part register of its own; the flag would change the other bodies of the old unit. */

extern u8 g_menu_status_flag_2;
extern u8 g_status_flag_b;

/* Returns 1 when both g_menu_status_flag_2 and g_status_flag_b are set, otherwise 0. */
int menu_test_both_status_flags(void) { if (g_menu_status_flag_2) { if (g_status_flag_b) return 1; } return 0; }
