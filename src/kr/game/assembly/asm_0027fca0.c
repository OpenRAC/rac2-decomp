#include "common.h"
#include "structs/draw.h"

INCLUDE_ASM("asm/kr/game", func_KR_0027FCA0);

void func_KR_002803B0(void) {
    extern void clear_large_picture(int);
    extern void func_KR_0027FCA0(void);
    extern int g_draw_enable_mask __attribute__((sda));
    clear_large_picture(0);
    g_draw_enable_mask = DRAW_GAME_SCENE;
    func_KR_0027FCA0();
}

extern unsigned int menu_get_second_value(void);
extern void clear_large_picture(int);
extern int g_draw_enable_mask __attribute__((sda));
extern void func_KR_0027FCA0(void);
extern void func_KR_002D0E58(int);
extern void func_KR_0028AB78(void);

void func_KR_002803D8(void)
{
    if (menu_get_second_value() == 1) {
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_EMPTY_HOOK | DRAW_HUD | DRAW_GAME_SCENE;
        func_KR_0027FCA0();
    } else if (!menu_get_second_value()) {
        func_KR_002D0E58(1);
    }
    func_KR_0028AB78();
}

void func_KR_00280450(void)
{
    func_KR_002D0E58(0);
}
