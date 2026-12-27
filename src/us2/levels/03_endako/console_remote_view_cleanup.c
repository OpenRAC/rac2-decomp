#include "common.h"
#include "pvars/clank_scene.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* console_remote_view_cleanup (src/levels/03_endako/console_start_remote_view.c) in USA v2.00: the six resident
   bytes it sets sit 8 bytes further on, written at their constant addresses (retail's
   lui $at,0x1A; sb form). */
extern void func_2B8510(s32 a0);
extern void func_313378(s32 a0);
extern void func_2BEE78(char *a0, char *a1, s32 a2, s32 a3);
extern void func_311758(void *a0);
extern void func_32F140(s32 a0, s32 a1);
extern void func_359FD0(char *a0, char *a1);
extern void func_30D710(s32 a0, s32 a1);
extern u8   g_remote_view_done_flag;
extern u8 *g_moby_pool_start_l03[] __attribute__((sda));

/* Ends the console remote view: restores the hero and camera state, sets the resident flags and releases the view. */
void console_remote_view_cleanup_us2(char *moby)
{
    Moby *self = moby;
    ClankSceneVars *vars = self->pvars;
    void *linked;

    func_2B8510(0);
    g_hero.pack_disabled = 0;
    func_313378(self->mission);
    g_remote_view_done_flag = 1;
    *(u8 *)0x001A7B3A = 1;
    *(u8 *)0x001A7B03 = 1;
    *(u8 *)0x001A7B3B = 1;
    *(u8 *)0x001A7B04 = 1;
    *(u8 *)0x001A7B3C = 1;
    *(u8 *)0x001A7B02 = 1;
    func_2BEE78(self->position, self->rot, 0, 1);
    linked = vars->spawned;
    if (linked != 0) {
        func_311758(linked);
    }
    func_311758(g_moby_pool_start_l03[0] + (*(s32 *)vars << 8));
    self->glow_color = 0x80468CDC;
    func_32F140(vars->request_key_24, -1);
    func_359FD0(&g_hero.motion, g_hero.motion.rot);
    func_30D710(0, -1);
}
