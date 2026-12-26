#include "include_asm.h"
#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

/* func_PAL_002D6A98, the PAL copy of func_002D5EC0: the same C, where the highlight clamp is scaled to 50 Hz. */

extern PadState g_pad_state;
extern int g_label_default_color __attribute__((sda));
extern int g_current_map_index;
extern int g_save_menu_flags;
extern int *g_map_select_list;
extern void map_set_current_and_refresh(int);
extern void FadeToBlack(int);
extern void menu_set_pause_scale_inverse(float);
extern int menu_process_selected_row_request_pal(MenuList *, int, int *);
extern int snd_play_from_global_bank(int, unsigned int, void *);

/* The timers are compared signed and stepped as unsigned halfwords; returning the new
 * value keeps each clamp a branch rather than a conditional move. */
static inline unsigned short incrementTimer(unsigned short timer)
{
    if ((short)timer < 32000)
        return timer + 1;
    return 32000;
}

static inline unsigned short decrementTimer(unsigned short timer)
{
    if ((short)timer > 0)
        return timer - 1;
    return 0;
}

/* Text list input: highlight fades, then close, back, the entry's action and up/down. */
int menu_list_update_pal(MenuList *list)
{
    int focused = g_menu_system.current->focus == &list->screen;
    int i;
    int count;
    int previous;
    int pressed;
    int buttons;

    for (i = 0; list->items[i].text != 0; i++) {
        /* The entry address is formed as offset + base, the order the code needs. */
        MenuTextItem *entry;

        if (focused && list->selected == i) {
            entry = (MenuTextItem *)(i * sizeof(MenuTextItem) + (int)list->items);
            entry->fade_timer = incrementTimer(entry->fade_timer);
        } else {
            if ((short)list->items[i].fade_timer > ((s32)g_label_default_color * 5 + 2) / 6)
                list->items[i].fade_timer = ((s32)g_label_default_color * 5 + 2) / 6;
            entry = (MenuTextItem *)(i * sizeof(MenuTextItem) + (int)list->items);
            entry->fade_timer = decrementTimer(entry->fade_timer);
        }
    }
    if (!focused)
        return 0;

    pressed = g_pad_state.pressed_unmasked;
    if (pressed & (PAD_START | PAD_SELECT)) {
        if (list->flags & LIST_CHOOSES_PLANET)
            map_set_current_and_refresh(g_current_map_index);
        return -1;
    }
    if (pressed & PAD_TRIANGLE) {
        if (list->flags & LIST_CHOOSES_PLANET)
            map_set_current_and_refresh(g_current_map_index);
        return menu_go_back();
    }
    if ((pressed & PAD_CROSS) && ((g_save_menu_flags ^ 1) & 1)) {
        int result;

        if (list->flags & LIST_CHOOSES_PLANET) {
            FadeToBlack(4);
            menu_set_pause_scale_inverse(4.0f);
        }
        result = 0;
        if (menu_process_selected_row_request_pal(list, list->items[list->selected].action, &result) != 0)
            return result;
    }

    count = 0;
    while (list->items[count].text != 0)
        count++;
    previous = list->selected;
    if (list->flags & LIST_ONLY_BUTTONS)
        buttons = g_pad_state.raw_pressed;
    else
        buttons = g_pad_state.pressed_unmasked;
    if ((buttons & PAD_UP) || ((list->flags & LIST_L1_R1) && (buttons & PAD_L1))) {
        if (list->selected != 0)
            list->selected--;
        else if (list->flags & LIST_WRAPS)
            list->selected = count - 1;
        else
            g_menu_system.current->pending_focus = list->up;
    }
    if ((buttons & PAD_DOWN) || ((list->flags & LIST_L1_R1) && (buttons & PAD_R1))) {
        int selected = list->selected;

        if (list->items[selected + 1].text != 0 && list->items[selected + 1].action != 0)
            list->selected = selected + 1;
        else if (list->flags & LIST_WRAPS)
            list->selected = 0;
        else
            g_menu_system.current->pending_focus = list->down;
    }
    if (list->selected != previous || g_menu_system.current->pending_focus != 0) {
        snd_play_from_global_bank(3, 0, 0);
        if (list->flags & LIST_CHOOSES_PLANET)
            map_set_current_and_refresh(g_map_select_list[list->selected]);
    }
    return 0;
}
