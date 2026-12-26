#include "common.h"
#include "structs/hero.h"
#include "structs/pad.h"

extern void menu_set_state_word_three(void);
extern float square_root(float);
extern float fast_arc_tan(float, float);
extern int math_ping_pong_blend_values(int, int, int, int, int);
extern int snd_play_from_global_bank(int, int, void *);
extern void menu_advance_state_in_mode_seven(void);
extern int hud_close_element_by_key(int);
extern PadState g_pad_state;
extern short g_weapon_wheel_slot_state, g_weapon_wheel_slot_six, g_weapon_wheel_slot_five, g_weapon_wheel_slot_seven;
extern int g_radial_slot_count __attribute__((sda));
extern int g_radial_menu_page_index;
extern int **g_radial_menu_pages;
extern int g_radial_default_choices[] __attribute__((sda));
extern unsigned char g_weapon_wheel_enabled;
extern int g_weapon_wheel_state, g_weapon_wheel_open_frame, g_frame_counter_3;
extern int g_weapon_wheel_selected __attribute__((sda));
typedef struct { char pad[0x64]; int handle; char pad68[4]; int timer; unsigned char fade[4]; int selected, state, timeout; } Selector;

/* Reads the stick and buttons for the radial weapon menu and updates which slot is selected. Closes the menu when the button is let go. */
void UpdateRadialMenuSelection(Selector *object)
{
    float x, y, magnitude, angle;
    int old, choice;
    unsigned char *fade = object->fade;
    menu_set_state_word_three();
    object->timeout = 180;
    object->timer = 24;
    g_pad_state.mode = 2;
    x = g_pad_state.analog_unmasked[2];
    y = g_pad_state.analog_unmasked[3];
    magnitude = square_root(x * x + y * y);
    if (magnitude != 0.0f) {
        x /= magnitude;
        y /= magnitude;
    }
    angle = fast_arc_tan(x, y);
    if ((object->state >> 24) == 0 && g_weapon_wheel_slot_state) {
        if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS) goto reset_selection;
        if (magnitude < 0.5f) goto reset_selection;
        --object->state;
        if (object->state == -1) {
reset_selection:
            object->selected = -1;
            object->state = 0x10000FF;
        }
    }
    old = object->selected;
    if ((object->state >> 24) == 1) {
        if (magnitude > 0.0f) {
            if (magnitude > 0.9f) {
                float a;
                a = angle + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / (float)g_radial_slot_count;
                a = a * 0.15915494f * (float)g_radial_slot_count;
                object->selected = (int)a % g_radial_slot_count;
            }
        } else if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS) {
            choice = old;
            if (g_pad_state.pressed_unmasked & PAD_UP) {
                choice = choice == -1 ? g_radial_default_choices[4] : g_radial_menu_pages[g_radial_menu_page_index][choice * 7 + 4];
            }
            if (g_pad_state.pressed_unmasked & PAD_DOWN) {
                choice = choice == -1 ? g_radial_default_choices[5] : g_radial_menu_pages[g_radial_menu_page_index][choice * 7 + 5];
            }
            if (g_pad_state.pressed_unmasked & PAD_LEFT) {
                choice = choice == -1 ? g_radial_default_choices[2] : g_radial_menu_pages[g_radial_menu_page_index][choice * 7 + 2];
            }
            if (g_pad_state.pressed_unmasked & PAD_RIGHT) {
                choice = choice == -1 ? g_radial_default_choices[3] : g_radial_menu_pages[g_radial_menu_page_index][choice * 7 + 3];
            }
            object->selected = choice;
        }
    }
    if (object->selected != old) {
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
        fade[1] = 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (fade[1] < 8) ++fade[1];
    if (!(g_pad_state.held_unmasked & PAD_TRIANGLE)) {
        if (g_pad_state.released_unmasked & PAD_TRIANGLE) {
            int current = object->selected;
            if (current == -1) g_hero.antenna_flash_request = 0;
            else g_hero.antenna_flash_request = g_radial_menu_pages[g_radial_menu_page_index][current * 7 + 6];
        }
        if (g_weapon_wheel_enabled) menu_advance_state_in_mode_seven();
        if (*fade) --*fade;
    } else if (*fade < 8) ++*fade;
    if (g_hero.antenna_flash_request == 6 && !g_weapon_wheel_slot_six)
        g_hero.antenna_flash_request = 0;
    if (g_hero.antenna_flash_request == 7 && !g_weapon_wheel_slot_seven)
        g_hero.antenna_flash_request = 0;
    if (g_hero.antenna_flash_request == 5 && !g_weapon_wheel_slot_five)
        g_hero.antenna_flash_request = 0;
    if (!*fade) {
        g_weapon_wheel_selected = object->selected;
        g_weapon_wheel_state = object->state;
        hud_close_element_by_key(object->handle);
        object->timer = -6;
        g_weapon_wheel_open_frame = g_frame_counter_3;
    }
}
