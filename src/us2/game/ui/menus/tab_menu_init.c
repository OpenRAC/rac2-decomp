#include "include_asm.h"
#include "common.h"
#include "structs/ui_us2.h"
extern void *memset(s8 *, s32, s32);
extern char *GetLocalizedString(s32);
extern s32 *widget_get_colors(s8 *);
extern void widget_set_scale(s8 *, f32, f32, f32, f32);
extern void sprite_init(s8 *, s8 *, s8 *);
extern void sprite_set_image(s8 *, s32, s32);
extern void sprite_set_frame(s8 *, f32);
extern void icon_init(s8 *, s8 *, s8 *);
extern void icon_set(s8 *, s32, s32);
extern void label_init(s8 *, s8 *, s8 *);
extern void label_set_text(s8 *, s32);
extern s8 *ui_use_cell(s32, s32);
extern void *pool_alloc_cell(s8 *);
extern void option_list_init(s8 *, s8 *);
extern UiState *g_ui;
extern s8 g_menu_widget_desc_first[];
extern s8 g_menu_widget_desc_second[];
extern s8 g_menu_widget_desc_third[];
extern s8 g_menu_widget_desc_fourth[];
extern s8 g_menu_hud_label_desc[];
extern s8 g_menu_frame_desc[];
extern s8 g_menu_small_icon_desc[];

/* Sets up the widgets, position and colors of a tab menu (USA v2.00 layout). */
void tab_screen_init_us2(UiTabScreen *menu, UiPool *owner) {
    s8 *position;
    UiSprite *widget_98;
    UiSprite *widget_4c;
    UiSprite *widget_e4;
    UiSprite *frame;
    UiIcon *icon;
    UiLabel *label;

    menu->pool = owner;
    if (owner != 0) {
        position = ui_use_cell(0x10, pool_alloc_cell(owner));
        menu->position = position;
        (*(s32 *)((s8 *)(position) + (4))) = 0;
        (*(s32 *)((s8 *)(position) + (8))) = 0;
        (*(s32 *)((s8 *)(position) + (0xC))) = 0;
        (*(s32 *)((s8 *)(position) + (0))) = 0;
    }
    (menu->enabled) = 1;
    (*(f32 *)((s8 *)(menu->position) + (0))) = 251.0f;
    widget_98 = &menu->inner;
    widget_4c = &menu->frame;
    widget_e4 = &menu->border;
    (*(f32 *)((s8 *)(menu->position) + (4))) = 170.0f;
    frame = &menu->cursor;
    sprite_init(&menu->back, g_menu_widget_desc_first, owner);
    icon = &menu->icon;
    label = &menu->title;
    sprite_init(widget_98, g_menu_widget_desc_second, owner);
    sprite_init(widget_4c, g_menu_widget_desc_third, owner);
    sprite_init(widget_e4, g_menu_widget_desc_fourth, owner);
    sprite_init(frame, g_menu_frame_desc, owner);
    label_init(label, g_menu_hud_label_desc, owner);
    icon_init(icon, g_menu_small_icon_desc, owner);
    option_list_init(&menu->list, owner);
    *widget_get_colors(&menu->back) = 0x60442D00;
    *widget_get_colors(widget_98) = 0x80FFDE8D;
    *widget_get_colors(widget_4c) = 0x55F0C070;
    *widget_get_colors(widget_e4) = 0x55F0C070;
    *widget_get_colors(frame) = 0x70FFFEED;
    *widget_get_colors(label) = 0x80F0F0F0;
    *widget_get_colors(icon) = 0x60F0F0B0;
    sprite_set_frame(&menu->back, 1.0f);
    sprite_set_frame(widget_4c, 1.0f);
    sprite_set_frame(widget_e4, 1.0f);
    sprite_set_image(&menu->back, g_ui->images, 0x91);
    sprite_set_image(widget_98, g_ui->images, 0x94);
    sprite_set_image(widget_4c, g_ui->images, 0x92);
    sprite_set_image(widget_e4, g_ui->images, 0x93);
    sprite_set_image(frame, g_ui->images, 0x95);
    widget_set_scale(frame, 1.0f, 1.05f, 0.0f, 0.0f);
    label_set_text(label, GetLocalizedString(0x2BEB));
    icon_set(icon, 0xEA9D, 0);
    memset(menu->selected, 0, 12);
    widget_set_scale(icon, 32.0f, 32.0f, 0.0f, 0.0f);
}
