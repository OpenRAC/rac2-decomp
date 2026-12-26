#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"

typedef struct { float x, y; } Pair;
typedef struct { int value; } MenuColor;
extern Pair g_radial_menu_pos_first[], g_radial_menu_pos_second[], g_radial_menu_pos_third[], g_radial_menu_pos_fourth[], g_radial_menu_pos_fifth[], g_radial_menu_cursor_pos[];
typedef struct { int value; char pad[20]; int id; } Item;
typedef struct { Item *items; } Items;
extern Items *g_radial_menu_pages;
extern UiState *g_ui;
extern u8 g_item_slot_to_record[];
extern int g_help_entry_state[];
extern WeaponRow g_weapon_table[];
extern struct { char pad[0x1C4]; int buttons; } g_pad_state;
extern void *memset(void *, int, unsigned int);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_visible(void *, int);
extern void icon_set(void *, int, int);
extern char *menu_return_object_unchanged(void *);
extern void shop_choose_item_colors(int, int *, int *, int *);
extern int *widget_get_colors(void *);
extern void bar_set_fill_colors(void *, int, int);
extern void menu_set_word_40_pal(void *, int);
extern void bar_set_value(void *, int);
extern int snd_play_from_global_bank(int, int, void *);
extern void quick_select_screen_move_weapon(void *, int);
extern void quick_select_screen_move_gadget(void *, int);
extern unsigned int math_ping_pong_blend_values_pal(unsigned int, unsigned int, int, int, int);
extern void sprite_set_frame(void *, float);

/* Updates the eight item rows, their colors and the current menu selection. */
int radial_menu_update_pal(UiQuickSelectScreen *self, int buttons)
{
    Pair main_offset, third_offset, fourth_offset, second_offset, pos_first, pos_second, pos_third, pos_fourth, pos_fifth, cursor_pos;
    MenuColor first_color, second_color, text_color;
    int i;
    char *child;
    memset(&main_offset,0,8);
    memset(&third_offset,0,8);
    memset(&fourth_offset,0,8);
    memset(&second_offset,0,8);
    pos_first = g_radial_menu_pos_first[0];
    pos_second = g_radial_menu_pos_second[0];
    pos_third = g_radial_menu_pos_third[0];
    pos_fourth = g_radial_menu_pos_fourth[0];
    pos_fifth = g_radial_menu_pos_fifth[0];
    widget_set_position((char *)self + 0x0, main_offset.x + ((Pair *)self->position)->x, main_offset.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->inner, second_offset.x + ((Pair *)self->position)->x, second_offset.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->frame, third_offset.x + ((Pair *)self->position)->x, third_offset.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->border, fourth_offset.x + ((Pair *)self->position)->x, fourth_offset.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->title, pos_first.x + ((Pair *)self->position)->x, pos_first.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->left_hint, pos_third.x + ((Pair *)self->position)->x, pos_third.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->right_hint, pos_second.x + ((Pair *)self->position)->x, pos_second.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->first_arrow, pos_fourth.x + ((Pair *)self->position)->x, pos_fourth.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->second_arrow, pos_fifth.x + ((Pair *)self->position)->x, pos_fifth.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    cursor_pos=g_radial_menu_cursor_pos[0];
    widget_set_position(&self->ring_back, cursor_pos.x + ((Pair *)self->position)->x, cursor_pos.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->ring_frame, cursor_pos.x + ((Pair *)self->position)->x, cursor_pos.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->ring_cursor, cursor_pos.x + ((Pair *)self->position)->x, cursor_pos.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    if (g_radial_menu_pages) {
        int resource_offset;
        i=0;
        resource_offset = 0x36F28;
        for (child = self->ring_icons; i < 8; child += 0x3C, i++) {
            char *bar, *row;
            if (!g_radial_menu_pages->items[i].value) widget_set_visible(child,0);
            else {
                widget_set_visible(child,1);
                icon_set(child,g_radial_menu_pages->items[i].value,0);
            }
            bar=menu_return_object_unchanged((char *)g_ui+resource_offset)+i*0x48;
            widget_set_visible(bar,0);
            first_color.value = 0;
            second_color.value = 0;
            text_color.value = 0;
            shop_choose_item_colors(g_radial_menu_pages->items[i].id,&first_color.value,&second_color.value,&text_color.value);
            {
                int *primary = widget_get_colors(child);
                *primary = (*primary & 0xFF000000) | (text_color.value & 0xFFFFFF);
            }
            bar=menu_return_object_unchanged((char *)g_ui+resource_offset)+i*0x48;
            widget_set_visible(bar,1);
            bar_set_fill_colors(bar,first_color.value,second_color.value);
            menu_set_word_40_pal(bar,100);
            bar_set_value(bar,100);
            row=(char *)&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages->items[i].id]].is_weapon;
            if (*(int *)row) {
                int active = (unsigned char)row[4] != 0;
                if (*(int *)(row+0x6C) || active) {
                    menu_set_word_40_pal(bar,*(int *)(row+0x6C));
                    {
                        int *secondary = widget_get_colors(child);
                        *secondary = (*secondary & 0xFF000000) | (text_color.value & 0xFFFFFF);
                    }
                    if (g_weapon_table[g_item_slot_to_record[g_radial_menu_pages->items[i].id]].xp_next>0)
                        bar_set_value(bar,g_help_entry_state[g_radial_menu_pages->items[i].id]>>5);
                }
            }
        }
    }
    if (buttons&4) {
        int selected,lower;
        snd_play_from_global_bank(3,0,0);
        lower=-1;
        selected=self->next_slot-1;
        self->next_slot=selected>lower?selected:7;
    } else if (buttons&8) {
        int selected;
        snd_play_from_global_bank(3,0,0);
        selected=self->next_slot+1;
        self->next_slot=selected>7?0:selected;
    } else {
        switch (self->selected) {
        case 0: quick_select_screen_move_weapon(self,buttons); break;
        case 1: quick_select_screen_move_gadget(self,buttons); break;
        }
    }
    if (g_pad_state.buttons&12) math_ping_pong_blend_values_pal(0,0,1,0,1);
    {
        int *p=widget_get_colors(&self->ring_cursor);
        *p=math_ping_pong_blend_values_pal(0x60442D00,0x70FFFEED,20,0,0);
    }
    sprite_set_frame(&self->ring_cursor,(float)self->next_slot);
    return 0;
}
