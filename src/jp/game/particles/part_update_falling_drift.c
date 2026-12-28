/* Two particles, and parts of the pause menu: its actions, the input of its pages and its closing. */
#include "common.h"
#include "structs/draw.h"
#include "structs/menu.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "structs/particles/slowing_fade_2.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/save.h"
#include "structs/pad.h"
#include "structs/collision.h"
#include "structs/hud.h"
#include "game/gameplay.h"
#include "structs/particles/part_update_falling_drift.h"

extern void (*g_menu_action_callback_a)(int) __attribute__((sda));
extern void (*g_menu_action_callback_b)(int) __attribute__((sda));
extern void (*g_menu_action_callback_c)(int) __attribute__((sda));
extern char g_page_options[];

/* Runs the action for a menu mode, such as calling a stored handler. Returns whether there was one. */
int menu_handle_mode_action_jp(int mode)
{
    int result = 0;

    switch (mode) {
    case 0:
        result = 1;
        break;
    case 1:
        if (g_menu_action_callback_a) {
            g_menu_action_callback_a(0);
        }
        result = 1;
        break;
    case 2:
        if (g_menu_action_callback_b) {
            g_menu_action_callback_b(0);
        }
        result = 1;
        break;
    case 3:
        result = menu_send_request_jp(3, g_page_options);
        break;
    case 4:
        if (g_menu_action_callback_c) {
            g_menu_action_callback_c(0);
        }
        result = 1;
        break;
    }
    return result;
}
