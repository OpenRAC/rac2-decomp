#include "common.h"
/* mission_select_reset_us2, the USA v2.00 copy of menu_clear_level_choice: the same C. */

extern int g_menu_level_choice;

/* Clears the saved mission select value. */
void mission_select_reset_us2(void)
{
    g_menu_level_choice = -1;
}

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C210. */

/* Original assembly: RAC1 game/render/miscproc.c, func_0020C230. */

typedef struct { int first, second, third, fourth; } ProgressBand;
extern ProgressBand g_map_marker_table[];

/* Progress-condition dispatcher. The retail dispatch reads the code-address table it
   already has at g_progress_condition_jumps (twelve entries, one per condition) and jumps through it;
   `cases` only keeps the labels alive. The bodies are laid out in the retail's order,
   which puts the ninth condition's bit test before the eighth one's table lookup. */
