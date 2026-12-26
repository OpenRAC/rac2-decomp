#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(long);
extern void resident_item_screen_draw(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
void SetupGifPaging(long);
void DoGifPaging(void);

/*
 * Function: helpdesk_page_draw
 *
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls SetupGifPaging(0) (with zero argument)
 * - Calls resident_helpdesk_screen_draw()
 * - Calls DoGifPaging()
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
long long items_page_draw_pal(void)
{
    SetupGifPaging(0LL);
    resident_item_screen_draw();
    DoGifPaging();
    return 0LL;
}
