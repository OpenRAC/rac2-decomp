/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "structs/pad.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/particle.h"
#include "structs/hero.h"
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

/* ---- Particles ---- */


/* ---- Path ---- */


/* ---- Pause menu: its data ---- */


/* ---- Pause menu: lists, slots and small helpers ---- */


/* KEPT in the next two: the address as an integer, because retail adds the start of the list to the index. */


/* ---- Pause menu: opening ---- */


/* A packet that sends a picture to video memory. */
typedef struct {
    long q[12];
} GsLoadImage __attribute__((aligned(16)));


/* ---- Pause menu: one frame ---- */


/* ---- Pause menu: input ---- */


extern int menu_update_choice_list_pal(int pressed);
/* The stubs are empty in this build. */
extern unsigned int stub_empty_25(void);
extern unsigned int stub_empty_26(void);
extern unsigned int stub_empty_27(void);
extern unsigned int stub_empty_28(void);
extern int menu_handle_command_pal(int choice);
extern int menu_handle_mode_action(int choice);
extern int menu_run_action_by_index(int choice);

/* Handles menu button input and picks the right handler for the current screen. Plays a sound if input was used. */
int start_page_update_pal(void)
{
    unsigned int pressed = g_pad_state.pressed_unmasked;
    int handled = 0;

    if (pressed & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
        handled = 1;
    } else if (pressed & PAD_CROSS) {
        handled = menu_update_choice_list_pal(pressed);
        if (stub_empty_23() && stub_empty_24()) {
            handled = menu_handle_command_pal(handled);
        } else if (stub_empty_26()) {
            handled = menu_handle_mode_action(handled);
        } else if (stub_empty_25()) {
            handled = menu_handle_step_with_reset_pal(handled);
        } else if (stub_empty_28() == 49) {
            handled = menu_handle_step_simple(handled);
        } else if (stub_empty_27()) {
            handled = menu_handle_step_simple(handled);
        } else if (stub_empty_28() == 28) {
            handled = menu_handle_step_simple(handled);
        } else {
            handled = menu_run_action_by_index(handled);
        }
    } else {
        menu_update_choice_list_pal(pressed);
    }

    if (handled) {
        snd_play_from_global_bank(18, 0, 0);
    }
    return handled;
}

extern void SetupGifPaging(long arg);
extern void resident_choice_list_draw(void);

/* Draws the centred rows of the resident list menu. Returns 0. */
int start_page_draw_pal(void)
{
    SetupGifPaging(0);
    resident_choice_list_draw();
    DoGifPaging();
    return 0;
}


