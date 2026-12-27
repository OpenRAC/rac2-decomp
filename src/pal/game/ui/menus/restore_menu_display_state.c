#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "structs/menu.h"


extern CameraSystem g_camera;
extern float g_fov_tangent[];

extern int flag_is_word_set(void);
extern s32 UpdateSoundVoices_pal(void);
extern s16 snd_pump_music_and_disc_read_pal(int);

void restore_menu_display_state_pal(void)
{
    MenuSystem *menu = &g_menu_system;
    VecQuad *dst;
    int mode;

    *(int *)(void *)&g_menu_system = 0;
    gfx_select_packet_buffer_setup();
    dst = (VecQuad *)g_camera.pos;
    qcopy(dst, &menu->saved_camera_pos.q);
    qcopy(dst + 1, &menu->saved_camera_rot.q);
    mem_copy_aligned((char *)dst + 0x230, menu->unk_200, 0x30);
    *(float *)g_fov_tangent = menu->saved_fov;
    UpdateViewContext();
    update_camera_view_matrices();
    select_moby_context(0);
    UpdateFog();
    mode = menu->close_request;
    menu->picture_buffer = 0;
    menu->memory = 0;
    menu->background = 0;
    menu->help_text_buffer = 0;
    if (mode == 3 || mode == 4 || mode == 6 || mode == 5) {
        FadeToBlack(0xD);
    }
    if (g_menu_system.unk_1F4[0] == 0) {
        snd_ContinueAllSoundsInGroup(0x5D);
        if (g_menu_system.close_request != 2 || flag_is_word_set() == 0)
            music_Unpause();
        snd_Pump();
    }
    UpdateSoundVoices_pal();
    if (g_menu_system.map_is_read) {
        snd_pump_music_and_disc_read_pal(1);
        g_menu_system.map_is_read = 0;
    }
    pad_clear_port_state();
}
