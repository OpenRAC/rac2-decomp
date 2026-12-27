#include "common.h"
#include "globals/subtitle_state.h"
#include "pal_frames.h"
#include "structs/usage_stat.h"
#include "game/moby.h"
#include "globals/level_state_block.h"

#include "pvars/looping_effect.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct {
    int a;
    float b;
    int c;
    int d;
} Quad;
extern void moby_init_controller_params_pal(char *, char *, char *, char *, char *, char *, char *, char *,
                          char *, char *, char *);
extern void moby_update_sway_pal(char *, char *, int);
extern int subtitle_request_voice_line_pal(int, int);
extern int g_spherical_world_l26[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda)) NOT_SDA;
extern UsageStat g_subtitle_history[];
extern int g_level_frame_count_l26[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));

extern SubtitleState g_subtitle_state_l26;
extern UsageStat g_progress_statistics[];

/* Sets up a looping effect and keeps it swaying (PAL). */
void looping_effect_update_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    LoopingEffectVars *vars = moby->pvars;
    Quad params;

    switch (moby->state) {
    case 0:
        qzero_nc(&params);
        if (vars->strength != 0)
            params.b = (float)vars->strength * 1.7f;
        moby_init_controller_params_pal(moby, &vars->sway, (char *)&params, 0, 0, 0, 0, 0, 0, 0, 0);
        if (vars->strength != 0) {
            vars->sway.scale[1] = 0;
            vars->sway.amplitude[1] = 0;
            vars->sway.scale[2] = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_update_sway_pal(moby, &vars->sway, 0);
        break;
    }
}

/* jamming_array_update_subtitle_triggers_pal, the PAL copy of UpdateJammingArraySubtitleTriggers: the same C, where 0x1A5E0 becomes
   0x15F90, the frame counter is scaled to 50 Hz and 0x4B1 becomes 0x3E9. */
void jamming_array_update_subtitle_triggers_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    LoopingEffectVars *vars = moby->pvars;
    u8 kind = moby->state;
    unsigned int mask;

    switch (kind) {
    case 0:
        moby->update_dist = 0xFF;
        vars->blocks.unk_04 = 0;
        vars->blocks.reaction = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (g_spherical_world_l26[0] != 0) {
            if (g_subtitle_state_l26.state == 0 && g_subtitle_state_l26.pending == -1) {
                unsigned int flags = g_subtitle_history[28].level_mask;
                flags &= (unsigned int)kind << g_current_map_index[0];
                if (flags == 0) {
                    subtitle_request_voice_line_pal(0x9C5, 0x1C);
                }
            }
        }
        if (g_progress_statistics[35].count == 0 ||
            0x15F90 <
                (unsigned int)(PAL_FRAMES(g_frame_counter[0]) - g_progress_statistics[35].last_time)) {
            if (g_hero.state.current == HERO_STATE_IDLE && g_level_frame_count_l26[0] >= 0x3E9) {
                unsigned int flags = g_subtitle_history[12].level_mask;
                mask = 1 << g_current_map_index[0];
                if ((flags & mask) == 0) {
                    subtitle_request_voice_line_pal(0x9B5, 0xC);
                }
            }
        }
        break;
    }
}
