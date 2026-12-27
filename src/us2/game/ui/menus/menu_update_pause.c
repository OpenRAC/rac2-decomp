/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "enums/game_mode.h"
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
#include "game/audio.h"
#include "game/moby.h"
#include "game/save.h"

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


#define COUNT_MAX 32000 /* where update_count stops */

extern int g_save_menu_flags __attribute__((sda));
extern int g_level_loop_count __attribute__((sda));
extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern void process_unlock_code_input_us2(void);
extern void menu_enter_pause_mode_two(void);
extern void menu_enter_pause_mode_three(void);
extern void menu_enter_pause_mode_four(void);
extern void menu_update_pause_widgets_us2(void);
extern void menu_handle_pause_fade_timer(void);
extern void menu_close_and_save_choices_us2(void);

/* Runs one frame of the pause menu and calls the handler for the state it is in. */
void menu_update_pause_us2(void)
{
    g_menu_system.update_count =
        (g_menu_system.update_count > COUNT_MAX - 1) ? COUNT_MAX : g_menu_system.update_count + 1;
    g_menu_system.redraws = 0;
    if (g_menu_system.select_cooldown) {
        --g_menu_system.select_cooldown;
    }
    if ((g_memcard_state.state < CARD_FORMAT) && (g_memcard_state.job < 0)) {
        ++g_menu_system.card_idle_frames;
    } else {
        g_menu_system.card_idle_frames = 0;
    }
    process_unlock_code_input_us2();
    if ((g_save_menu_flags & SAVE_FLAG_CARD_REMOVED) && (g_menu_system.state == MENU_IS_OPEN) && (g_level_loop_count >= 8)) {
        if (!game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, (int)g_menu_system.current, 0)) {
            return;
        }
    }
    switch (g_menu_system.state) {
    case MENU_SETS_UP:
        menu_enter_pause_mode_two();
        break;
    case MENU_SETS_UP_2:
        menu_enter_pause_mode_three();
        break;
    case MENU_CHANGES_PAGE:
        menu_enter_pause_mode_four();
        break;
    case MENU_IS_OPEN:
        menu_update_pause_widgets_us2();
        break;
    case MENU_IS_CLOSING:
        menu_handle_pause_fade_timer();
        UpdateSoundVoices();
        g_hero.move_lock_timer = 10;
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    moby_update_visible_objects();
    UpdateSoundVoices();
    if (g_menu_system.close_request) {
        menu_close_and_save_choices_us2();
    }
}


/* ---- Pause menu: input ---- */
