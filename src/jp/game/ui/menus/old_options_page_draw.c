#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/preview_choices.h"

extern int ui_update_item_list_screen_jp(int value);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the current message to the page handler. */
int item_help_page_update_jp(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_item_list_screen_jp((int)g_pad_state.held_unmasked);
    return result;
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
