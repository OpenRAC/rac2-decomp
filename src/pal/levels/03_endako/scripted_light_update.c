#include "common.h"
#include "globals/scene_playback_state.h"
#include "pvars/scripted_light.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "globals/endako_state.h"

extern ScenePlaybackState g_scene_playback_state_l03;
extern s32 g_current_game_mode_l03 __attribute__((sda));

/* Flashes a scripted light on the target moby during the boss cutscene timeline (PAL). */
void scripted_light_update_pal(Moby *moby) {
    ScriptedLightVars *vars = moby->pvars;
    s32 old_ticks, new_count, cycle_start, phase;
    s32 red, green, blue;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        return;
    case 1: {
        s32 mode = g_current_game_mode_l03;

        if (mode == 2) {
            if (g_scene_playback_state_l03.selected == 5) {
                if (g_scene_playback_state_l03.frame < 10) {
                    *(u16 *)((u8 *)g_scene_playback_state_l03.objects[2] + 0x7C) = 0x3F;
                }
            }
            if (g_scene_playback_state_l03.selected == 7) {
                u8 *light = (u8 *)g_scene_playback_state_l03.objects[1];
                if (g_scene_playback_state_l03.frame >= 0x376) {
                    if (g_scene_playback_state_l03.frame < 0x3B3) {
                        old_ticks = vars->ticks;
                        new_count = old_ticks + 1;
                        vars->ticks = new_count;
                        cycle_start = (new_count > -1) ? new_count : old_ticks + 4;
                        cycle_start = (cycle_start >> 2) << 2;
                        phase = new_count - cycle_start;
                        if (phase < 3) {
                            red = 0;
                            green = 0;
                            blue = 0;
                        } else {
                            red = 0xB0;
                            green = 0xB0;
                            blue = 0xF0;
                        }
                        set_moby_color(light, red, green, blue);
                        return;
                    }
                }
                if (g_scene_playback_state_l03.frame < 0x395) {
                    vars->color = moby_pack_handle(light);
                } else {
                    moby_set_light_color(light, vars->color);
                }
            }
        }
        return;
    }
    }
}
