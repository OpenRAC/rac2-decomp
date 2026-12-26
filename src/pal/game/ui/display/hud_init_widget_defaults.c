#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_00338688, the PAL copy of func_003369A8. */
extern void widget_init(void *);
extern unsigned char g_font_glyphs_small[];

/* Sets up the text widget defaults: font glyphs, scale 1 and a width limit (PAL version). */
void label_init_pal(UiLabel *self)
{
    widget_init(self);
    self->font = (char *)g_font_glyphs_small;
    self->style = 1;
    *(int *)&self->text = 0;
    *self->base.scale = 1.0f;
    (self->base.scale)[1] = 1.0f;
    self->alignment = 1;
    self->fits = 0;
    self->max_width = 0x200;
    self->full_scale = 0.7f;
}
