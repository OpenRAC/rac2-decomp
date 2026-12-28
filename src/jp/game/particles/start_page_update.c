/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "structs/camera.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/path.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/color_changing.h"
#include "structs/particles/growing_fading.h"
#include "structs/particles/falling_smoke.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/text.h"
#include "game/save.h"
#include "game/moby.h"
#include "globals/menu_flag_target.h"

extern int ui_update_choice_list_jp(int pressed);
/* The stubs are empty in this build. */
extern unsigned int stub_empty_25(void);
extern unsigned int stub_empty_26(void);
extern unsigned int ref_JP_002D1610_00(void);
extern unsigned int ref_JP_002D1610_01(void);
extern int menu_handle_command_jp(int choice);
extern int menu_handle_mode_action_jp(int choice);
extern int menu_run_action_by_index_jp(int choice);

/* Handles menu button input and picks the right handler for the current screen. Plays a sound if input was used. */
int start_page_update_jp(void)
{
    unsigned int pressed = g_pad_state.pressed_unmasked;
    int handled = 0;

    if (pressed & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
        handled = 1;
    } else if (pressed & (PAD_CROSS | PAD_CIRCLE)) {
        handled = ui_update_choice_list_jp(pressed);
        if (stub_empty_23() && stub_empty_24()) {
            handled = menu_handle_command_jp(handled);
        } else if (stub_empty_26()) {
            handled = menu_handle_mode_action_jp(handled);
        } else if (stub_empty_25()) {
            handled = menu_handle_step_with_reset_jp(handled);
        } else if (ref_JP_002D1610_01() == 49) {
            handled = menu_handle_step_simple_jp(handled);
        } else if (ref_JP_002D1610_00()) {
            handled = menu_handle_step_simple_jp(handled);
        } else if (ref_JP_002D1610_01() == 28) {
            handled = menu_handle_step_simple_jp(handled);
        } else {
            handled = menu_run_action_by_index_jp(handled);
        }
    } else {
        ui_update_choice_list_jp(pressed);
    }

    if (handled) {
        snd_play_from_global_bank(18, 0, 0);
    }
    return handled;
}
