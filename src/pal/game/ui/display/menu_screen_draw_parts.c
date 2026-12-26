#include "common.h"
#include "structs/ui_pal.h"







extern void F6402b823_FUN_00336320(char *a);
extern void F6402b823_FUN_00336A78(char *a);
extern void F6402b823_FUN_00335E68(char *a, int b);
extern void F6402b823_FUN_00345268(char *a);
extern void F6402b823_FUN_00345088(char *a);
extern void F6402b823_FUN_00344F98(char *a);
extern void F6402b823_FUN_00345178(char *a);
extern void F6402b823_FUN_00344938(char *a);

/* Draws the menu screen's parts when it is shown. */
void item_screen_draw_pal(UiItemScreen *menu)
{
    if (menu->enabled != 0) {
        UiLabel *label = &menu->title;

        F6402b823_FUN_00336320(&menu->back);
        F6402b823_FUN_00336320(&menu->inner);
        F6402b823_FUN_00336320(&menu->frame);
        F6402b823_FUN_00336320(&menu->border);
        F6402b823_FUN_00336A78(label);
        F6402b823_FUN_00336A78(&menu->hint);
        F6402b823_FUN_00336A78(label);
        F6402b823_FUN_00335E68(&menu->name_label, 0);
        F6402b823_FUN_00345268(menu);
        F6402b823_FUN_00345088(menu);
        F6402b823_FUN_00344F98(menu);
        F6402b823_FUN_00345178(menu);
        F6402b823_FUN_00344938(menu);
        F6402b823_FUN_00336320(&menu->cursor_frame);
    }
}


extern void *F449e2f67_FUN_003361A8(char *p);
extern char *F449e2f67_FUN_00336968(char *p);
extern void *F449e2f67_FUN_003366D0(char *p);

/* Constructs the fourteen in-place sub-records of the menu screen and returns the menu. */
char *gadget_screen_construct_pal(UiGadgetScreen *menu)
{
    F449e2f67_FUN_003361A8(&menu->back);
    F449e2f67_FUN_003361A8(&menu->inner);
    F449e2f67_FUN_003361A8(&menu->frame);
    F449e2f67_FUN_003361A8(&menu->border);
    F449e2f67_FUN_003361A8(&menu->panel);
    F449e2f67_FUN_003361A8(&menu->cursor);
    F449e2f67_FUN_00336968(&menu->title);
    F449e2f67_FUN_00336968(&menu->name_label);
    F449e2f67_FUN_003366D0(&menu->icon);
    F449e2f67_FUN_00336968(&menu->hint);
    F449e2f67_FUN_00336968(menu->group_titles);
    F449e2f67_FUN_00336968(&menu->group_titles[1]);
    F449e2f67_FUN_00336968(&menu->group_titles[2]);
    F449e2f67_FUN_00336968(&menu->group_titles[3]);
    return menu;
}


/* func_PAL_00347570, the PAL copy of func_00345490: the same C with the fields moved
 * and the text ids renumbered, plus the func_00336A30 calls, the two stores at 0x220 + 0x48 and the
 * 0.8 scale on the items at 0x310 and 0x2b8. */
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init_pal(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void widget_set_visible(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_text(void *, void *);
extern void label_set_alignment(void *, int);
extern char *GetLocalizedString(int);
extern int gadget_screen_update_pal(void *, int, void *);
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

void gadget_screen_init_pal(UiGadgetScreen *self, UiPool *owner)
{
    int scratch;
    self->pool = owner;
    if (owner) {
        int *position = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = position;
        position[1] = 0; position[2] = 0; position[3] = 0; position[0] = 0;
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
    label_init_pal(&self->hint, g_menu_hud_desc_label, owner);
    label_init_pal(self->group_titles, g_menu_hud_desc_body, owner);
    label_init_pal(&self->group_titles[1], g_selection_menu_widget_defaults_a, owner);
    label_init_pal(&self->group_titles[2], g_selection_menu_widget_defaults_b, owner);
    label_init_pal(&self->group_titles[3], g_selection_menu_widget_defaults_c, owner);
    label_init_pal(&self->title, g_menu_hud_desc_title, owner);
    label_init_pal(&self->name_label, g_menu_hud_label_desc_alt, owner);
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
    label_set_text(&self->title, GetLocalizedString(0xb63));
    self->name[0] = 0;
    label_set_text(&self->name_label, self->name);
    self->selected = 0;
    label_set_text(self->group_titles, GetLocalizedString(0xb60));
    label_set_text(&self->hint, GetLocalizedString(0xb6c));
    label_set_alignment(self->group_titles, 0);
    label_set_alignment(&self->hint, 2);
    {
        UiLabel *label = &self->name_label;
        label->fits = 1;
        label->max_width = 0x78;
    }
    widget_set_scale(self->group_titles, 0.8f, 0.8f, 0.0f, 0.0f);
    widget_set_scale(&self->hint, 0.8f, 0.8f, 0.0f, 0.0f);
    label_set_text(&self->group_titles[1], GetLocalizedString(0xb68));
    label_set_text(&self->group_titles[2], GetLocalizedString(0xb69));
    label_set_text(&self->group_titles[3], GetLocalizedString(0xb6b));
    gadget_screen_update_pal(self, 0, &scratch);
}
