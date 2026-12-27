#include "common.h"
#include "structs/camera.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"

#include "structs/vector.h"
#include "structs/menu.h"

extern CameraSystem g_camera;
extern float g_fov_tangent[];

/* Leaves the pause screen: restores the saved camera and display values and lets the game run normally again (USA v2.00). */
void RestoreMenuDisplayState_us2(void)
{
    MenuSystem *pause_state = &g_menu_system;
    VecQuad *dst;
    Vec4 *src = (&pause_state->saved_camera_pos);
    int mode;

    g_menu_system.state = 0;
    gfx_select_packet_buffer_setup();
    dst = (VecQuad *)g_camera.pos;
    qcopy(dst, &pause_state->saved_camera_pos.q);
    qcopy(dst + 1, &pause_state->saved_camera_rot.q);
    mem_copy_aligned((char *)dst + 0x230, pause_state->unk_200, 0x30);
    *(float *)g_fov_tangent = pause_state->saved_fov;
    UpdateViewContext();
    update_camera_view_matrices();
    select_moby_context(0);
    UpdateFog();
    mode = pause_state->close_request;
    pause_state->picture_buffer = 0;
    pause_state->memory = 0;
    pause_state->background = 0;
    pause_state->help_text_buffer = 0;
    if (mode == 3 || mode == 4 || mode == 6 || mode == 5) {
        FadeToBlack(0x10);
    }
    if (g_menu_system.unk_1F4[0] == 0) {
        snd_ContinueAllSoundsInGroup(0x5D);
        if (g_menu_system.close_request != MENU_CLOSE_TRAVEL || flag_is_word_set() == 0)
            music_Unpause();
        snd_Pump();
    }
    UpdateSoundVoices();
    if (g_menu_system.map_is_read) {
        snd_pump_music_and_disc_read(1);
        g_menu_system.map_is_read = 0;
    }
    pad_clear_port_state();
}
