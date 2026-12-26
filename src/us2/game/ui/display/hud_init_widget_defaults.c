#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_003377B0, the v2.00 relative of func_003369A8: the same C, with the fields 0x48-0x54 added. */

extern void widget_init(void *);
extern unsigned char g_font_glyphs_small[];

/* Sets a text widget's fields to their defaults (v2.00 copy, with the extra fields 0x48-0x54). */
void label_init_us2(UiLabel *widget)
{
    widget_init(widget);
    widget->font = (char *)g_font_glyphs_small;
    widget->style = 1;
    *(int *)&widget->text = 0;
    *widget->base.scale = 1.0f;
    (widget->base.scale)[1] = 1.0f;
    widget->alignment = 1;
    widget->fits = 0;
    widget->max_width = 0x200;
    widget->full_scale = 0.7f;
    *(int *)((char *)widget + 0x54) = 1;
}
