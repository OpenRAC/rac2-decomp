#include "common.h"
#include "structs/menu.h"
#include "structs/vector.h"

/* The game's global state at 0x1F2840: the mode word, the reset counters, the
   spawn table and the flags the reset touches. */

extern MenuSystem g_menu_system;
extern char g_camera_eye_state[];
extern float g_fov_tangent[];

extern void gfx_select_packet_buffer_setup(void);
extern void select_moby_context(int);
extern void gfx_apply_display_config(void);
extern void FadeToBlack(int);
extern void snd_ContinueAllSoundsInGroup(int);
extern int flag_is_word_set(void);
extern void music_Unpause(void);
extern int snd_Pump(void);
extern s32 UpdateSoundVoices(void);
extern s16 snd_pump_music_and_disc_read(int);
extern void pad_clear_port_state(void);

/* Leaves the pause screen: restores the saved camera and display values and lets the game run normally again. */
void RestoreMenuDisplayState(void)
{
    MenuSystem *pause_state = &g_menu_system;
    VecQuad *dst;
    VecQuad *src = (VecQuad *)(&pause_state->saved_camera_pos);
    int mode;

    g_menu_system.state = 0;
    gfx_select_packet_buffer_setup();
    dst = (VecQuad *)g_camera_eye_state;
    qcopy(dst, src);
    src = (VecQuad *)(&pause_state->saved_camera_rot);
    qcopy(dst + 1, src);
    *(float *)g_fov_tangent = pause_state->saved_fov;
    select_moby_context(0);
    gfx_apply_display_config();
    mode = pause_state->close_request;
    pause_state->picture_buffer = 0;
    pause_state->memory = 0;
    pause_state->background = 0;
    pause_state->help_text_buffer = 0;
    if (mode == 3 || mode == 4 || mode == 6 || mode == 5) {
        FadeToBlack(0x10);
    }
    snd_ContinueAllSoundsInGroup(0x5D);
    if (g_menu_system.close_request != MENU_CLOSE_TRAVEL || flag_is_word_set() == 0)
        music_Unpause();
    snd_Pump();
    UpdateSoundVoices();
    mode = g_menu_system.map_is_read;
    if (mode) {
        snd_pump_music_and_disc_read(1);
        g_menu_system.map_is_read = 0;
    }
    pad_clear_port_state();
}
