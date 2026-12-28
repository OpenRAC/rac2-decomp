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
#include "structs/ui.h"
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

extern char g_page_options[];

/* Handles one menu step: step 0 accepts, step 1 asks another menu function. */
int menu_handle_step_simple_jp(int step)
{
    int result = 0;

    switch (step) {
    case 0:
        result = 1;
        break;
    case 1:
        result = menu_send_request_jp(3, g_page_options);
        break;
    }
    return result;
}

/* Handles one menu step with three cases: accept, ask another function, or run a reset. */
int menu_handle_step_with_reset_jp(int step)
{
    int result = 0;

    switch (step) {
    case 0:
        g_hero.move_lock_timer = 10;
        result = 1;
        break;
    case 1:
        result = menu_send_request_jp(3, g_page_options);
        break;
    case 2:
        level_leave_orbit();
        result = 1;
        break;
    }
    return result;
}
