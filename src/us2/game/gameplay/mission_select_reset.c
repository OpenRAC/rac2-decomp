#include "common.h"
/* func_US2_0029CA88, the USA v2.00 copy of func_0029BCC8: the same C. */

extern int g_menu_level_choice;

/* Clears the saved mission select value. */
void mission_select_reset_us2(void)
{
    g_menu_level_choice = -1;
}

/* func_0029BCD8 is in 0029BCC8-g8.c. */

/* func_0029BF08 is in 0029BCC8-g8.c. */

/* func_0029CD48 is in 0029CD48.c. */

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C210. */

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C230. */

typedef struct { int first, second, third, fourth; } ProgressBand;
extern ProgressBand g_map_marker_table[];

/* Progress-condition dispatcher. The retail dispatch reads the code-address table it
   already has at D_0026CA90 (twelve entries, one per condition) and jumps through it;
   `cases` only keeps the labels alive. The bodies are laid out in the retail's order,
   which puts the ninth condition's bit test before the eighth one's table lookup. */
/* func_0029DC90 is in 0029DC90.c. */

/* func_0029DD30 is in 0029DD30.c. */

/* func_0029DDC0 is in 0029DDC0.c. */
