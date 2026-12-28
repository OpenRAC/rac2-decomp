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

extern MenuList g_menu_widget_a;
extern MenuList g_menu_widget_b;
extern MenuList g_menu_widget_c;
extern MenuList g_menu_widget_d;
extern MenuList g_menu_widget_e;
extern MenuList g_menu_widget_f;
extern int g_level_is_over __attribute__((sda)); /* the choice is made */
extern int g_next_level __attribute__((sda)); /* the number of the choice */
extern u8 g_visited_oozla __attribute__((sda));
extern u8 g_visited_maktar_nebula __attribute__((sda));
extern u8 g_visited_endako __attribute__((sda));
extern u8 g_visited_barlow __attribute__((sda));
extern u8 g_visited_notak __attribute__((sda));
extern int menu_list_update_jp(MenuList *list);

/* Handles a button press on a list of the menu. On an entry that opens a page, Cross makes the choice that belongs to
   the list, but only if that is unlocked. All else is left to the usual list code. */
int menu_entry_button_update_jp(MenuList *list)
{
    int old_choice;
    int action;
    MenuTextItem *item;

    if (g_menu_system.current->focus != &list->screen) {
        return menu_list_update_jp(list);
    }
    if (((s32)g_pad_state.pressed_unmasked & ~(PAD_CROSS | PAD_CIRCLE)) && (list == &g_menu_widget_a)) {
        return 0;
    }
    old_choice = g_next_level;
    if (g_level_is_over) {
        return menu_list_update_jp(list);
    }
    /* KEPT: `&list->items[selected]` loads the two fields the other way round. */
    item = (MenuTextItem *)(list->selected * (int)sizeof(MenuTextItem) + (int)list->items);
    action = item->action;
    if (action != LIST_OPENS_PAGE) {
        return menu_list_update_jp(list);
    }
    if (list == &g_menu_widget_a) {
        g_level_is_over = 1;
        g_next_level = 1;
        return 0;
    }
    if (g_pad_state.pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) {
        if (list == &g_menu_widget_b) {
            g_level_is_over = g_visited_oozla != 0;
            g_next_level = 1;
        } else if (list == &g_menu_widget_c) {
            g_level_is_over = g_visited_maktar_nebula != 0;
            g_next_level = 2;
        } else if (list == &g_menu_widget_d) {
            g_level_is_over = g_visited_endako != 0;
            g_next_level = 3;
        } else if (list == &g_menu_widget_e) {
            g_level_is_over = g_visited_barlow != 0;
            g_next_level = 4;
        } else if (list == &g_menu_widget_f) {
            g_level_is_over = g_visited_notak != 0;
            g_next_level = 6;
        }
        if (!g_level_is_over) {
            g_next_level = old_choice;
        }
        return 0;
    }
    return menu_list_update_jp(list);
}
