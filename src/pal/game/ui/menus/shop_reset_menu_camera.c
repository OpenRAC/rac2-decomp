#include "common.h"
#include "units.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/moby.h"
#include "structs/vector.h"
#include "structs/vendor.h"

/* shop_reset_menu_camera_pal, the PAL copy of shop_reset_menu_camera: the same C, except that the pose call is
   stub_empty_15 and its last argument, 0 in USA, comes from mode_is_two_pal(). */
/* Level reset: frees the two sound handles, restores the camera pose from the 16-byte
   default (a quadword copy of the small-data vector, so this unit is built with -G16). */
#include "structs/music.h"
#include "structs/hero.h"
extern VendorState g_vendor_menu_state;
extern int g_current_game_mode __attribute__((sda));
extern Vec4 g_shop_camera_vec __attribute__((sda));
extern void hud_tick_countdown(void);
extern int mode_is_two_pal(void);
extern void shop_clear_preview(void);

void shop_reset_menu_camera_pal(void)
{
    Vec4 out;
    float dir[4];
    Vec4 in;
    int pose_flag;

    if (g_vendor_menu_state.bolts_hud != -1)
        set_animation_parameter(g_vendor_menu_state.bolts_hud, 0);
    if (g_vendor_menu_state.ammo_hud != -1)
        set_animation_parameter(g_vendor_menu_state.ammo_hud, 0);
    g_vendor_menu_state.bolts_hud = -1;
    g_vendor_menu_state.ammo_hud = -1;
    hud_tick_countdown();
    g_current_game_mode = GAME_MODE_PLAY;
    stub_empty_8(0, 1);
    g_hero.hide_hero = 0;
    stub_empty_4();
    if (g_vendor_menu_state.is_portable == 0) {
        pose_flag = mode_is_two_pal();
        qcopy(&in, &g_shop_camera_vec);
        matrix_mul_vec3(&out, &in, g_vendor_menu_state.moby + 0xC0);
        FastVecAdd(&out, &out, g_vendor_menu_state.moby + 0x10);
        dir[0] = 0;
        dir[1] = 0;
        dir[2] = FastAddRotations(*(float *)(g_vendor_menu_state.moby + 0xF8), PI);
        stub_empty_14((char *)&out, dir, 0, pose_flag);
        cam_set_mode_state(2);
    }
    g_vendor_menu_state.moby[0x20] = 1;
    if ((unsigned short)((unsigned short)g_music_state.secondary.state - 6) >= 2)
        g_music_state.secondary.state = STREAM_STOP;
    if (g_vendor_menu_state.file_wanted != 0)
        shop_clear_preview();
    if (g_vendor_menu_state.is_portable != 0)
        DeleteMoby(g_vendor_menu_state.moby);
    snd_ContinueAllSoundsInGroup(0x5D);
    music_Unpause();
    snd_Pump();
}
