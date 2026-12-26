#include "include_asm.h"

/* Level reset: frees the two sound handles, restores the camera pose from the 16-byte
   default (a quadword copy of the small-data vector, so this unit is built with -G16). */
#include "common.h"
#include "structs/music.h"
#include "structs/hero.h"
typedef struct { char pad[0x28]; char *obj; char pad2[0x60 - 0x2C]; int f60; char pad3[0x78 - 0x64]; int sound_handle1; int sound_handle2; char pad4[0x8C - 0x80]; int f8C; } Reset;
typedef struct { float v[4]; } Vec4 __attribute__((aligned(16)));
extern Reset g_vendor_menu_state;
extern MusicStreamState g_music_state;
extern int g_current_game_mode __attribute__((sda));
extern Vec4 g_shop_camera_vec __attribute__((sda));
extern void set_animation_parameter(int, int);
extern void hud_tick_countdown(void);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_4(void);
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

/* Leaves the vendor menu: stops its two sounds, sets the game mode back to 0, clears the shop
   preview if one is up, restores the music and resets the music state mode. Depending on a flag
   it either re-aims the camera next to the vendor or marks the vendor as spawned. */
void shop_reset_menu_camera(void)
{
    Vec4 world_position;
    float angles[4];
    Vec4 local_offset;

    if (g_vendor_menu_state.sound_handle2 != -1)
        set_animation_parameter(g_vendor_menu_state.sound_handle2, 0);
    if (g_vendor_menu_state.sound_handle1 != -1)
        set_animation_parameter(g_vendor_menu_state.sound_handle1, 0);
    g_vendor_menu_state.sound_handle2 = -1;
    g_vendor_menu_state.sound_handle1 = -1;
    hud_tick_countdown();
    g_current_game_mode = 0;
    stub_empty_8(0, 1);
    g_hero.hide_hero = 0;
    stub_empty_4();
    if (g_vendor_menu_state.f60 == 0) {
        qcopy(&local_offset, &g_shop_camera_vec);
        matrix_mul_vec3(&world_position, &local_offset, g_vendor_menu_state.obj + 0xC0);
        FastVecAdd(&world_position, &world_position, g_vendor_menu_state.obj + 0x10);
        angles[0] = 0;
        angles[1] = 0;
        angles[2] = FastAddRotations(*(float *)(g_vendor_menu_state.obj + 0xF8), 3.1415927f);
        stub_empty_14((char *)&world_position, angles, 0, 0);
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
