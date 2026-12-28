#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/text.h"

extern void label_draw_kr(struct UiLabel *label);

/* Draws the grid menu: its parts, the four mode pages and the labels, when it is active. */
void item_screen_draw_kr(UiItemScreen *menu)
{
    if (menu->enabled != 0) {
        UiLabel *titleLabel = &menu->title;

        sprite_draw(&menu->back);
        sprite_draw(&menu->inner);
        sprite_draw(&menu->frame);
        sprite_draw(&menu->border);
        label_draw_kr(titleLabel);
        label_draw_kr(&menu->hint);
        label_draw_kr(titleLabel);
        widget_set_visible(&menu->name_label, 0);
        item_grid_draw_first_mode_kr(menu);
        item_grid_draw_second_mode_kr(menu);
        item_grid_draw_third_mode_kr(menu);
        item_grid_draw_fourth_mode_kr(menu);
        item_screen_update_labels_kr(menu);
        sprite_draw(&menu->cursor_frame);
    }
}

/* Sets up the parts of the selection menu before they are filled in. */
char *gadget_screen_construct_kr(UiGadgetScreen *menu)
{
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    sprite_construct(&menu->border);
    sprite_construct(&menu->panel);
    sprite_construct(&menu->cursor);
    label_construct(&menu->title);
    label_construct(&menu->name_label);
    icon_construct(&menu->icon);
    label_construct(&menu->hint);
    label_construct(menu->group_titles);
    label_construct(&menu->group_titles[1]);
    label_construct(&menu->group_titles[2]);
    label_construct(&menu->group_titles[3]);
    return menu;
}

/* The Korean copy of gadget_screen_init. */
extern int *ui_use_cell(int, int);
extern void label_init_kr(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void widget_set_visible(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_text(void *, void *);
extern void label_set_alignment(void *, int);
extern int gadget_screen_update_kr(void *, int, void *);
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

void gadget_screen_init_kr(UiGadgetScreen *self, UiPool *owner)
{
    int scratch;
    self->pool = owner;
    if (owner) {
        int *block = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
    }
    self->enabled = 1;
    self->position[0] = 250.0f;
    self->position[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    sprite_init(&self->border, g_menu_widget_desc_fourth, owner);
    sprite_init(&self->panel, g_menu_frame_desc, owner);
    sprite_init(&self->cursor, g_menu_panel_desc, owner);
    label_init_kr(&self->hint, g_menu_hud_desc_label, owner);
    label_init_kr(self->group_titles, g_menu_hud_desc_body, owner);
    label_init_kr(&self->group_titles[1], g_selection_menu_widget_defaults_a, owner);
    label_init_kr(&self->group_titles[2], g_selection_menu_widget_defaults_b, owner);
    label_init_kr(&self->group_titles[3], g_selection_menu_widget_defaults_c, owner);
    label_init_kr(&self->title, g_menu_hud_desc_title, owner);
    label_init_kr(&self->name_label, g_menu_hud_label_desc_alt, owner);
    *widget_get_colors(&self->back) = 0x60442d00;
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
    sprite_set_image(&self->back, g_ui[0]->images, 0x59);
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
    label_set_text(&self->title, GetLocalizedString(TEXT_GADGETS));
    self->name[0] = 0;
    label_set_text(&self->name_label, self->name);
    self->selected = 0;
    label_set_text(self->group_titles, GetLocalizedString(TEXT_EXIT));
    label_set_text(&self->hint, GetLocalizedString(TEXT_EQUIP));
    label_set_alignment(self->group_titles, 1);
    label_set_alignment(&self->hint, 1);
    label_set_text(&self->group_titles[1], GetLocalizedString(TEXT_HAND_ITEMS));
    label_set_text(&self->group_titles[2], GetLocalizedString(TEXT_BACK_PACKS));
    label_set_text(&self->group_titles[3], GetLocalizedString(TEXT_FOOT_ITEMS));
    gadget_screen_update_kr(self, 0, &scratch);
}
