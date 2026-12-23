#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void resident_menu_screen_draw_parts(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
void SetupGifPaging(long);
void DoGifPaging(void);

/*
 * Function: func_002D2EE0
 *
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls func_0027C540(0) (with zero argument)
 * - Calls func_0029C7A0()
 * - Calls func_0027C660()
 * - Restores return address
 * - Returns 0
 *
 * Notes:
 * - The function follows standard MIPS ABI prologue/epilogue.
 * - Delay slots are filled with NOP or argument setup as seen in disassembly.
 * - No local variables used.
 * - All external function addresses come from the assigned externals list.
 */

/* External functions declared with exact aliases from task.externals */

/* Draws a menu screen through one helper call between SetupGifPaging and DoGifPaging (PAL). */
long long menu_draw_screen_via_helper_pal(void)
{
    SetupGifPaging(0LL);
    resident_menu_screen_draw_parts();
    DoGifPaging();
    return 0LL;
}

