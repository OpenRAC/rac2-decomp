#include "common.h"
#include "structs/ui.h"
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
extern void bar_set_max(void *, int);
extern void bar_set_value(void *, int);
extern int snd_play_from_global_bank(int, int, void *);
extern void quick_select_screen_move_weapon(void *, int);
extern void quick_select_screen_move_gadget(void *, int);
extern unsigned int math_ping_pong_blend_values(unsigned int, unsigned int, int, int, int);
extern void sprite_set_frame(void *, float);
/* Updates the eight item rows, their colors and the current menu selection. */
int quick_select_screen_update(UiQuickSelectScreen *self, int buttons)
{
    Pair offset0, offsetE4, offset130, offset4C, offset828, offset900, offset8B8, offset948, offset990, offsetCursor;
    MenuColor firstColor, secondColor, textColor;
    int i;
    char *child;
    memset(&offset0,0,8);
    memset(&offsetE4,0,8);
    memset(&offset130,0,8);
    memset(&offset4C,0,8);
    offset828 = g_radial_menu_pos_first[0];
    offset900 = g_radial_menu_pos_second[0];
    offset8B8 = g_radial_menu_pos_third[0];
    offset948 = g_radial_menu_pos_fourth[0];
    offset990 = g_radial_menu_pos_fifth[0];
    widget_set_position((char *)self + 0x0, offset0.x + ((Pair *)self->position)->x, offset0.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->inner, offset4C.x + ((Pair *)self->position)->x, offset4C.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->frame, offsetE4.x + ((Pair *)self->position)->x, offsetE4.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->border, offset130.x + ((Pair *)self->position)->x, offset130.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->title, offset828.x + ((Pair *)self->position)->x, offset828.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->left_hint, offset8B8.x + ((Pair *)self->position)->x, offset8B8.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->right_hint, offset900.x + ((Pair *)self->position)->x, offset900.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->first_arrow, offset948.x + ((Pair *)self->position)->x, offset948.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->second_arrow, offset990.x + ((Pair *)self->position)->x, offset990.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    offsetCursor=g_radial_menu_cursor_pos[0];
    widget_set_position(&self->ring_back, offsetCursor.x + ((Pair *)self->position)->x, offsetCursor.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->ring_frame, offsetCursor.x + ((Pair *)self->position)->x, offsetCursor.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    widget_set_position(&self->ring_cursor, offsetCursor.x + ((Pair *)self->position)->x, offsetCursor.y + ((Pair *)self->position)->y, 0.0f, 0.0f);
    if (g_radial_menu_pages) {
        int resourceOffset;
        i=0;
        resourceOffset = 0x36F28;
        for (child = self->ring_icons; i < 8; child += 0x3C, i++) {
            char *bar, *row;
            if (!g_radial_menu_pages->items[i].value) widget_set_visible(child,0);
            else {
                widget_set_visible(child,1);
                icon_set(child,g_radial_menu_pages->items[i].value,0);
            }
            bar=menu_return_object_unchanged((char *)g_ui+resourceOffset)+i*0x48;
            widget_set_visible(bar,0);
            firstColor.value = 0;
            secondColor.value = 0;
            textColor.value = 0;
            shop_choose_item_colors(g_radial_menu_pages->items[i].id,&firstColor.value,&secondColor.value,&textColor.value);
            {
                int *primary = widget_get_colors(child);
                *primary = (*primary & 0xFF000000) | (textColor.value & 0xFFFFFF);
            }
            bar=menu_return_object_unchanged((char *)g_ui+resourceOffset)+i*0x48;
            widget_set_visible(bar,1);
            bar_set_fill_colors(bar,firstColor.value,secondColor.value);
            bar_set_max(bar,100);
            bar_set_value(bar,100);
            row=(char *)&g_weapon_table[g_item_slot_to_record[g_radial_menu_pages->items[i].id]].is_weapon;
            if (*(int *)row) {
                int active = (unsigned char)row[4] != 0;
                if (*(int *)(row+0x6C) || active) {
                    bar_set_max(bar,*(int *)(row+0x6C));
                    {
                        int *secondary = widget_get_colors(child);
                        *secondary = (*secondary & 0xFF000000) | (textColor.value & 0xFFFFFF);
                    }
                    if (g_weapon_table[g_item_slot_to_record[g_radial_menu_pages->items[i].id]].xp_next>0)
                        bar_set_value(bar,g_help_entry_state[g_radial_menu_pages->items[i].id]>>5);
                }
            }
        }
    }
    if (buttons&4) {
        int v,lower;
        snd_play_from_global_bank(3,0,0);
        lower=-1;
        v=self->next_slot-1;
        self->next_slot=v>lower?v:7;
    } else if (buttons&8) {
        int v;
        snd_play_from_global_bank(3,0,0);
        v=self->next_slot+1;
        self->next_slot=v>7?0:v;
    } else {
        switch (self->selected) {
        case 0: quick_select_screen_move_weapon(self,buttons); break;
        case 1: quick_select_screen_move_gadget(self,buttons); break;
        }
    }
    if (g_pad_state.buttons&12) math_ping_pong_blend_values(0,0,1,0,1);
    {
        int *p=widget_get_colors(&self->ring_cursor);
        *p=math_ping_pong_blend_values(0x60442D00,0x70FFFEED,20,0,0);
    }
    sprite_set_frame(&self->ring_cursor,(float)self->next_slot);
    return 0;
}
