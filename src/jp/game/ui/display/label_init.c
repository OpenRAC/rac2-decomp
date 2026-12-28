#include "common.h"
#include "structs/ui_kr.h"

extern void widget_init(void *);
extern unsigned char ref_JP_0033AC48_00[];

/* Sets a text widget's fields to their defaults. */
void label_init_jp(UiLabel *obj)
{
    widget_init(&obj->base);
    obj->font = (char *)ref_JP_0033AC48_00;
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
