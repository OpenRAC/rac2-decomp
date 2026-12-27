#include "common.h"
#include "structs/ui_us2.h"

/* label_init_us2, the v2.00 relative of label_init: the same C, with the fields 0x48-0x54 added. */

extern void widget_init(void *);
extern unsigned char g_font_glyphs_small[];

/* Sets a text widget's fields to their defaults (v2.00 copy, with the extra fields 0x48-0x54). */
void label_init_us2(UiLabel *obj)
{
    widget_init(&obj->base);
    obj->font = (char *)g_font_glyphs_small;
    obj->style = 1;
    obj->text = 0;
    *obj->base.scale = 1.0f;
    obj->base.scale[1] = 1.0f;
    obj->alignment = 1;
    obj->fits = 0;
    obj->max_width = 0x200;
    obj->full_scale = 0.7f;
    *(int *)((char *)obj + 0x54) = 1;
}
