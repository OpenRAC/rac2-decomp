#include "common.h"
#include "structs/ui_pal.h"

extern void *sprite_construct(u8 *);
extern char *label_construct(u8 *);
extern char *label_construct(u8 *);
extern unsigned long item_list_construct(u8 *);
extern void *icon_construct(u8 *);

/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
u8 *item_list_screen_construct_pal(UiItemListScreen *menu) {
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    icon_construct(&menu->icon);
    label_construct(&menu->title_label);
    label_construct(&menu->text_label);
    label_construct(&menu->hint);
    item_list_construct(&menu->list);
    return menu;
}


extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_hud_label_desc[], g_circle_menu_icon_data[], g_menu_small_icon_desc[];
/* sda in this -G0 unit gives the one-instruction (macro) load of D_001A8CFC that retail has */
extern UiState *g_ui[] __attribute__((sda));
extern void sprite_init(void *, void *, void *);
extern void label_init_pal(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void label_set_text(void *, void *);
extern void label_set_alignment(void *, int);
extern char *GetLocalizedString(int);
extern void widget_set_scale(void *, float, float, float, float);
extern void item_list_init(void *, void *);
extern void item_list_set_spacing(void *, float, float);
extern void item_list_set_icon_size(void *, float);
extern int item_list_screen_update_pal(void *, int);
extern void item_list_screen_set_title_mode_pal(u8 *, unsigned int);

/* func_PAL_003452C8, the PAL copy of func_00343260: the same C, where the sub-objects past +0x1F8 move,
   the text id becomes 0xB60 and func_00336A30 is called after the third func_00336A38. */
void item_list_screen_init_pal(UiItemListScreen *self, UiPool *argument)
{
    self->pool = argument;
    if (argument) {
        int *allocation = ui_use_cell(16, pool_alloc_cell(argument));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    self->enabled = 1;
    *self->position = 251.0f;
    (self->position)[1] = 210.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, argument);
    sprite_init(&self->inner, g_menu_widget_desc_second, argument);
    sprite_init(&self->frame, g_menu_widget_desc_third, argument);
    label_init_pal(&self->title_label, g_menu_hud_label_desc, argument);
    label_init_pal(&self->text_label, g_circle_menu_icon_data, argument);
    label_init_pal(&self->hint, g_circle_menu_icon_data, argument);
    icon_init(&self->icon, g_menu_small_icon_desc, argument);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(&self->frame) = 0x55F0C070;
    *widget_get_colors(&self->title_label) = 0x80F0F0F0;
    *widget_get_colors(&self->hint) = 0x80F0F0F0;
    *widget_get_colors(&self->text_label) = 0x80F0F0F0;
    *widget_get_colors(&self->icon) = 0x80F0F0F0;
    sprite_set_image(&self->back, g_ui[0]->images, 0x99);
    sprite_set_image(&self->inner, g_ui[0]->images, 0x9A);
    sprite_set_image(&self->frame, g_ui[0]->images, 0x9B);
    label_set_text(&self->title_label, self->title);
    label_set_text(&self->text_label, self->text);
    label_set_text(&self->hint, (void *)GetLocalizedString(0xB60));
    label_set_alignment(&self->hint, 2);
    item_list_screen_set_title_mode_pal((u8 *)self, 0);
    widget_set_scale(&self->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    item_list_init(&self->list, argument);
    item_list_set_spacing(&self->list, 0.0f, 40.0f);
    item_list_set_icon_size(&self->list, 32.0f);
    self->extra_value = 0;
    item_list_screen_update_pal(self, 0);
}






extern void item_list_screen_set_title_mode(u8 *, u32);

/* Sets the item menu's title mode when it is below 4 and clears its field at 0x1A0. */
void item_list_screen_set_title_mode_pal(u8 *menu, u32 mode) {
    if (mode < 4) ((UiItemListScreen *)menu)->title_mode = mode;
    ((UiItemListScreen *)menu)->unk_1A0 = 0;
}





