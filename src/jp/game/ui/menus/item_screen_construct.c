#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/text.h"
#include "globals/grid_menu_cursor_cells.h"

/* Sets up the fourteen parts of the grid menu before they are filled in. */
char *item_screen_construct_jp(UiItemScreen *menu)
{
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    sprite_construct(&menu->border);
    sprite_construct(&menu->cursor);
    sprite_construct(&menu->cursor_frame);
    label_construct(&menu->title);
    label_construct(&menu->name_label);
    icon_construct(&menu->icon);
    label_construct(&menu->hint);
    label_construct(&menu->status);
    label_construct(menu->counters);
    label_construct(&menu->counters[1]);
    label_construct(&menu->counters[2]);
    return menu;
}

extern int *ui_use_cell(int, int);
extern void label_init_jp(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_set_alignment(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_text(void *, int);
extern int item_screen_update_jp();
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_frame_desc[], g_menu_panel_desc[];
extern char g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[], g_menu_hud_desc_body[], g_grid_menu_widget_defaults[];
extern char g_menu_hud_desc_title[], g_menu_hud_label_desc_alt[], g_menu_icon_desc[];
extern UiState *g_ui[] __attribute__((sda));

/* Builds the grid menu: allocates its position, creates and colors the widgets, sets their texts and
   picks the first cell. */
void item_screen_init_jp(UiItemScreen *self, UiPool *owner)
{
    int *allocation;

    self->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    self->enabled = 1;
    self->position[0] = 250.0f;
    self->position[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    sprite_init(&self->border, g_menu_widget_desc_fourth, owner);
    sprite_init(&self->cursor, g_menu_frame_desc, owner);
    sprite_init(&self->cursor_frame, g_menu_panel_desc, owner);
    label_init_jp(self->counters, g_info_panel_count_desc_first, owner);
    label_init_jp(&self->counters[1], g_info_panel_count_desc_second, owner);
    label_init_jp(&self->counters[2], g_info_panel_count_desc_third, owner);
    label_init_jp(&self->hint, g_menu_hud_desc_body, owner);
    label_init_jp(&self->status, g_grid_menu_widget_defaults, owner);
    label_init_jp(&self->title, g_menu_hud_desc_title, owner);
    label_init_jp(&self->name_label, g_menu_hud_label_desc_alt, owner);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(&self->frame) = 0x55F0C070;
    *widget_get_colors(&self->border) = 0x55F0C070;
    *widget_get_colors(&self->cursor_frame) = 0x70FFFEED;
    *widget_get_colors(&self->cursor) = 0x55F0C070;
    *widget_get_colors(&self->hint) = 0x80F0F0F0;
    *widget_get_colors(&self->status) = 0x80F0F0F0;
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    *widget_get_colors(self->counters) = 0x80F0F0F0;
    *widget_get_colors(&self->counters[1]) = 0x80F0F0F0;
    *widget_get_colors(&self->counters[2]) = 0x80F0F0F0;
    label_set_alignment(&self->hint, 0);
    label_set_alignment(&self->status, 1);
    widget_set_scale(&self->status, 0.9f, 0.9f, 0.0f, 0.0f);
    sprite_set_image(&self->back, g_ui[0]->images, 0x9E);
    sprite_set_image(&self->inner, g_ui[0]->images, 0x9F);
    sprite_set_image(&self->frame, g_ui[0]->images, 0xA0);
    sprite_set_image(&self->border, g_ui[0]->images, 0xA1);
    sprite_set_image(&self->cursor, g_ui[0]->images, 0x5D);
    sprite_set_image(&self->cursor_frame, g_ui[0]->images, 0x5E);
    self->column = 0;
    self->row = 0;
    self->group = 3;
    icon_init(&self->icon, g_menu_icon_desc, owner);
    *widget_get_colors(&self->icon) = 0x60F0F0B0;
    widget_set_scale(&self->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    label_set_text(&self->title, GetLocalizedString(TEXT_ITEMS));
    label_set_text(&self->name_label, GetLocalizedString(TEXT_HEAD_ITEMS));
    label_set_text(self->counters, self->counter_texts);
    label_set_text(&self->counters[1], self->counter_texts[1]);
    label_set_text(&self->counters[2], self->counter_texts[2]);
    label_set_alignment(self->counters, 0);
    label_set_alignment(&self->counters[1], 0);
    label_set_alignment(&self->counters[2], 0);
    self->selected = 0;
    label_set_text(&self->hint, GetLocalizedString(TEXT_EXIT));
    item_screen_update_jp(self, 0);
}
