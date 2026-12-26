#include "common.h"
#include "structs/menu.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls func_0027C540(0)
 *   - Calls func_0029C138()
 *   - Calls func_0027C660()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

extern void DoGifPaging(void);

extern void resident_controls_screen_draw(void);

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

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int controls_page_draw(void)
{
    SetupGifPaging(0);
    resident_controls_screen_draw();
    DoGifPaging();
    return 0;
}

extern unsigned int g_menu_input_flags;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern MenuSystem g_menu_system;
typedef struct {
    char pad[0x1d4];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;
extern Statistics g_progress_statistics;
extern int resident_update_camera_screen_input(int);

/* Handles button input for a menu page: counts the visit in the statistics and either accepts, cancels or passes the button to the page. */
int camera_page_update(void)
{
    int result = 0;
    unsigned int flags = g_menu_input_flags;
    if (flags & 0x10) {
        Statistics *stats = &g_progress_statistics;
        if (stats->count < 0xffff) stats->count++;
        if (g_frame_counter > stats->maximum) stats->maximum = g_frame_counter;
        stats->levels = (stats->levels | (1u << g_current_map_index)) | 0x80000000u;
        return menu_go_back();
    }
    if (flags & 0x900) {
        Statistics *stats = &g_progress_statistics;
        if (stats->count < 0xffff) stats->count++;
        if (g_frame_counter > stats->maximum) stats->maximum = g_frame_counter;
        stats->levels = (stats->levels | (1u << g_current_map_index)) | 0x80000000u;
        result = 1;
    } else resident_update_camera_screen_input(flags);
    return result;
}
