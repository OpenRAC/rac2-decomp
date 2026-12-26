#include "common.h"
#include "structs/ui.h"

/* Constructs a menu grid: initializes its sprites, text, anchor and four-by-six selection. */
extern void sprite_init(void *, void *, void *);
extern unsigned int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void label_init(void *, void *, void *);
extern void widget_set_visible(void *, int);
extern void icon_init(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern void label_set_text(void *, void *);
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void bar_set_max(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, unsigned int, unsigned int);
extern void bar_set_other_colors(void *, unsigned int, unsigned int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern char g_menu_backdrop_desc[], g_menu_frame_desc[], g_menu_panel_desc[], g_menu_hud_label_desc_alt[], g_menu_icon_desc[], g_menu_bar_desc[];
extern UiState *g_ui[] __attribute__((sda));
int small_grid_update(char *, unsigned int, void *);
/* Sets up a four-by-six menu grid: builds its sprite, text, icon and meter widgets, allocates
   its anchor position from the parent pool and resets the selection. */
void small_grid_init(UiSmallGrid *self, UiPool *parent)
{
    char *widgetE0=(char *)&self->back, *widget4C, *widget98, *iconWidget, *barWidget;
    int *allocation;
    sprite_init(widgetE0,g_menu_backdrop_desc,parent);
    *widget_get_colors(widgetE0)=0x60241700;
    sprite_set_image(widgetE0,g_ui[0]->images,0x29);
    self->pool=parent;
    if(parent) {
    allocation=ui_use_cell(16,pool_alloc_cell(parent));
    self->position=allocation;
    allocation[1]=0; allocation[2]=0; allocation[3]=0; allocation[0]=0;
    }
    self->enabled=1;
    *self->position=0.0f;
    (self->position)[1]=0.0f;
    widget4C=&self->cursor; widget98=&self->name_label; iconWidget=&self->icon; barWidget=&self->bar;
    sprite_init(&self->frame,g_menu_frame_desc,parent);
    sprite_init(widget4C,g_menu_panel_desc,parent);
    label_init(widget98,g_menu_hud_label_desc_alt,parent);
    *widget_get_colors(&self->frame)=0x55F0C070;
    *widget_get_colors(widget4C)=0x70FFFEED;
    sprite_set_image(&self->frame,g_ui[0]->images,0x5D);
    sprite_set_image(widget4C,g_ui[0]->images,0x5E);
    widget_set_visible(widget4C,0);
    self->column=0;
    self->row=0;
    icon_init(iconWidget,g_menu_icon_desc,parent);
    *widget_get_colors(iconWidget)=0x60F0F0B0;
    widget_set_scale(iconWidget,32.0f,32.0f,0.0f,0.0f);
    *widget_get_colors(widget98)=0x80F0F0F0;
    self->name[0]=0;
    label_set_text(widget98,self->name);
    self->unk_1B8[0]=0.0f;
    self->unk_1B8[1]=0.0f;
    self->selected=0;
    bar_init(barWidget,32,0,g_menu_bar_desc,parent);
    bar_set_height(barWidget,5);
    bar_set_max(barWidget,100);
    bar_set_value(barWidget,0);
    bar_set_fill_colors(barWidget,0x6049C1FF,0x60001EFF);
    bar_set_other_colors(barWidget,0x50F0C070,0x50F0C070);
    bar_set_back_color(barWidget,0x80000000);
    bar_set_unk_38(barWidget,0);
    self->column_count=4;
    self->row_count=6;
    small_grid_update(self,0,0);
}
