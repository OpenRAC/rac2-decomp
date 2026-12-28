#include "common.h"
#include "structs/map_overlay.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/text.h"

extern void widget_set_scale(void *, float, float, float, float);
extern char g_circle_menu_icon_data[];

extern int *widget_get_colors(void *);
extern void label_init_jp(void *, void *, void *);
extern int *ui_use_cell(int, int);
extern float g_hud_scale __attribute__((sda));
/* Allocate the title position (scaled y, rounded) and set up its two labels.
 * The scale is read after the x store: retail issues 300.0 before it. */
void circle_menu_init_jp(UiCircleMenu *obj, UiPool *arg)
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
    label_init_jp(&obj->label, text, obj->pool);
    *(int *)widget_get_colors(&obj->label) = 0x80F0F0F0;
    widget_set_scale(&obj->label, 0.7f, 0.7f, 0.0f, 0.0f);
}
