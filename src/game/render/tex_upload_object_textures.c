#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"
extern int MobyProc(void *, void *, int, int);
extern char *g_object_tex_upload_cursor;
extern int g_object_tex_upload_next __attribute__((sda));
/* Uploads a texture set for an object, swapping the shared buffer around the call and then stepping the buffer pointer back. */
void tex_upload_object_textures(void *object, int mode)
{
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    FlushCache(0);
    mem_restore_scratch_area();
    g_object_tex_upload_next = MobyProc(object, g_object_tex_upload_cursor, mode, 0);
    mem_save_scratch_area();
    g_object_tex_upload_cursor -= 0x10;
}
extern void STUB_printf(const char *, ...);
extern char *g_main_tex_upload_mobys;
extern char *g_main_tex_upload_cursor;
extern int g_main_tex_upload_next __attribute__((sda));
extern int g_main_tex_packet_cursor;
extern int g_main_tex_packet_limit;
extern char g_str_vu_chain_overflow[];
/* Runs the texture upload for the main set and prints a warning when the size passes its limit. */
void DrawMobys(void)
{
    DrawMobysSetup();
    mem_fill_scratch_area();
    g_main_tex_upload_next = MobyProc(g_main_tex_upload_mobys, g_main_tex_upload_cursor, -1, 1);
    if (g_main_tex_packet_cursor > g_main_tex_packet_limit)
        STUB_printf(g_str_vu_chain_overflow);
    tex_run_upload_and_setup();
}
