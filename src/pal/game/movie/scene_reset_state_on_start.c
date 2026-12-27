#include "common.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "game/text.h"
#include "structs/disc_table.h"

extern char g_scene_music_state[];
extern short g_scene_reset_flag;
extern void level_transition_scene_start();

/* One-shot init: raises an int flag, forces a state word outside {6,7} to 5, runs three calls, then clears a 16-bit global. */
void scene_reset_state_on_start_pal(void)
{
    char *transition_data;
    unsigned short state_value;

    if (g_hero.health.hp <= 0) {
        g_hero.health.hp = 1;
    }
    music_Pause(0);

    transition_data = g_scene_music_state;
    state_value = *(unsigned short *)(transition_data + 0x72);
    if ((unsigned short)(state_value - 6) >= 2) {
        *(unsigned short *)(transition_data + 0x72) = 5;
    }
    UpdateSoundVoices();
    subtitle_clear_state();
    level_transition_scene_start(0);
    g_scene_reset_flag = 0;
}
