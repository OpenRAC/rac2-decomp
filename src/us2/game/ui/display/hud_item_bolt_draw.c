#include "include_asm.h"
#include "names.h"
extern char g_hud_float_params[];
extern int g_input_block_flag;
extern char *g_bolt_counter_base;
extern int g_radial_menu_layout_x __attribute__((sda));
extern int g_radial_menu_layout_y __attribute__((sda));
extern void UpdateViewContext(void);
extern unsigned int menu_get_label_color_alpha(void *);
extern void radial_menu_layout_items(void *, int, int, int);
extern void menu_noop_hook(void *);
extern void DrawBoltCounterPanel(void *);
extern void text_panel_draw_scaled(void *);
extern void resident_draw_bolt_counter_deltas(void);

/* Draws the item and bolt HUD with the HUD scale set to 0.62: lays out the radial menu, draws the bolt counter
   and text panel, then restores the scale. (USA v2.00) */
void hud_item_bolt_draw_us2(char *object)
{
    float saved;
    char *camera;
    char *state = g_hud_float_params;
    saved = *(float *)(state + 0xB0);
    *(float *)(state + 0xB0) = 0.62f;
    UpdateViewContext();
    if (g_input_block_flag == 0)
        radial_menu_layout_items(object, g_radial_menu_layout_x, g_radial_menu_layout_y, menu_get_label_color_alpha(object + 0x7A0) >> 24);
    menu_noop_hook(object);
    DrawBoltCounterPanel(object + 0x7A0);
    camera = g_bolt_counter_base + 0x38000;
    *(int *)(camera + 0x79DC) = 0;
    *(int *)(camera + 0x79E0) = 0;
    text_panel_draw_scaled(object + 0x1FDC);
    resident_draw_bolt_counter_deltas();
    *(float *)(state + 0xB0) = saved;
    UpdateViewContext();
}
