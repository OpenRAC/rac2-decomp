#include "common.h"
#include "game/particles.h"
#include "game/ui.h"
/* func_PAL_00348868, the PAL copy of func_00346710: the same C, where the later fields and widgets
 * move, the +0x2C0 widget gets a 0.8 scale and two more fields, the text id changes, and the
 * shared 0x60241700 colour lives in a local, so it takes its stack slot ahead of the later widgets. */
#include "structs/ui_pal.h"

extern char *GetLocalizedString();
extern void label_init_pal();
extern void label_set_text();
extern void menu_set_word_40_pal();
extern void bar_set_value();
extern void bar_set_unk_38();
extern void bar_set_height();
extern void bar_set_back_color();
extern void *pool_alloc_cell();
extern s32 weapon_screen_update_pal();
extern UiState *g_ui;
extern s8 g_item_grid_array_init_b[];
extern s8 g_menu_frame_desc[];
extern s8 g_menu_backdrop_desc[];
extern s8 g_menu_icon_desc[];
extern s8 g_menu_widget_desc_second[];
extern s8 g_menu_widget_desc_first[];
extern s8 g_menu_panel_desc[];
extern s8 g_menu_widget_desc_fourth[];
extern s8 g_menu_extra_widget_desc[];
extern s8 g_item_grid_array_init_a[];
extern s8 g_menu_bar_desc[];
extern s8 g_menu_hud_label_desc[];
extern s8 g_item_grid_widget_defaults_a[];
extern s8 g_item_grid_widget_defaults_b[];

/* Initializes the item grid menu: sets its origin, builds its widgets with their colors and text, then runs one update. (PAL) */
void weapon_screen_init_pal(UiWeaponScreen *menu, UiPool *data) {
    UiSprite *widget_4c;
    UiSprite *widget_130;
    UiSprite *widget_98;
    UiSprite *widget_450;
    UiSprite *widget_49c;
    UiSprite *widget_e4;
    UiSprite *widget_17c;
    s32 color;
    UiIcon *widget_3c8;
    UiLabel *label_210;
    UiLabel *label_268;
    UiLabel *label_2c0;
    UiLabel *label_318;
    UiLabel *label_370;
    s32 *color_ptr;
    s32 *color_ptr_b;
    UiBar *meter;
    UiSprite *widget_404;
    s32 origin;

    ((s32)menu->pool) = data;
    if (data != 0) {
        origin = ui_use_cell(0x10, pool_alloc_cell(data));
        ((s32)menu->position) = origin;
        (*(s32 *)((s8 *)(origin) + (4))) = 0;
        (*(s32 *)((s8 *)(origin) + (8))) = 0;
        (*(s32 *)((s8 *)(origin) + (0xC))) = 0;
        (*(s32 *)((s8 *)(origin) + (0))) = 0;
    }
    (menu->enabled) = 1;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (0))) = 250.0f;
    widget_4c = &menu->inner;
    meter = &menu->experience;
    widget_130 = &menu->border;
    widget_98 = &menu->frame;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (4))) = 207.0f;
    widget_450 = &menu->extra_sprites[1];
    sprite_init(&menu->back, g_menu_widget_desc_first, data);
    widget_49c = &menu->extra_sprites[2];
    sprite_init(widget_4c, g_menu_widget_desc_second, data);
    sprite_init(widget_130, g_menu_panel_desc, data);
    widget_e4 = &menu->cursor;
    sprite_init(widget_98, g_menu_widget_desc_fourth, data);
    widget_17c = &menu->panel;
    sprite_init(widget_450, g_menu_extra_widget_desc, data);
    sprite_init(widget_49c, g_item_grid_array_init_a, data);
    bar_init(meter, 0x20, 0, g_menu_bar_desc, data);
    bar_set_height(meter, 5);
    menu_set_word_40_pal(meter, 0x64);
    bar_set_value(meter, 0);
    bar_set_fill_colors(meter, 0x6049C1FF, 0x60001EFF);
    bar_set_other_colors(meter, 0x50F0C070, 0x50F0C070);
    widget_3c8 = &menu->icon;
    bar_set_back_color(meter, 0x80000000);
    bar_set_unk_38(meter, 0);
    widget_404 = menu->extra_sprites;
    sprite_init(widget_e4, g_menu_frame_desc, data);
    label_210 = &menu->name_label;
    sprite_init(widget_17c, g_item_grid_array_init_b, data);
    label_2c0 = &menu->hint_label;
    label_268 = &menu->ammo_label;
    color_ptr = widget_get_colors(&menu->back);
    label_318 = &menu->first_mark;
    *color_ptr = 0x60442D00;
    color_ptr_b = widget_get_colors(widget_4c);
    label_370 = &menu->second_mark;
    *color_ptr_b = 0x55F0C070;
    *(s32 *)widget_get_colors(widget_130) = 0x80FFDE8D;
    *(s32 *)widget_get_colors(widget_98) = 0x55F0C070;
    *(s32 *)widget_get_colors(widget_e4) = 0x80FFDE8D;
    color = 0x60241700;
    *(s32 *)widget_get_colors(widget_17c) = color;
    *(s32 *)widget_get_colors(widget_450) = 0x60442D00;
    *(s32 *)widget_get_colors(widget_49c) = 0x55F0C070;
    sprite_set_image(&menu->back, g_ui->images, 0x21);
    sprite_set_image(widget_4c, g_ui->images, 0x22);
    sprite_set_image(widget_130, g_ui->images, 0x28);
    sprite_set_image(widget_98, g_ui->images, 0x23);
    sprite_set_image(widget_e4, g_ui->images, 0x27);
    sprite_set_image(widget_17c, g_ui->images, 0x2A);
    sprite_set_image(widget_450, g_ui->images, 0x2C);
    sprite_set_image(widget_49c, g_ui->images, 0x2B);
    (menu->column) = 0;
    (menu->row) = 0;
    icon_init(widget_3c8, g_menu_icon_desc, data);
    *(s32 *)widget_get_colors(widget_3c8) = 0x60F0F0B0;
    widget_set_scale(widget_3c8, 32.0f, 32.0f, 0.0f, 0.0f);
    sprite_init(widget_404, g_menu_backdrop_desc, data);
    *(s32 *)widget_get_colors(widget_404) = color;
    sprite_set_image(widget_404, g_ui->images, 0x29);
    widget_set_scale(widget_404, 1.0f, 1.0f, 0.0f, 0.0f);
    label_init_pal(label_210, g_menu_hud_label_desc, data);
    label_init_pal(label_268, g_menu_hud_label_desc, data);
    label_set_alignment(label_268, 1);
    label_init_pal(label_2c0, g_menu_hud_label_desc, data);
    label_set_alignment(label_2c0, 1);
    widget_set_scale(label_2c0, 0.8f, 0.8f, 0.0f, 0.0f);
    (label_2c0->fits) = 1;
    (label_2c0->max_width) = 200;
    label_init_pal(label_318, g_item_grid_widget_defaults_a, data);
    label_set_alignment(label_318, 1);
    label_init_pal(label_370, g_item_grid_widget_defaults_b, data);
    label_set_alignment(label_370, 1);
    *(s32 *)widget_get_colors(label_210) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_268) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_2c0) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_318) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_370) = 0x80F0F0F0;
    label_set_text(label_210, GetLocalizedString(0xB62));
    label_set_text(label_268, menu->ammo_text);
    label_set_text(label_2c0, menu->name);
    weapon_screen_update_pal(menu, 0);
}
