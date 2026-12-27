#include "common.h"
#include "structs/draw.h"
#include "game/render.h"
#include "game/gameplay.h"
/* Carried from rac3-decomp (src/levels/shared/L01_0047DBB0.c, func_L01_0047DCB8): the
   same instructions with rac2's offsets. Uploads g_screen_height * 1536 bytes from the source
   at +0x20 of g_menu_system to GS memory in 16 KB blocks (to the top of the 0x3FB000 area when
   the mode at +0xD0 is 2 or more, else at g_vram_frame_base), counts the call in g_play_frame_count and
   clears the mode. */

#include "structs/menu.h"
#include "structs/vector.h"

extern MenuSystem g_menu_system;
extern s32 g_play_frame_count MACRO_ADDR;
extern s32 g_screen_height MACRO_ADDR;
extern s32 g_vram_frame_base __attribute__((sda));
extern int sceGsSyncV(s32);
extern s32 sceGsSetDefStoreImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern s32 sceGsExecStoreImage(void *, s32);

/* Waits for vertical sync, then copies the saved pause-menu background to video memory in 16 KB
   blocks and clears the pause menu's mode. */
void menu_upload_pause_background_to_gs(void) {
    VecQuad buf[7];
    s32 size;
    s32 dst;
    s32 src;

    VU1_syncChain(CHAIN_END);
    sceGsSyncV(0);
    g_play_frame_count++;
    size = g_screen_height * 1536;
    src = g_menu_system.background;
    dst = g_vram_frame_base;
    if (g_menu_system.restored_from >= 2) {
        dst = 0x3FB000 - size;
    }
    for (; size >= 0; size -= 16384) {
        sceGsSetDefStoreImage(buf, dst >> 8, 1, 0, 0, 0, 64, 64);
        dst += 16384;
        FlushCache(0);
        sceGsExecStoreImage(buf, src);
        src += 16384;
        gfx_wait_paths_idle(0, 0);
    }
    g_menu_system.restored_from = 0;
}
