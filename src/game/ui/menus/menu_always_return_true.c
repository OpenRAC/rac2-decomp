#include "common.h"
#include "structs.h"

/* rac1-decomp src/core/00118A40.c: func_001191C0 */
/* Always returns 1. */
int menu_always_return_true(void) {
    return 1;
}


extern void *g_active_menu_object;
extern char g_page_title[];

/* Returns true when the current menu screen is the one at g_page_title. */
int menu_is_known_screen_active(void) {
    return g_active_menu_object == g_page_title;
}


ASM_FUNC("asm/game", func_002DFD88);

ASM_FUNC("asm/game", func_002E0088);

ASM_FUNC("asm/game", func_002E0408);

ASM_FUNC("asm/game", func_002E0558);

/* Original assembly: lqc2/sqc2/vdiv VU0 ops and trapping addi; the compiler cannot emit them. */
ASM_FUNC("asm/game", func_002E0BA8);

ASM_FUNC("asm/game", func_002E0C40);
