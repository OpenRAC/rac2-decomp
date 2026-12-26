/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/color_changing.h"
#include "structs/particles/growing_fading.h"
#include "structs/particles/falling_smoke.h"
#include "vector_math.h"

/* ---- Particles ---- */


/* ---- Path ---- */


/* ---- Pause menu: its data ---- */


#define PAD_TRIANGLE 0x0010
#define PAD_CROSS 0x0040
#define PAD_SELECT 0x0100
#define PAD_START 0x0800


extern int g_menu_input_flags; /* the pressed buttons */

/* ---- Pause menu: lists, slots and small helpers ---- */


/* KEPT in the next two: the address as an integer, because retail adds the start of the list to the index. */


/* ---- Pause menu: opening ---- */


/* A packet that sends a picture to video memory. */
typedef struct {
    long q[12];
} GsLoadImage __attribute__((aligned(16)));


/* ---- Pause menu: one frame ---- */


/* ---- Pause menu: input ---- */


extern int resident_menu_update_us2(int pressed);
/* The stubs are empty in this build. */
extern unsigned int stub_empty_23(void);
extern unsigned int stub_empty_24(void);
extern unsigned int stub_empty_25(void);
extern unsigned int stub_empty_26(void);
extern unsigned int stub_empty_27(void);
extern unsigned int stub_empty_28(void);
extern int menu_handle_command_us2(int choice);
extern int menu_handle_mode_action(int choice);
extern int menu_run_action_by_index(int choice);
extern int snd_play_from_global_bank(int sound, unsigned int flags, void *moby);

/* Handles menu button input and picks the right handler for the current screen. Plays a sound if input was used. */
int start_page_update_us2(void)
{
    unsigned int pressed = g_menu_input_flags;
    int handled = 0;

    if (pressed & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
        handled = 1;
    } else if (pressed & PAD_CROSS) {
        handled = resident_menu_update_us2(pressed);
        if (stub_empty_23() && stub_empty_24()) {
            handled = menu_handle_command_us2(handled);
        } else if (stub_empty_26()) {
            handled = menu_handle_mode_action(handled);
        } else if (stub_empty_25()) {
            handled = menu_handle_step_with_reset(handled);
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
        resident_menu_update_us2(pressed);
    }

    if (handled) {
        snd_play_from_global_bank(18, 0, 0);
    }
    return handled;
}


