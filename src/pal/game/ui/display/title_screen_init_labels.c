#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_0033C448, the PAL copy of func_0033A520: the same C, where the
 * fields at 0x1F8-0x204 move to 0x208-0x214 and func_003369A8 becomes
 * func_PAL_00338688. */
typedef struct { float x, y, width, height; } TitlePosition;
extern void icon_init(void *, void *, void *);
extern void widget_set_scale(void *, float, float, float, float);
extern int *widget_get_colors(void *);
extern void label_init_pal(void *, void *, void *);
extern int *ui_use_cell(int, int);
extern void *pool_alloc_cell(void *);
extern char g_circle_menu_icon_data[];
extern float g_hud_scale __attribute__((sda));
/* Sets up the title screen's icon sprite and its label text, placing the icon at a screen position scaled by the HUD scale. */
void circle_menu_init_pal(UiCircleMenu *screen, UiPool *owner)
{
    float value;
    TitlePosition *anchor;
    char *icon_data;

    screen->count = 0;
    screen->pool = owner;
    if (owner != 0) {
        int *alloc = ui_use_cell(16, pool_alloc_cell(owner));
        screen->position = alloc;
        alloc[1] = 0;
        alloc[2] = 0;
        alloc[3] = 0;
        alloc[0] = 0;
    }
    do {
        float position;
        int y;
        anchor = (TitlePosition *)screen->position;
        anchor->x = 70.0f;
        position = 300.0f;
        y = (int)(g_hud_scale * position + 0.5f);
        value = y;
    } while (0);
    icon_data = g_circle_menu_icon_data;
    anchor = (TitlePosition *)screen->position;
    anchor->y = value;
    icon_init(&screen->icon, icon_data, screen->pool);
    widget_set_scale(&screen->icon, 24.0f, 24.0f, 0.0f, 0.0f);
    *(int *)widget_get_colors(&screen->icon) = 0x60F0F0B0;
    value = 65.0f;
    screen->radius = value;
    label_init_pal(&screen->label, icon_data, screen->pool);
    *(int *)widget_get_colors(&screen->label) = 0x80F0F0F0;
    widget_set_scale(&screen->label, 0.7f, 0.7f, 0.0f, 0.0f);
}
