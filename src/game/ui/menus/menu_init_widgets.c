#include "common.h"
#include "structs/ui.h"


extern char *func_L00_0042BAD0_3(u8 *);

extern char *func_L00_0042BFF8_2(u8 *);

extern char *func_L00_0042C290_3(u8 *);

extern unsigned long func_L00_004380E0_1(u8 *);

/* Measured partial C views; original types and object ownership are unknown. */

extern int item_list_fill(u8 *owner, const u8 *table);

extern int item_list_get_selected(unsigned char *owner);

extern void item_list_reset(unsigned char *owner);



/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
u8 *item_list_screen_construct(UiItemListScreen *menu) {
    func_L00_0042BAD0_3(menu);
    func_L00_0042BAD0_3(&menu->inner);
    func_L00_0042BAD0_3(&menu->frame);
    func_L00_0042BFF8_2(&menu->icon);
    func_L00_0042C290_3(&menu->title_label);
    func_L00_0042C290_3(&menu->text_label);
    func_L00_0042C290_3(&menu->hint);
    func_L00_004380E0_1(&menu->list);
    return menu;
}

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_hud_label_desc[], g_circle_menu_icon_data[], g_menu_small_icon_desc[];
/* sda in this -G0 unit gives the one-instruction (macro) load of D_001A8CFC that retail has; a plain
   declaration splits it into lui/lw with two registers and shifts the register allocation */
extern UiState *g_ui[] __attribute__((sda));
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void label_set_text(void *, void *);
extern char *GetLocalizedString(int);
extern void widget_set_scale(void *, float, float, float, float);
extern void item_list_init(void *, void *);
extern void item_list_set_spacing(void *, float, float);
extern void item_list_set_icon_size(void *, float);
extern int item_list_screen_update(void *, int);
extern void item_list_screen_set_title_mode(u8 *, u32);

/* constructor: stores the owner at +0x28C, allocates the 16-byte position at +0x288 and initialises the
   sub-objects at +0x0, +0x4C, +0x98, +0xE4, +0x1B0, +0x1F8, +0x240 and +0x298 */
void item_list_screen_init(UiItemListScreen *self, UiPool *argument)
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
    label_init(&self->title_label, g_menu_hud_label_desc, argument);
    label_init(&self->text_label, g_circle_menu_icon_data, argument);
    label_init(&self->hint, g_circle_menu_icon_data, argument);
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
    label_set_text(&self->hint, (void *)GetLocalizedString(0x2D4F));
    item_list_screen_set_title_mode((u8 *)self, 0);
    widget_set_scale(&self->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    item_list_init(&self->list, argument);
    item_list_set_spacing(&self->list, 0.0f, 40.0f);
    item_list_set_icon_size(&self->list, 32.0f);
    self->extra_value = 0;
    item_list_screen_update(self, 0);
}

/* Fills the menu's item list from a table of entries. */
void item_list_screen_fill(UiItemListScreen *menu, const u8 *table)
{
    item_list_fill(&menu->list, table);
}


/* Returns the id of the entry selected in the menu's list. */
int item_list_screen_get_selected(UiItemListScreen *owner)
{
    return item_list_get_selected(&owner->list);
}

/* Clears the state of the menu's list. */
void item_list_screen_reset(UiItemListScreen *owner)
{
    item_list_reset(&owner->list);
}

/* Measured target: byte-identical across all 27 levels. */
/* Stores an extra value in the menu. */
void item_list_screen_set_extra_value(UiItemListScreen *menu, s32 value) { menu->extra_value = value; }

/* Measured target: byte-identical across all 27 levels. */
/* Returns the extra value stored in the menu. */
s32 item_list_screen_get_extra_value(UiItemListScreen *menu) { return menu->extra_value; }

/* Sets which of the four title modes the menu uses and clears a field. */
void item_list_screen_set_title_mode(u8 *menu, u32 mode) {
    if (mode < 4) ((UiItemListScreen *)menu)->title_mode = mode;
    ((UiItemListScreen *)menu)->unk_1A0 = 0;
}



/* func_00343638 is matched in 00343200-g8.c (-G8 small data). */
