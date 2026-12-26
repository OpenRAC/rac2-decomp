#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/vector.h"
#include "structs/vendor.h"

/* Level reset: frees the two sound handles, restores the camera pose from the 16-byte
   default (a quadword copy of the small-data vector, so this unit is built with -G16). */
#include "structs/music.h"
#include "structs/hero.h"
extern VendorState g_vendor_menu_state;
extern int g_current_game_mode __attribute__((sda));
extern Vec4 g_shop_camera_vec __attribute__((sda));
extern void hud_tick_countdown(void);
extern void shop_clear_preview(void);

/* Leaves the vendor menu: stops its two sounds, sets the game mode back to 0, clears the shop
   preview if one is up, restores the music and resets the music state mode. Depending on a flag
   it either re-aims the camera next to the vendor or marks the vendor as spawned. */
void shop_reset_menu_camera(void)
{
    Vec4 world_position;
    float angles[4];
    Vec4 local_offset;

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
        qcopy(&local_offset, &g_shop_camera_vec);
        matrix_mul_vec3(&world_position, &local_offset, g_vendor_menu_state.moby + 0xC0);
        FastVecAdd(&world_position, &world_position, g_vendor_menu_state.moby + 0x10);
        angles[0] = 0;
        angles[1] = 0;
        angles[2] = FastAddRotations(((Moby *)g_vendor_menu_state.moby)->rot[2], PI);
        stub_empty_14((char *)&world_position, angles, 0, 0);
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
