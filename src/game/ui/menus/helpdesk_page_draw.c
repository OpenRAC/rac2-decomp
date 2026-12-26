#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls resident_choice_list_draw()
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

extern void SetupGifPaging(long arg0);

extern void resident_helpdesk_screen_draw(void);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
unsigned long long helpdesk_page_draw(void)
{
    SetupGifPaging(0);
    resident_helpdesk_screen_draw();
    DoGifPaging();
    return 0;
}

extern MenuSystem g_menu_system;

extern int resident_subtitles_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int subtitles_page_update(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_subtitles_screen_update(flags);
    return result;
}

extern void resident_subtitles_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int subtitles_page_draw(void) {
    SetupGifPaging(0);
    resident_subtitles_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_vibration_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int vibration_page_update(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_vibration_screen_update(flags);
    return result;
}

extern void resident_vibration_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int vibration_page_draw(void) {
    SetupGifPaging(0);
    resident_vibration_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_sound_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int sound_page_update(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_sound_screen_update(flags);
    return result;
}

extern void resident_sound_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int sound_page_draw(void) {
    SetupGifPaging(0);
    resident_sound_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_progressive_scan_screen_update(int);
extern int menu_process_request(short, int, int *);

/* Handles button input for a menu page and, when the page handler says so, sends a menu request message. */
int progressive_scan_page_update(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
    {
        int request;
        if (resident_progressive_scan_screen_update(flags)) {
            request = 0;
            menu_process_request(13, 0, &request);
        }
    }
    return result;
}


extern void resident_progressive_scan_screen_draw(void);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int progressive_scan_page_draw(void) {
    SetupGifPaging(0);
    resident_progressive_scan_screen_draw();
    DoGifPaging();
    return 0;
}

extern int resident_widescreen_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. */
int widescreen_page_update(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_widescreen_screen_update(flags);
    return result;
}
