#include "common.h"
#include "structs/ui_us2.h"

typedef struct { float x, y, width, height; } TitlePosition;
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_init_us2(void *, void *, void *);
extern int *ui_use_cell(int, int);
extern void *pool_alloc_cell(void *);
extern void widget_set_scale(void *, float, float, float, float);
extern float g_hud_scale __attribute__((sda));
extern char g_circle_menu_icon_data[];

/* func_US2_0033B568, the USA v2.00 copy of func_0033A520: the same C, with the object's
 * fields 0x10 further on. */
void circle_menu_init_us2(UiCircleMenu *obj, UiPool *arg)
{
    float v;
    TitlePosition *p;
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
        p = (TitlePosition *)obj->position;
        p->x = 70.0f;
        position = 300.0f;
        y = (int)(g_hud_scale * position + 0.5f);
        v = y;
    } while (0);
    text = g_circle_menu_icon_data;
    p = (TitlePosition *)obj->position;
    p->y = v;
    icon_init(&obj->icon, text, obj->pool);
    widget_set_scale(&obj->icon, 24.0f, 24.0f, 0.0f, 0.0f);
    *(int *)widget_get_colors(&obj->icon) = 0x60F0F0B0;
    v = 65.0f;
    obj->radius = v;
    label_init_us2(&obj->label, text, obj->pool);
    *(int *)widget_get_colors(&obj->label) = 0x80F0F0F0;
    widget_set_scale(&obj->label, 0.7f, 0.7f, 0.0f, 0.0f);
}
