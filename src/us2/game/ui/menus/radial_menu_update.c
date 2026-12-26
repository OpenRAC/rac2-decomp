#include "common.h"
#include "structs/ui_us2.h"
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
extern void menu_set_word_40_us2(void *, int);
extern void bar_set_value(void *, int);
extern int snd_play_from_global_bank(int, int, void *);
extern void quick_select_screen_move_weapon(void *, int);
extern void quick_select_screen_move_gadget(void *, int);
extern unsigned int math_ping_pong_blend_values(unsigned int, unsigned int, int, int, int);
extern void sprite_set_frame(void *, float);

/* Updates the eight item rows, their colors and the current menu selection. */
int radial_menu_update_us2(UiQuickSelectScreen *self, int buttons)
{
    Pair pos_0, pos_e4, pos_130, pos_4c, pos_828, pos_930, pos_8d8, pos_988, pos_9e0, cursor_pos;
    MenuColor first_color, second_color, text_color;
    int i;
    char *child;
    memset(&pos_0,0,8);
    memset(&pos_e4,0,8);
    memset(&pos_130,0,8);
    memset(&pos_4c,0,8);
    pos_828 = g_radial_menu_pos_first[0];
    pos_930 = g_radial_menu_pos_second[0];
    pos_8d8 = g_radial_menu_pos_third[0];
    pos_988 = g_radial_menu_pos_fourth[0];
    pos_9e0 = g_radial_menu_pos_fifth[0];
    widget_set_position((char *)self + 0x0, pos_0.x + ((Pair *)self->position)->x, pos_0.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->inner, pos_4c.x + ((Pair *)self->position)->x, pos_4c.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->frame, pos_e4.x + ((Pair *)self->position)->x, pos_e4.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->border, pos_130.x + ((Pair *)self->position)->x, pos_130.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->title, pos_828.x + ((Pair *)self->position)->x, pos_828.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->left_hint, pos_8d8.x + ((Pair *)self->position)->x, pos_8d8.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->right_hint, pos_930.x + ((Pair *)self->position)->x, pos_930.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->first_arrow, pos_988.x + ((Pair *)self->position)->x, pos_988.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->second_arrow, pos_9e0.x + ((Pair *)self->position)->x, pos_9e0.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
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
            menu_set_word_40_us2(bar,100);
            bar_set_value(bar,100);
            row=(char *)&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages->items[i].id]].is_weapon;
            if (*(int *)row) {
                int active = (unsigned char)row[4] != 0;
                if (*(int *)(row+0x6C) || active) {
                    menu_set_word_40_us2(bar,*(int *)(row+0x6C));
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
        int selection,lower;
        snd_play_from_global_bank(3,0,0);
        lower=-1;
        selection=self->next_slot-1;
        self->next_slot=selection>lower?selection:7;
    } else if (buttons&8) {
        int selection;
        snd_play_from_global_bank(3,0,0);
        selection=self->next_slot+1;
        self->next_slot=selection>7?0:selection;
    } else {
        switch (self->selected) {
        case 0: quick_select_screen_move_weapon(self,buttons); break;
        case 1: quick_select_screen_move_gadget(self,buttons); break;
        }
    }
    if (g_pad_state.buttons&12) math_ping_pong_blend_values(0,0,1,0,1);
    {
        int *color=widget_get_colors(&self->ring_cursor);
        *color=math_ping_pong_blend_values(0x60442D00,0x70FFFEED,20,0,0);
    }
    sprite_set_frame(&self->ring_cursor,(float)self->next_slot);
    return 0;
}
