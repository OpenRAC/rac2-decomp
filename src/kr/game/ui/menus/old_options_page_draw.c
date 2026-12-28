#include "common.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "globals/preview_choices.h"

extern int ui_update_popup_kr(int value);
extern void ui_draw_item_list_screen_kr(void);
extern int ui_update_item_list_screen_kr(int value);
extern void ui_draw_list_page_kr(void);

/*
 * Disassembled at 0x002cd220
 * Signature: int FUN_002cd220(void)
 * Behavior:
 *   - Saves RA on stack
 *   - Calls SetupGifPaging(0)
 *   - Calls ui_draw_choice_list()
 *   - Calls DoGifPaging()
 *   - Restores RA from stack
 *   - Returns 0
 */
extern void SetupGifPaging(long);

void SetupGifPaging(long);

void DoGifPaging(void);

extern void SetupGifPaging(long arg0);

/* External functions declared with exact aliases from task.externals */
extern void SetupGifPaging(long param_1);

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
unsigned long long old_options_page_draw_kr(void)
{
    SetupGifPaging(0);
    ui_draw_list_page_kr();
    DoGifPaging();
    return 0;
}

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the current message to the page handler. */
int item_help_page_update_kr(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_item_list_screen_kr((int)g_pad_state.held_unmasked);
    return result;
}

/* Draws one menu page by calling its page-specific draw routine between the common start and end of menu drawing. */
int item_help_page_draw_kr(void) {
    SetupGifPaging(0);
    ui_draw_item_list_screen_kr();
    DoGifPaging();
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

/* Runs the common menu button handling with the current pressed buttons. */
int load_prompts_update_kr(void) {
    ui_update_popup_kr(g_pad_state.pressed_unmasked);
    return 0;
}

/* Runs the common menu button handling with the current pressed buttons. */
int save_prompts_update_kr(void) {
    ui_update_popup_kr(g_pad_state.pressed_unmasked);
    return 0;
}
