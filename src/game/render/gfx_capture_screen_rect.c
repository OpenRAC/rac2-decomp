#include "common.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/modal_state.h"
#include "globals/screen_width.h"

/* lot10: privately byte-gated bodies. */
extern s32 sceGsSetDefStoreImage(u8 *, s32, s32, s32, s32, s32, s32, s32);

extern s32 sceGsExecStoreImage(u8 *, u8 *);

extern s32 g_vram_zbuffer_address[] __attribute__((sda));

extern ScreenWidth g_screen_width __attribute__((sda));

/* Copies a rectangle of the screen picture into the given buffer. */
void gfx_capture_screen_rect(s32 left, s32 top, s32 width, s32 height, u8 *destination) {
    u8 image[112];
    sceGsSetDefStoreImage(image, (g_vram_zbuffer_address[0]<<8)>>16, (g_screen_width.width<<10)>>16,
                0x30,(short)left,(short)top,(short)width,(short)height);
    FlushCache(0);
    sceGsExecStoreImage(image,destination);
}

extern ModalState g_modal_state;

/* Sets two size limits, using the defaults 64 and 16 when a value is zero. */
void menu_set_size_limits(int first, int second) {
    int first_limit = 64;
    int second_limit = 16;
    if (first != 0) first_limit = first;
    if (second != 0) second_limit = second;
    g_modal_state.accept_mask = first_limit;
    g_modal_state.cancel_mask = second_limit;
}

extern int g_menu_mode __attribute__((sda));

/* Returns the current menu mode. */
int menu_get_mode(void) {
    return g_menu_mode;
}
