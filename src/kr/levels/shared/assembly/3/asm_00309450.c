#include "include_asm.h"

/* Original assembly: the first 720 bytes are fast_decompress (src/game/ui/menus/menu_clear_level_choice.c, original assembly:
   a qmtc2 VU0 op, 15 trapping add/addi and three alternate entries), followed by an 84-byte tail
   with a fourth alternate entry, a trapping addi and two teq traps. */
ASM_FUNC("asm/kr/levels", func_KR_L01_00309450);
