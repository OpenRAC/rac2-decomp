#include "common.h"
#include "globals/view_params.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"
#include "globals/ref_l000030cfe001.h"

extern UiState *g_ui;
extern int menu_choice_list_update_widgets_us2(void *, int);

/* Passes a value to a resident menu panel and returns its answer; returns 0 if the resident data does not exist. */
int resident_menu_update_us2(int value) {
    if (g_ui != 0)
        return menu_choice_list_update_widgets_us2(&g_ui->choice_list, value);
    return 0;
}

extern int weapon_screen_update_us2(void *, int);

/* Passes a value to a resident menu panel and returns its answer; returns 0 if the resident data does not exist. */
int resident_menu_update_2_us2(int value) {
    if (g_ui != 0)
        return weapon_screen_update_us2(&g_ui->weapon_screen, value);
    return 0;
}

extern ViewParams g_view_params;
extern void hud_draw_help_box_us2(void *);

void hud_draw_scaled_us2(void)
{
    if (g_ui != 0) {
        float saved = g_view_params.fov;

        g_view_params.fov = 0.62f;
        UpdateViewContext();
        hud_draw_help_box_us2(&g_ui->hud);
        g_view_params.fov = saved;
        UpdateViewContext();
    }
}
