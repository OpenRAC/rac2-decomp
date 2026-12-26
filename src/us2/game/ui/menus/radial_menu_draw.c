#include "common.h"
#include "structs/ui_us2.h"

extern int g_menu_input_flags[];
extern UiState *g_ui[] __attribute__((sda));
extern int math_ping_pong_blend_values(int, int, int, int, int);
extern int *widget_get_colors(void *);
extern float *widget_get_scale(void *);
extern void sprite_draw(void *);
extern void label_draw_us2(void *);
extern void widget_set_visible(void *, int);
extern void quick_select_screen_draw_gadget_grid(void *);
extern void quick_select_screen_draw_weapon_grid_us2(void *);
extern void radial_menu_layout_items(void *, int, int, int);
typedef struct {
    char reserved00[8];
    short adjustment;
    short reserved0A;
    void (*draw)(void *);
} DrawMethod;

/* Draws the radial menu with its eight item slots and eight icons, when the menu is open (USA v2.00 layout). */
void quick_select_screen_draw_us2(UiQuickSelectScreen *self)
{
    UiSprite *highlight;
    UiSprite *arrow_left;
    UiSprite *arrow_right;
    char *entry, *icon;
    UiSprite *cursor;
    char *slot, *icon_slot;
    int i, j;
    float *scale;
    int *color;
    if (self->enabled) {
        if (g_menu_input_flags[0]&0xF000) math_ping_pong_blend_values(0,0,1,1,1);
        highlight=&self->cursor; arrow_left=&self->ring_back; arrow_right=&self->ring_frame;
        color=widget_get_colors(highlight);
        cursor=&self->ring_cursor;
        *color=math_ping_pong_blend_values(0x60442D00,0x70FFFEED,20,1,0);
        entry=self->ring_slots;
        sprite_draw(&self->back);
        slot=&self->ring_slots[0].base.vtable;
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        sprite_draw(&self->border);
        label_draw_us2(&self->title);
        label_draw_us2(&self->left_hint);
        label_draw_us2(&self->right_hint);
        label_draw_us2(&self->first_arrow);
        label_draw_us2(&self->second_arrow);
        widget_set_visible(&self->name_label,0);
        quick_select_screen_draw_gadget_grid(self);
        quick_select_screen_draw_weapon_grid_us2(self);
        sprite_draw(highlight);sprite_draw(arrow_left);sprite_draw(arrow_right);
        scale=widget_get_scale(arrow_left); *scale=-*scale;
        scale=widget_get_scale(arrow_right); *scale=-*scale;
        sprite_draw(arrow_left);sprite_draw(arrow_right);
        scale=widget_get_scale(arrow_left); *scale=-*scale;
        scale=widget_get_scale(arrow_right); *scale=-*scale;
        for(i=7;i>=0;i--,entry+=0x4C,slot+=0x4C) {
            DrawMethod *m=*(DrawMethod **)slot;
            m->draw(entry+m->adjustment);
        }
        icon=self->ring_icons;icon_slot=&self->ring_icons[0].base.vtable;
        for(j=7;j>=0;j--,icon+=0x3C,icon_slot+=0x3C) {
            DrawMethod *m=*(DrawMethod **)icon_slot;
            m->draw(icon+m->adjustment);
        }
        sprite_draw(cursor);
        *widget_get_colors(cursor)=0x80FFDE8D;
        radial_menu_layout_items(&g_ui[0]->hud,0xF3,0x2B,0x70);
    }
}
