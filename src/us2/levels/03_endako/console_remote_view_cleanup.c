#include "common.h"
#include "structs/moby.h"

/* func_L03_003D20F8 (src/levels/03_endako/console_start_remote_view.c) in USA v2.00: the six resident
   bytes it sets sit 8 bytes further on, written at their constant addresses (retail's
   lui $at,0x1A; sb form). */
extern void func_2B8510(s32 a0);
extern void func_313378(s32 a0);
extern void func_2BEE78(char *a0, char *a1, s32 a2, s32 a3);
extern void func_311758(void *a0);
extern void func_32F140(s32 a0, s32 a1);
extern void func_359FD0(char *a0, char *a1);
extern void func_30D710(s32 a0, s32 a1);
extern char g_hero_state_record[];
extern u8   g_remote_view_done_flag;
extern u8 *D_L03_001B2A1C_tbl[] __asm__("D_L03_001B2A1C") __attribute__((sda));

/* Ends the console remote view: restores the hero and camera state, sets the resident flags and releases the view. */
void console_remote_view_cleanup_us2(char *arg_moby)
{
    Moby *moby = arg_moby;
    char *vars = moby->pvars;
    char *resident;
    void *view_data;

    func_2B8510(0);
    resident = g_hero_state_record;
    *(u16 *)(resident + 0x24FC) = 0;
    func_313378(moby->mission);
    g_remote_view_done_flag = 1;
    *(u8 *)0x001A7B3A = 1;
    *(u8 *)0x001A7B03 = 1;
    *(u8 *)0x001A7B3B = 1;
    *(u8 *)0x001A7B04 = 1;
    *(u8 *)0x001A7B3C = 1;
    *(u8 *)0x001A7B02 = 1;
    func_2BEE78(moby->position, moby->rot, 0, 1);
    view_data = *(void **)(vars + 0x2C);
    if (view_data != 0) {
        func_311758(view_data);
    }
    func_311758(D_L03_001B2A1C_tbl[0] + (*(s32 *)vars << 8));
    moby->glow_color = 0x80468CDC;
    func_32F140(*(s32 *)(vars + 0x24), -1);
    func_359FD0(resident + 0x80, resident + 0x90);
    func_30D710(0, -1);
}
