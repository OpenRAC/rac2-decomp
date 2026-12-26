#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_003400E0, the USA v2.00 copy of func_0033F218. */
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, char *, void *);
extern void label_init_us2(void *, char *, void *);
extern void icon_init(void *, char *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern unsigned int *widget_get_colors(void *);
extern float *widget_get_scale(void *);
extern void widget_share_scale(void *, void *);
extern void sprite_set_image(void *, char *, int);
extern void widget_set_visible(void *, int);
extern int sprintf(char *, char *, ...);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, unsigned int);
extern void bar_init(void *, int, int, char *, void *);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_us2(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, unsigned int, unsigned int);
extern void bar_set_other_colors(void *, unsigned int, unsigned int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern int radial_menu_update_us2(void *, int);
extern UiState *g_ui;
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[];
extern char g_menu_backdrop_desc[], g_radial_menu_hud_desc_first[], g_menu_hud_desc_body[], g_radial_menu_hud_desc_second[], g_radial_menu_hud_desc_third[];
extern char g_menu_frame_desc[], g_menu_panel_desc[], g_menu_extra_widget_desc[], g_menu_icon_desc[];
extern char g_ammo_bolt_widget_desc_first[], g_ammo_bolt_widget_desc_second[], g_ammo_bolt_widget_desc_third[], g_str_ammo_bolt_name_format_first[], g_str_ammo_bolt_name_format_second[];
extern char g_menu_hud_desc_title[], g_menu_hud_label_desc_alt[], g_menu_bar_desc[];
extern unsigned int g_radial_menu_field_data_first __attribute__((sda));
extern unsigned int g_radial_menu_field_data_second __attribute__((sda));

/* Initializes the menu's named widgets, resource IDs, colors and radial entries. */
void radial_menu_init_us2(UiQuickSelectScreen *self, UiPool *owner)
{
    char name[16];
    int i;
    int j;
    /* the widgets the last part of the function sets up are reached from here */
    char *base = (char *)&self->ring_slots[1].base.visible_is_shared;
    char *widget;
    self->pool = owner;
    if (owner) {
        int *allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    self->enabled = 1;
    (self->position)[0] = 250.0f;
    (self->position)[1] = 200.0f;
    self->column = 0;
    self->row = 0;
    self->selected = 0;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    sprite_init(&self->border, g_menu_widget_desc_fourth, owner);
    sprite_init(&self->backdrop, g_menu_backdrop_desc, owner);
    label_init_us2(&self->left_hint, g_radial_menu_hud_desc_first, owner);
    label_init_us2(&self->right_hint, g_menu_hud_desc_body, owner);
    label_init_us2(&self->first_arrow, g_radial_menu_hud_desc_second, owner);
    label_init_us2(&self->second_arrow, g_radial_menu_hud_desc_third, owner);
    sprite_init(&self->panel, g_menu_frame_desc, owner);
    sprite_init(&self->name_panel, g_menu_panel_desc, owner);
    sprite_init(&self->cursor, g_menu_extra_widget_desc, owner);
    icon_init(&self->icon, g_menu_icon_desc, owner);
    widget_set_scale(&self->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(&self->frame) = 0x55F0C070;
    *widget_get_colors(&self->backdrop) = 0x60241700;
    *widget_get_colors(&self->border) = 0x55F0C070;
    *widget_get_colors(&self->panel) = 0x55F0C070;
    *widget_get_colors(&self->name_panel) = 0x55F0C070;
    *widget_get_colors(&self->cursor) = 0x70FFFEED;
    *widget_get_colors(&self->icon) = 0x60F0F0B0;
    *widget_get_colors(&self->left_hint) = 0x80F0F0F0;
    *widget_get_colors(&self->right_hint) = 0x80F0F0F0;
    *widget_get_colors(&self->first_arrow) = 0x80F0F0F0;
    *widget_get_colors(&self->second_arrow) = 0x80F0F0F0;
    sprite_set_image(&self->back, g_ui->images, 99);
    sprite_set_image(&self->inner, g_ui->images, 100);
    sprite_set_image(&self->backdrop, g_ui->images, 41);
    sprite_set_image(&self->frame, g_ui->images, 102);
    sprite_set_image(&self->border, g_ui->images, 101);
    sprite_set_image(&self->panel, g_ui->images, 93);
    sprite_set_image(&self->name_panel, g_ui->images, 35);
    sprite_set_image(&self->cursor, g_ui->images, 94);
    sprite_init(&self->ring_back, g_ammo_bolt_widget_desc_first, owner);
    sprite_set_image(&self->ring_back, g_ui->images, 7);
    widget_set_scale(&self->ring_back, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&self->ring_back, 125.0f, 208.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->ring_back) = 0x60442D00;
    sprite_init(&self->ring_frame, g_ammo_bolt_widget_desc_second, owner);
    sprite_set_image(&self->ring_frame, g_ui->images, 6);
    widget_set_scale(&self->ring_frame, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&self->ring_frame, 125.0f, 208.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->ring_frame) = 0x55F0C070;
    sprite_init(&self->ring_cursor, g_ammo_bolt_widget_desc_third, owner);
    sprite_set_image(&self->ring_cursor, g_ui->images, 16);
    widget_set_position(&self->ring_cursor, 125.0f, 208.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->ring_cursor) = 0x80FFDE8D;
    widget_set_visible(&self->ring_cursor, 1);
    self->next_slot = 0;
    for (i = 0; i < 8; i++) {
        float angle, x;
        UiSprite *entry;
        UiIcon *icon;
        unsigned int panel_color = 0x60442D00;
        unsigned int icon_color = 0x60F0F0B0;
        sprintf(name, g_str_ammo_bolt_name_format_first, i);
        entry = &self->ring_slots[i];
        sprite_init(entry, name, owner);
        sprite_set_image(entry, g_ui->images, i + 8);
        widget_set_scale(entry, 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(entry, (self->position)[0] + 113.0f,
            (self->position)[1] + -72.0f, 0.0f, 0.0f);
        *widget_get_colors(entry) = panel_color;
        sprintf(name, g_str_ammo_bolt_name_format_second, i);
        icon = &self->ring_icons[i];
        icon_init(icon, name, owner);
        widget_set_visible(icon, 0);
        angle = FastAddRotations(((float)i + (float)i) * 0.3926990926f - 3.141592741f, 1.570796371f);
        x = (float)((int)(FastCos(angle) * 82.13999939f) + 348);
        widget_set_position(icon, x,
            (float)((int)(FastSin(angle) * 76.44200134f) + 109), 0.0f, 0.0f);
        widget_set_scale(icon, 32.0f, 32.0f, 0.0f, 0.0f);
        *widget_get_colors(icon) = icon_color;
    }
    for (j = 1; j < 8; j++) {
        widget_share_scale(&self->ring_slots[j], widget_get_scale(base + (0x340 - 0x3B0)));
        widget_share_scale(&self->ring_icons[j], widget_get_scale(base + (0x5EC - 0x3B0)));
    }
    widget_share_scale((base + (0x2A8 - 0x3B0)), widget_get_scale(base + (0x340 - 0x3B0)));
    widget = base + (0x828 - 0x3B0);
    label_init_us2(widget, g_menu_hud_desc_title, owner);
    *(int *)(widget + 0x54) = 0;
    label_init_us2(base + (0x880 - 0x3B0), g_menu_hud_label_desc_alt, owner);
    *widget_get_colors(base + (0x828 - 0x3B0)) = 0x80F0F0F0;
    *widget_get_colors(base + (0x880 - 0x3B0)) = 0x80F0F0F0;
    label_set_text(base + (0x828 - 0x3B0), GetLocalizedString(0x2BE9));
    self->name[0] = 0;
    label_set_text(base + (0x880 - 0x3B0), (unsigned int)(base + (0xA78 - 0x3B0)));
    label_set_text(base + (0x8D8 - 0x3B0), GetLocalizedString(0x2BF1));
    label_set_text((base + (0x930 - 0x3B0)), GetLocalizedString(0x2BE5));
    label_set_text((base + (0x988 - 0x3B0)), g_radial_menu_field_data_first);
    label_set_text((base + (0x9E0 - 0x3B0)), g_radial_menu_field_data_second);
    widget_set_scale((base + (0x988 - 0x3B0)), 1.25f, 1.25f, 0.0f, 0.0f);
    widget_set_scale((base + (0x9E0 - 0x3B0)), 1.25f, 1.25f, 0.0f, 0.0f);
    bar_init(base + (0x260 - 0x3B0), 32, 0, g_menu_bar_desc, owner);
    bar_set_height(base + (0x260 - 0x3B0), 5);
    menu_set_word_40_us2(base + (0x260 - 0x3B0), 100);
    bar_set_value(base + (0x260 - 0x3B0), 0);
    bar_set_fill_colors(base + (0x260 - 0x3B0), 0x6049C1FF, 0x60001EFF);
    bar_set_other_colors(base + (0x260 - 0x3B0), 0x50F0C070, 0x50F0C070);
    bar_set_back_color(base + (0x260 - 0x3B0), 0x80000000);
    bar_set_unk_38(base + (0x260 - 0x3B0), 0);
    radial_menu_update_us2(self, 0);
}
