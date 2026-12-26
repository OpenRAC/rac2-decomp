#include "common.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/save.h"
#include "game/ui.h"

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

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);


extern int g_menu_input_flags;


extern int g_current_map_index __attribute__((sda));
extern volatile unsigned char g_mission_active_flag __attribute__((sda));
extern int g_selected_map_index;
extern int g_map_overlay_state[];
extern int ref_US2_002D65D8_00(void);
extern int ref_US2_002D65D8_01(void);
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
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, 0x19, 0);
            } else if (ref_US2_002D65D8_00() && ref_US2_002D65D8_01()) {
                data_set_small_value_and_refresh(g_map_overlay_state[0x230 / 4], 1);
            } else {
                game_mode_begin(GAME_MODE_SPACE, GAME_MODE_STAYS, 1, g_map_overlay_state[0x230 / 4], 0);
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
