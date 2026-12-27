#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "structs/usage_stat.h"
#include "game/ui.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls ui_draw_choice_list()
 *   - Calls DoGifPaging()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

void SetupGifPaging(long);

void DoGifPaging(void);

/* 
 * Function: helpdesk_page_draw
 * 
 * Disassembly summary:
 * - Saves return address on stack
 * - Calls SetupGifPaging(0) (with zero argument)
 * - Calls ui_draw_helpdesk_screen()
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

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int controls_page_draw(void)
{
    SetupGifPaging(0);
    ui_draw_controls_screen();
    DoGifPaging();
    return 0;
}

extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern UsageStat g_progress_statistics[];

/* Handles button input for a menu page: counts the visit in the statistics and either accepts, cancels or passes the button to the page. */
int camera_page_update(void)
{
    int result = 0;
    unsigned int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        return menu_go_back();
    }
    if (flags & 0x900) {
        if (g_progress_statistics[39].count < 0xffff) g_progress_statistics[39].count++;
        if (g_frame_counter > g_progress_statistics[39].last_time) g_progress_statistics[39].last_time = g_frame_counter;
        g_progress_statistics[39].level_mask = (g_progress_statistics[39].level_mask | (1 << g_current_map_index)) | 0x80000000;
        result = 1;
    } else ui_update_camera_screen(flags);
    return result;
}
