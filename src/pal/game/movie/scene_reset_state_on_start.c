#include "include_asm.h"
#include "names.h"



extern char g_hero_state_scene_view[];
extern char g_scene_music_state[];
extern short g_scene_reset_flag;
extern void func_002B72E8_1();
extern int UpdateSoundVoices();
extern void subtitle_clear_state();
extern void level_transition_scene_start();

/* One-shot init: raises an int flag, forces a state word outside {6,7} to 5, runs three calls, then clears a 16-bit global. */
void scene_reset_state_on_start_pal(void)
{
    char *p = g_hero_state_scene_view;
    char *q;
    unsigned short v;

    if (*(int *)(p + 9420) <= 0) {
        *(int *)(p + 9420) = 1;
    }
    func_002B72E8_1(0);

    q = g_scene_music_state;
    v = *(unsigned short *)(q + 114);
    if ((unsigned short)(v - 6) >= 2) {
        *(unsigned short *)(q + 114) = 5;
    }
    UpdateSoundVoices();
    subtitle_clear_state();
    level_transition_scene_start(0);
    g_scene_reset_flag = 0;
}

