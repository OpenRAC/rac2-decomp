#include "common.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/preview_choices.h"

extern void *tab_screen_get_selected_value_kr(struct UiTabScreen *self);
extern UiState *g_ui[] __attribute__((sda));

extern float g_hud_scale[] __attribute__((sda));
/* A screen coordinate scaled for the display; mode 1 also takes an offset in unscaled pixels. */
static __inline__ int scaled_screen_coord(int mode, float value, float offset)
{
    float scaled = value * g_hud_scale[0] + 0.5f;
    if (mode == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}
/* A size scaled for the display; any mode but 0 also takes a whole-pixel adjustment. */
static __inline__ int scaled_screen_size(int mode, float value, int adjust)
{
    if (mode != 0)
        return (int)(value * g_hud_scale[0] + 0.5f) + adjust;
    return (int)(value * g_hud_scale[0] + 0.5f);
}

/* Stores the preview object of the open menu into the given menu item. */
int options_page_text_update_kr(MenuLabel *label) {
    if (g_ui[0] != 0)
        label->text_id = tab_screen_get_selected_value_kr(&g_ui[0]->tab_screen);
    return 0;
}
