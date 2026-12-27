#include "common.h"
#include "enums/bot_command.h"
#include "structs/hud.h"
#include "units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/ui.h"
/* UpdateRadialMenuSelection_pal, the PAL copy of UpdateRadialMenuSelection: the same C, where rename color_ping_pong becomes color_ping_pong_pal. */
#include "structs/hero.h"
#include "structs/pad.h"

extern int color_ping_pong_pal(int, int, int, int, int);
extern void menu_advance_state_in_mode_seven(void);
extern short g_weapon_wheel_slot_state, g_weapon_wheel_slot_six, g_weapon_wheel_slot_five, g_weapon_wheel_slot_seven;
extern int g_radial_slot_count __attribute__((sda));
extern int g_radial_menu_page_index;
extern HudRingSlot **g_radial_menu_pages;
extern int g_radial_default_choices[] __attribute__((sda));
extern unsigned char g_quick_select_pauses;
extern int g_weapon_wheel_state, g_weapon_wheel_open_frame, g_play_frame_count;
extern int g_weapon_wheel_selected __attribute__((sda));

/* Updates the simple round weapon-select menu: reads the stick, picks a slot and closes the menu when the button is let go (PAL: timeout 150). */
void UpdateRadialMenuSelection_pal(HudElement *element)
{
    float x, y, magnitude, angle;
    int old, choice;
    unsigned char *fade = element->fade;
    menu_set_state_word_three();
    element->timer = 150;
    element->slide = HUD_SLIDE_SHOWN;
    g_pad_state.mode = 2;
    x = g_pad_state.analog_unmasked[2];
    y = g_pad_state.analog_unmasked[3];
    magnitude = square_root(x * x + y * y);
    if (magnitude != 0.0f) {
        x /= magnitude;
        y /= magnitude;
    }
    angle = fast_arc_tan(x, y);
    if ((element->target >> 24) == 0 && g_weapon_wheel_slot_state) {
        if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS || magnitude < 0.5f) goto reset_selection;
        --element->target;
        if (element->target == -1) {
reset_selection:
            element->shown = -1;
            element->target = HUD_RING_READY;
        }
    }
    old = element->shown;
    if ((element->target >> 24) == 1) {
        if (magnitude > 0.0f) {
            if (magnitude > 0.9f) {
                float a;
                a = angle + PI + PI + (PI / 2) + PI / (float)g_radial_slot_count;
                a = a * 0.15915494f * (float)g_radial_slot_count;
                element->shown = (int)a % g_radial_slot_count;
            }
        } else if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS) {
            choice = old;
            if (g_pad_state.pressed_unmasked & PAD_UP) {
                choice = choice == -1 ? g_radial_default_choices[4] : g_radial_menu_pages[g_radial_menu_page_index][choice].up;
            }
            if (g_pad_state.pressed_unmasked & PAD_DOWN) {
                choice = choice == -1 ? g_radial_default_choices[5] : g_radial_menu_pages[g_radial_menu_page_index][choice].down;
            }
            if (g_pad_state.pressed_unmasked & PAD_LEFT) {
                choice = choice == -1 ? g_radial_default_choices[2] : g_radial_menu_pages[g_radial_menu_page_index][choice].left;
            }
            if (g_pad_state.pressed_unmasked & PAD_RIGHT) {
                choice = choice == -1 ? g_radial_default_choices[3] : g_radial_menu_pages[g_radial_menu_page_index][choice].right;
            }
            element->shown = choice;
        }
    }
    if (element->shown != old) {
        color_ping_pong_pal(0, 0, 1, 0, 1);
        fade[1] = 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (fade[1] < 8) ++fade[1];
    if (!(g_pad_state.held_unmasked & PAD_TRIANGLE)) {
        if (g_pad_state.released_unmasked & PAD_TRIANGLE) {
            int current = element->shown;
            if (current == -1) g_hero.bot_command = BOT_COMMAND_NONE;
            else g_hero.bot_command = g_radial_menu_pages[g_radial_menu_page_index][current].choice;
        }
        if (g_quick_select_pauses) menu_advance_state_in_mode_seven();
        if (*fade) --*fade;
    } else if (*fade < 8) ++*fade;
    if (g_hero.bot_command == BOT_COMMAND_BRIDGE && !g_weapon_wheel_slot_six)
        g_hero.bot_command = BOT_COMMAND_NONE;
    if (g_hero.bot_command == BOT_COMMAND_LIFT && !g_weapon_wheel_slot_seven)
        g_hero.bot_command = BOT_COMMAND_NONE;
    if (g_hero.bot_command == BOT_COMMAND_HAMMER && !g_weapon_wheel_slot_five)
        g_hero.bot_command = BOT_COMMAND_NONE;
    if (!*fade) {
        g_weapon_wheel_selected = element->shown;
        g_weapon_wheel_state = element->target;
        hud_close_element_by_key(element->id);
        element->slide = HUD_SLIDE_HIDDEN;
        g_weapon_wheel_open_frame = g_play_frame_count;
    }
}
