#include "common.h"
#include "globals/subtitle_state.h"
#include "structs/usage_stat.h"
#include "pvars/jamming_array_subtitle_triggers.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/level_state_block.h"

extern int g_spherical_world_l26[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda)) NOT_SDA;
extern UsageStat g_subtitle_history[];
extern int g_level_frame_count_l26[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));

extern SubtitleState g_subtitle_state_l26;
extern UsageStat g_progress_statistics[];

/* Per-frame update for the moby of class 4712: it plays a hint voice line (with subtitle) when the
   conditions are met and the line has not already been played in this level. */
void UpdateJammingArraySubtitleTriggers(char *moby) {
    Moby *obj = moby;
    JammingArraySubtitleTriggersVars *vars = obj->pvars;
    u8 kind = obj->state;
    unsigned int mask;

    switch (kind) {
    case 0:
        obj->update_dist = 0xFF;
        vars->unk_04 = 0;
        vars->unk_10 = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (g_spherical_world_l26[0] != 0) {
            if (g_subtitle_state_l26.state == 0 && g_subtitle_state_l26.pending == -1) {
                unsigned int flags = g_subtitle_history[28].level_mask;
                flags &= (unsigned int)kind << g_current_map_index[0];
                if (flags == 0) {
                    subtitle_request_voice_line(0x9C5, 0x1C);
                }
            }
        }
        if (g_progress_statistics[35].count == 0 ||
            0x1A5E0 <
                (unsigned int)(g_frame_counter[0] - g_progress_statistics[35].last_time)) {
            if (g_hero.state.current == HERO_STATE_IDLE && g_level_frame_count_l26[0] >= 0x4B1) {
                unsigned int flags = g_subtitle_history[12].level_mask;
                mask = 1 << g_current_map_index[0];
                if ((flags & mask) == 0) {
                    subtitle_request_voice_line(0x9B5, 0xC);
                }
            }
        }
        break;
    }
}
