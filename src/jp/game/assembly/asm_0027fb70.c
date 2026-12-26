#include "common.h"
#include "structs/draw.h"

INCLUDE_ASM("asm/jp/game", func_JP_0027FB70);

void func_JP_00280280(void) {
    extern void clear_large_picture(int);
    extern void func_JP_0027FB70(void);
    extern int g_draw_enable_mask __attribute__((sda));
    clear_large_picture(0);
    g_draw_enable_mask = DRAW_GAME_SCENE;
    func_JP_0027FB70();
}

extern unsigned int menu_get_second_value(void);
extern void clear_large_picture(int);
extern int g_draw_enable_mask __attribute__((sda));
extern void func_JP_0027FB70(void);
extern void func_JP_002D0198(int);
extern void func_JP_00289E68(void);

void func_JP_002802A8(void)
{
    if (menu_get_second_value() == 1) {
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_EMPTY_HOOK | DRAW_HUD | DRAW_GAME_SCENE;
        func_JP_0027FB70();
    } else if (!menu_get_second_value()) {
        func_JP_002D0198(1);
    }
    func_JP_00289E68();
}

void func_JP_00280320(void)
{
    func_JP_002D0198(0);
}
