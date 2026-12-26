#include "common.h"
#include "structs/draw.h"
#include "game/render.h"

/* A -G8 unit (the profile from the file's name): a plain extern of at most eight bytes is then
   one assembler operand, and with its .extern only at the end of the file the assembler
   expands it to the retail's absolute lui + load through the destination register. -G0
   splits the address into a high-part register of its own. */

extern s32 g_widescreen_flag;
extern void gfx_update_display_mode_from_screen_type(void);

/* Calls one callee with 1 and a second with no argument, then tests an absolute global word: when it is set it calls a callee with (512, 416, 640, 448, 0, 0), otherwise (512, 416, 512, 448, 0, 0). */
void gfx_apply_screen_aspect_mode(void)
{
    VU1_syncChain(CHAIN_END);
    gfx_update_display_mode_from_screen_type();
    if (g_widescreen_flag != 0)
        SetupFS_AA_buffer(512, 416, 640, 448, 0, 0);
    else
        SetupFS_AA_buffer(512, 416, 512, 448, 0, 0);
}
