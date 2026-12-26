#include "include_asm.h"
#include "names.h"

/* func_US2_002F95E8, the USA v2.00 copy of func_002F8768: the same C, plus a call whose result
   becomes the last argument of func_0026F780, and three callees that moved.
   Level reset: frees the two sound handles, restores the camera pose from the 16-byte
   default (a quadword copy of the small-data vector, so this unit is built with -G16). */
#include "common.h"
#include "structs/music.h"
#include "structs/hero.h"
typedef struct { char pad[0x28]; char *obj; char pad2[0x60 - 0x2C]; int f60; char pad3[0x78 - 0x64]; int f78; int f7C; char pad4[0x8C - 0x80]; int f8C; } Reset;
typedef struct { float v[4]; } Vec4 __attribute__((aligned(16)));
extern Reset g_vendor_menu_state;
extern MusicStreamState g_music_state;
extern int g_current_game_mode __attribute__((sda));
extern Vec4 g_shop_camera_vec __attribute__((sda));
extern void set_animation_parameter(int, int);
extern void hud_tick_countdown(void);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_4(void);
extern int mode_is_two_us2(void);
extern void stub_empty_14(char *, void *, int, int);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void cam_set_mode_state(int);
extern void shop_clear_preview(void);
extern void DeleteMoby(void *);
extern void snd_ContinueAllSoundsInGroup(int);
extern void music_Unpause(void);
extern int snd_Pump(void);

void shop_reset_menu_camera_us2(void)
{
    Vec4 out;
    float dir[4];
    Vec4 in;
    int flag;

    if (g_vendor_menu_state.f7C != -1)
        set_animation_parameter(g_vendor_menu_state.f7C, 0);
    if (g_vendor_menu_state.f78 != -1)
        set_animation_parameter(g_vendor_menu_state.f78, 0);
    g_vendor_menu_state.f7C = -1;
    g_vendor_menu_state.f78 = -1;
    hud_tick_countdown();
    g_current_game_mode = 0;
    stub_empty_8(0, 1);
    g_hero.hide_hero = 0;
    stub_empty_4();
    if (g_vendor_menu_state.f60 == 0) {
        flag = mode_is_two_us2();
        qcopy(&in, &g_shop_camera_vec);
        matrix_mul_vec3(&out, &in, g_vendor_menu_state.obj + 0xC0);
        FastVecAdd(&out, &out, g_vendor_menu_state.obj + 0x10);
        dir[0] = 0;
        dir[1] = 0;
        dir[2] = FastAddRotations(*(float *)(g_vendor_menu_state.obj + 0xF8), 3.1415927f);
        stub_empty_14((char *)&out, dir, 0, flag);
        cam_set_mode_state(2);
    }
    g_vendor_menu_state.obj[0x20] = 1;
    if ((unsigned short)((unsigned short)g_music_state.secondary.state - 6) >= 2)
        g_music_state.secondary.state = STREAM_STOP;
    if (g_vendor_menu_state.f8C != 0)
        shop_clear_preview();
    if (g_vendor_menu_state.f60 != 0)
        DeleteMoby(g_vendor_menu_state.obj);
    snd_ContinueAllSoundsInGroup(0x5D);
    music_Unpause();
    snd_Pump();
}
