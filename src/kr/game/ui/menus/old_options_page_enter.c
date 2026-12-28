#include "common.h"
#include "structs/menu.h"
#include "structs/ui_kr.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/preview_choices.h"

extern void list_page_set_records_kr(struct UiListPage *owner, float *records);
extern UiState *g_ui[] __attribute__((sda));
extern float g_resident_list_page_records[];

/* Sets up the model preview helper object for the menu if the menu is open. */
int old_options_page_enter_kr(void)
{
    if (g_ui[0] != 0)
        list_page_set_records_kr(&g_ui[0]->list_page, g_resident_list_page_records);
    return 0;
}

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

