#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"

/* circle_menu_init_pal, the PAL copy of circle_menu_init: the same C, where the
 * fields at 0x1F8-0x204 move to 0x208-0x214 and label_init becomes
 * label_init_pal. */

extern void label_init_us2(void *, void *, void *);
extern char g_circle_menu_icon_data[];
extern float g_hud_scale __attribute__((sda));
/* Sets up the title screen's icon sprite and its label text, placing the icon at a screen position scaled by the HUD scale. */
void circle_menu_init_us2(UiCircleMenu *obj, UiPool *arg)
{
    float value;
    Vec4f *p;
    char *text;

    obj->count = 0;
    obj->pool = arg;
    if (arg != 0) {
        int *alloc = ui_use_cell(16, pool_alloc_cell(arg));
        obj->position = alloc;
        alloc[1] = 0;
        alloc[2] = 0;
        alloc[3] = 0;
        alloc[0] = 0;
    }
    do {
        float position;
        int y;
        p = (Vec4f *)obj->position;
        p->x = 70.0f;
        position = 300.0f;
        y = (int)(g_hud_scale * position + 0.5f);
        value = y;
    } while (0);
    text = g_circle_menu_icon_data;
    p = (Vec4f *)obj->position;
    p->y = value;
    icon_init(&obj->icon, text, obj->pool);
    widget_set_scale(&obj->icon, 24.0f, 24.0f, 0.0f, 0.0f);
    *(int *)widget_get_colors(&obj->icon) = 0x60F0F0B0;
    value = 65.0f;
    obj->radius = value;
    label_init_us2(&obj->label, text, obj->pool);
    *(int *)widget_get_colors(&obj->label) = 0x80F0F0F0;
    widget_set_scale(&obj->label, 0.7f, 0.7f, 0.0f, 0.0f);
}
