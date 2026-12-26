#include "common.h"
#include "structs/ui_pal.h"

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

/* Draws the radial menu: the backdrop, the text widgets, both item grids, the eight entries and icons and the cursor (PAL). */
void quick_select_screen_draw_pal(UiQuickSelectScreen *self)
{
    UiSprite *highlight;
    UiSprite *arrow_a;
    UiSprite *arrow_b;
    char *entry, *icon;
    UiSprite *cursor;
    char *entry_slot, *icon_slot;
    int i, j;
    float *scale;
    int *color;
    if (self->enabled) {
        if (g_menu_input_flags[0]&0xF000) math_ping_pong_blend_values_pal(0,0,1,1,1);
        highlight=&self->cursor; arrow_a=&self->ring_back; arrow_b=&self->ring_frame;
        color=widget_get_colors(highlight);
        cursor=&self->ring_cursor;
        *color=math_ping_pong_blend_values_pal(0x60442D00,0x70FFFEED,20,1,0);
        entry=self->ring_slots;
        sprite_draw(&self->back);
        entry_slot=&self->ring_slots[0].base.vtable;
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
        sprite_draw(highlight);sprite_draw(arrow_a);sprite_draw(arrow_b);
        scale=widget_get_scale(arrow_a); *scale=-*scale;
        scale=widget_get_scale(arrow_b); *scale=-*scale;
        sprite_draw(arrow_a);sprite_draw(arrow_b);
        scale=widget_get_scale(arrow_a); *scale=-*scale;
        scale=widget_get_scale(arrow_b); *scale=-*scale;
        for(i=7;i>=0;i--,entry+=0x4C,entry_slot+=0x4C) {
            DrawMethod *m=*(DrawMethod **)entry_slot;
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
