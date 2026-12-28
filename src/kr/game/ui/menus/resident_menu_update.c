#include "common.h"
#include "globals/view_params.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "globals/ref_l000030cfe001.h"

extern UiState *g_ui;

extern ViewParams g_view_params;
extern void hud_draw_help_box_kr(void *);

void hud_draw_scaled_kr(void)
{
    if (g_ui != 0) {
        float saved = g_view_params.fov;

        g_view_params.fov = 0.62f;
        UpdateViewContext();
        hud_draw_help_box_kr(&g_ui->hud);
        g_view_params.fov = saved;
        UpdateViewContext();
    }
}
