#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"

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


/* func_002D5570 is matched in 002D5540-g8.c (-G8 small data). */

/* func_002D55E0 uses small data in 002D5540-g8.c. */


extern int g_menu_input_flags;


extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern int g_map_overlay_state[];
extern void FadeToBlack(int);
extern void menu_set_pause_scale_inverse(float);
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern int ref_US2_002D65D8_00(void);
extern int ref_US2_002D65D8_01(void);
extern void data_set_small_value_and_refresh(int, int);
extern int request_begin_slot(int, int, int, int, int);
extern int info_panel_update_call_us2(int);

/* Reads the buttons on the page-select menu: cancel closes, confirm picks the highlighted page and plays a sound or starts the change. */
int planet_info_update_us2(void)
{
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        FadeToBlack(4);
        menu_set_pause_scale_inverse(4.0f);
        result = menu_go_back();
    } else if (flags & 0xD00) {
        result = 1;
        g_selected_map_index = g_current_map_index;
    } else if (flags & 0x40) {
        int *base = g_map_overlay_state;
        if (g_current_map_index != base[0x230 / 4]) {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            if (base[0x230 / 4] != 0 && g_mission_active_flag == 0 && base[0x230 / 4] == 2) {
                request_begin_slot(6, 2, 1, 0x19, 0);
            } else if (ref_US2_002D65D8_00() && ref_US2_002D65D8_01()) {
                data_set_small_value_and_refresh(g_map_overlay_state[0x230 / 4], 1);
            } else {
                request_begin_slot(6, 2, 1, g_map_overlay_state[0x230 / 4], 0);
            }
        } else {
            result = 1;
            snd_play_from_global_bank(4, 0, 0);
            FadeToBlack(4);
        }
    } else {
        info_panel_update_call_us2(flags);
    }
finish:
    return result;
}


