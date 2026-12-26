#include "common.h"
#include "structs/ui.h"




/* Stores two whole numbers as floats in the element's value pair. */
void icon_set(UiIcon *obj,s32 x,s32 y) {
 *obj->icon=(f32)x;
 (obj->icon)[1]=(f32)y;
}

/* reads a float through double indirection and returns its integer value; byte-identical across all 27 levels. */
s32 icon_get_id(UiIcon *obj) { return (s32)*(f32 *)obj->icon; }

extern void *widget_construct(void *);
extern char g_hud_widget_table[] __attribute__((sda));

/* Starts building a UI element and sets its type pointer. */
char *label_construct(UiLabel *obj) {
    widget_construct(&obj->base);
    obj->base.vtable = g_hud_widget_table;
    return obj;
}


extern void widget_init(void *);
extern unsigned char g_font_glyphs_small[];

/* Sets up a UI element: base setup, data pointer, flags and a default scale of 1. */
void label_init(UiLabel *obj)
{
    widget_init(&obj->base);
    obj->font = (char *)g_font_glyphs_small;
    obj->style = 1;
    *(int *)&obj->text = 0;
    *obj->base.scale = 1.0f;
    (obj->base.scale)[1] = 1.0f;
    obj->alignment = 1;
}

extern char g_hud_widget_table[] __attribute__((sda));
extern void widget_destroy(void *);

/* Sets the element type pointer and runs the shared base cleanup. */
void label_destroy(UiLabel *obj) {
    obj->base.vtable = g_hud_widget_table;
    widget_destroy(&obj->base);
}

/* Stores a value in the element at offset 0x44. */
void label_set_alignment(UiLabel *obj, unsigned int value)
{
  obj->alignment = value;
  return;
}

/* Stores a value in the element at offset 0x40. */
void label_set_text(UiLabel *obj, unsigned int value)
{
  *(unsigned int *)&obj->text = value;
  return;
}

extern int text_measure_width_scaled(void *a0, s32 a1, void *a2, f32 a3);

/* Draws the element's text using its stored data and scale. */
int label_get_width(UiLabel *obj)
{
    return text_measure_width_scaled(obj->text, -1, obj->font, *(f32 *)(void *)obj->base.scale);
}

