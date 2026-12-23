#include "include_asm.h"
#include "names.h"
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern void FlushCache(int);
extern void mem_restore_scratch_area(void);
extern void mem_save_scratch_area(void);
extern int func_002A4E68(void *, void *, int, int);
extern char *g_object_tex_upload_cursor;
extern int g_object_tex_upload_next __attribute__((sda));
/* Uploads a texture set for an object, swapping the shared buffer around the call and then stepping the buffer pointer back. */
void tex_upload_object_textures(void *object, int mode)
{
    VU1_addGSregister(0x47, 0x5360B);
    FlushCache(0);
    mem_restore_scratch_area();
    g_object_tex_upload_next = func_002A4E68(object, g_object_tex_upload_cursor, mode, 0);
    mem_save_scratch_area();
    g_object_tex_upload_cursor -= 0x10;
}
extern void DrawMobysSetup(void);
extern void mem_fill_scratch_area(void);
extern int tex_run_upload_and_setup(void);
extern void STUB_printf(const char *, ...);
extern char *g_main_tex_upload_mobys;
extern char *g_main_tex_upload_cursor;
extern int g_main_tex_upload_next __attribute__((sda));
extern int g_main_tex_packet_cursor;
extern int g_main_tex_packet_limit;
extern char g_str_vu_chain_overflow[];
/* Runs the texture upload for the main set and prints a warning when the size passes its limit. */
void tex_upload_main_textures(void)
{
    DrawMobysSetup();
    mem_fill_scratch_area();
    g_main_tex_upload_next = func_002A4E68(g_main_tex_upload_mobys, g_main_tex_upload_cursor, -1, 1);
    if (g_main_tex_packet_cursor > g_main_tex_packet_limit)
        STUB_printf(g_str_vu_chain_overflow);
    tex_run_upload_and_setup();
}
