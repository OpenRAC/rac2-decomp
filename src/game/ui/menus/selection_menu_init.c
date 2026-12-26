#include "common.h"
#include "structs/ui.h"

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void widget_set_visible(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_text(void *, void *);
extern char *GetLocalizedString(int);
extern int gadget_screen_update(void *, int, void *);
extern UiState *g_ui[] __attribute__((sda));
extern char g_menu_widget_desc_first[];
extern char g_menu_widget_desc_second[];
extern char g_menu_widget_desc_third[];
extern char g_menu_widget_desc_fourth[];
extern char g_menu_frame_desc[];
extern char g_menu_panel_desc[];
extern char g_menu_hud_desc_label[];
extern char g_menu_hud_desc_body[];
extern char g_selection_menu_widget_defaults_a[];
extern char g_selection_menu_widget_defaults_b[];
extern char g_selection_menu_widget_defaults_c[];
extern char g_menu_hud_desc_title[];
extern char g_menu_hud_label_desc_alt[];
extern char g_menu_icon_desc[];

/* Sets up the selection menu: creates its text and picture widgets, gives them colors and labels, then lays them out. */
void gadget_screen_init(UiGadgetScreen *self, UiPool *owner)
{
    int unusedResult;
    self->pool = owner;
    if (owner) {
        int *block = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
    }
    self->enabled = 1;
    (self->position)[0] = 250.0f;
    (self->position)[1] = 207.0f;
    sprite_init((char *)self + 0x0, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    sprite_init(&self->border, g_menu_widget_desc_fourth, owner);
    sprite_init(&self->panel, g_menu_frame_desc, owner);
    sprite_init(&self->cursor, g_menu_panel_desc, owner);
    label_init(&self->hint, g_menu_hud_desc_label, owner);
    label_init(self->group_titles, g_menu_hud_desc_body, owner);
    label_init(&self->group_titles[1], g_selection_menu_widget_defaults_a, owner);
    label_init(&self->group_titles[2], g_selection_menu_widget_defaults_b, owner);
    label_init(&self->group_titles[3], g_selection_menu_widget_defaults_c, owner);
    label_init(&self->title, g_menu_hud_desc_title, owner);
    label_init(&self->name_label, g_menu_hud_label_desc_alt, owner);
    *widget_get_colors((char *)self + 0x0) = 0x60442d00;
    *widget_get_colors(&self->frame) = 0x55f0c070;
    *widget_get_colors(&self->border) = 0x55f0c070;
    *widget_get_colors(&self->panel) = 0x55f0c070;
    *widget_get_colors(&self->cursor) = 0x70fffeed;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(self->group_titles) = 0x80f0f0f0;
    *widget_get_colors(&self->hint) = 0x80f0f0f0;
    *widget_get_colors(&self->group_titles[1]) = 0x80f0f0f0;
    *widget_get_colors(&self->group_titles[2]) = 0x80f0f0f0;
    *widget_get_colors(&self->group_titles[3]) = 0x80f0f0f0;
    sprite_set_image((char *)self + 0x0, g_ui[0]->images, 0x59);
    sprite_set_image(&self->frame, g_ui[0]->images, 0x5b);
    sprite_set_image(&self->border, g_ui[0]->images, 0x5c);
    sprite_set_image(&self->panel, g_ui[0]->images, 0x5d);
    sprite_set_image(&self->cursor, g_ui[0]->images, 0x5e);
    sprite_set_image(&self->inner, g_ui[0]->images, 0x5a);
    widget_set_visible(&self->cursor, 0);
    self->column = 0;
    self->row = 0;
    self->group = 0;
    icon_init(&self->icon, g_menu_icon_desc, owner);
    *widget_get_colors(&self->icon) = 0x60f0f0b0;
    widget_set_scale(&self->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->title) = 0x80f0f0f0;
    *widget_get_colors(&self->name_label) = 0x80f0f0f0;
    label_set_text(&self->title, GetLocalizedString(0x2d52));
    self->name[0] = 0;
    label_set_text(&self->name_label, self->name);
    self->selected = 0;
    label_set_text(self->group_titles, GetLocalizedString(0x2d4f));
    label_set_text(&self->hint, GetLocalizedString(0x2d5b));
    label_set_text(&self->group_titles[1], GetLocalizedString(0x2d57));
    label_set_text(&self->group_titles[2], GetLocalizedString(0x2d58));
    label_set_text(&self->group_titles[3], GetLocalizedString(0x2d5a));
    gadget_screen_update(self, 0, &unusedResult);
}
