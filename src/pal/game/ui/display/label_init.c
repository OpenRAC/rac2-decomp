#include "common.h"
#include "structs/ui_pal.h"

/* label_init_pal, the PAL copy of label_init. */
extern void widget_init(void *);
extern unsigned char g_font_glyphs_small[];

/* Sets up the text widget defaults: font glyphs, scale 1 and a width limit (PAL version). */
void label_init_pal(UiLabel *obj)
{
    widget_init(obj);
    obj->font = (char *)g_font_glyphs_small;
    obj->style = 1;
    obj->text = 0;
    *obj->base.scale = 1.0f;
    obj->base.scale[1] = 1.0f;
    obj->alignment = 1;
    obj->fits = 0;
    obj->max_width = 0x200;
    obj->full_scale = 0.7f;
}
