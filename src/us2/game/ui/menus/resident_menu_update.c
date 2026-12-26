#include "common.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"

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

/* hud_draw_scaled_us2, the v2.00 copy of module_l00_call_handler_2: the same call, with the camera's
   projection scale set around it, as the tail of level_run_callbacks_and_draw does in v1.01. */
typedef struct { char pad[0xB0]; float scale; } CamCc;
extern CamCc ref_L00_0030CFE0_01;
extern void hud_update_subobject_alt_us2(void *);

void hud_draw_scaled_us2(void)
{
    if (g_ui != 0) {
        float saved = ref_L00_0030CFE0_01.scale;

        ref_L00_0030CFE0_01.scale = 0.62f;
        UpdateViewContext();
        hud_update_subobject_alt_us2(&g_ui->hud);
        ref_L00_0030CFE0_01.scale = saved;
        UpdateViewContext();
    }
}
