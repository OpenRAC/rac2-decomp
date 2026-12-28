#include "common.h"
#include "structs/draw.h"
#include "game/text.h"
#include "game/ui.h"

void func_KR_002803B0(void) {
        extern void RenderFrame_kr(void);
    extern int g_draw_enable_mask __attribute__((sda));
    clear_large_picture(0);
    g_draw_enable_mask = DRAW_GAME_SCENE;
    RenderFrame_kr();
}

extern void clear_large_picture(int);
extern int g_draw_enable_mask __attribute__((sda));
extern void RenderFrame_kr(void);
extern void menu_draw_pause_panels_kr(int);
extern void menu_draw_message_panel_kr(void);

void func_KR_002803D8(void)
{
    if (menu_get_second_value() == 1) {
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_EMPTY_HOOK | DRAW_HUD | DRAW_GAME_SCENE;
        RenderFrame_kr();
    } else if (!menu_get_second_value()) {
        menu_draw_pause_panels_kr(1);
    }
    menu_draw_message_panel_kr();
}

void func_KR_00280450(void)
{
    menu_draw_pause_panels_kr(0);
}
