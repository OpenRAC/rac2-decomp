#include "common.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int gauge_popup_poll_input_kr(void);
extern int gauge_popup_draw_kr(void);
extern int ui_set_late_hook_kr(void *update_func, void *draw_func, int slot);

extern int g_gauge_popup_blend __attribute__((sda));
extern int g_gauge_popup_mode __attribute__((sda));
extern float g_gauge_popup_amount __attribute__((sda));
extern int g_gauge_popup_color_a __attribute__((sda));
extern int g_gauge_popup_color_b __attribute__((sda));

/* Shows the gauge pop-up in the given mode with two bar colours and a fill amount. */
void gauge_popup_show_kr(int mode, int first, int second, float amount)
{
    if (g_gauge_popup_blend == 0 || (g_gauge_popup_mode != 2 && mode == 2)) {
        g_gauge_popup_mode = mode;
        ui_set_late_hook_kr(gauge_popup_poll_input_kr, gauge_popup_draw_kr, 1);
    }
    if (mode == g_gauge_popup_mode) {
        g_gauge_popup_color_a = first;
        g_gauge_popup_color_b = second;
        g_gauge_popup_amount = amount;
        math_step_int_toward_target(&g_gauge_popup_blend, 10, 2);
    }
}
