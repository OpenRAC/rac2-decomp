#include "common.h"
#include "structs/ui_pal.h"

/* Draws the active menu, including eight widgets of each virtual-draw layout.
 * This unit disables GCSE to retain the two loops' separate cursor setup. */
extern int g_menu_input_flags[];
extern UiState *g_ui[] __attribute__((sda));
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern int *widget_get_colors(void *);
extern float *widget_get_scale(void *);
extern void sprite_draw(void *);
extern void label_draw_pal(void *);
extern void widget_set_visible(void *, int);
extern void quick_select_screen_draw_gadget_grid(void *);
extern void quick_select_screen_draw_weapon_grid_pal(void *);
extern void radial_menu_layout_items(void *, int, int, int);
typedef struct {
    char reserved00[8];
    short adjustment;
    short reserved0A;
    void (*draw)(void *);
} DrawMethod;
/* Draws the radial menu with its eight item slots and eight icons, when the menu is open. */
void quick_select_screen_draw_pal(UiQuickSelectScreen *self)
{
    UiSprite *widget214;
    UiSprite *widget2A8;
    UiSprite *widget2F4;
    char *recordCursor, *iconCursor;
    UiSprite *cursorWidget;
    char *recordMethodSlot, *iconMethodSlot;
    int i, j;
    float *pos;
    int *color;
    if (self->enabled) {
        if (g_menu_input_flags[0]&0xF000) math_ping_pong_blend_values_pal(0,0,1,1,1);
        widget214=&self->cursor; widget2A8=&self->ring_back; widget2F4=&self->ring_frame;
        color=widget_get_colors(widget214);
        cursorWidget=&self->ring_cursor;
        *color=math_ping_pong_blend_values_pal(0x60442D00,0x70FFFEED,20,1,0);
        recordCursor=self->ring_slots;
        sprite_draw(&self->back);
        recordMethodSlot=&self->ring_slots[0].base.vtable;
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        sprite_draw(&self->border);
        label_draw_pal(&self->title);
        label_draw_pal(&self->left_hint);
        label_draw_pal(&self->right_hint);
        label_draw_pal(&self->first_arrow);
        label_draw_pal(&self->second_arrow);
        widget_set_visible(&self->name_label,0);
        quick_select_screen_draw_gadget_grid(self);
        quick_select_screen_draw_weapon_grid_pal(self);
        sprite_draw(widget214);sprite_draw(widget2A8);sprite_draw(widget2F4);
        pos=widget_get_scale(widget2A8); *pos=-*pos;
        pos=widget_get_scale(widget2F4); *pos=-*pos;
        sprite_draw(widget2A8);sprite_draw(widget2F4);
        pos=widget_get_scale(widget2A8); *pos=-*pos;
        pos=widget_get_scale(widget2F4); *pos=-*pos;
        for(i=7;i>=0;i--,recordCursor+=0x4C,recordMethodSlot+=0x4C) {
            DrawMethod *method=*(DrawMethod **)recordMethodSlot;
            method->draw(recordCursor+method->adjustment);
        }
        iconCursor=self->ring_icons;iconMethodSlot=&self->ring_icons[0].base.vtable;
        for(j=7;j>=0;j--,iconCursor+=0x3C,iconMethodSlot+=0x3C) {
            DrawMethod *method=*(DrawMethod **)iconMethodSlot;
            method->draw(iconCursor+method->adjustment);
        }
        sprite_draw(cursorWidget);
        *widget_get_colors(cursorWidget)=0x80FFDE8D;
        radial_menu_layout_items(&g_ui[0]->hud,0xF3,0x2B,0x70);
    }
}
