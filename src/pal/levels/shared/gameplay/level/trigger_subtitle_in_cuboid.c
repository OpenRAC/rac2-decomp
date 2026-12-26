#include "common.h"
#include "structs/hero.h"
#include "game/math.h"
/* trigger_subtitle_in_cuboid_pal, the PAL copy of TriggerSubtitleInCuboid: the same C, where each read of the
   frame counter goes through the 50 Hz scale, ((s32)x * 5 + 2) / 6, 1080 becomes 900 and the
   queueing call is subtitle_request_voice_line_pal. Own unit for -frac2-gcse-unsplit-edges, like the template. */
typedef struct {
    unsigned short count, pad;
    unsigned int time;
    int levels;
} SubtitleHistory;

extern SubtitleHistory g_subtitle_history[];
extern unsigned int g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern int subtitle_request_voice_line_pal(int, int);

/* Queues the subtitle for a key when the hero is inside the area cuboid (and not the excluded one), limited by the mode: once, repeat after a delay, once per level, or until seen (PAL: 50 Hz timings). */
void trigger_subtitle_in_cuboid_pal(int key, int selection, int mode, int area, int exclude)
{
    int limit = mode == 0 ? 1 : 65535;
    SubtitleHistory *entry = &g_subtitle_history[selection];

    if (entry->count < limit) {
        if (exclude != -1 && IsPointInCuboid(g_hero.motion.pos, exclude)) {
            entry->count = 65535;
            return;
        }
        if (IsPointInCuboid(g_hero.motion.pos, area)) {
            switch (mode) {
            case 0:
                subtitle_request_voice_line_pal(key, selection);
                break;
            case 1:
                if (((int)g_frame_counter[0] * 5 + 2) / 6 - g_subtitle_history[selection].time > 900 || g_subtitle_history[selection].time == 0)
                    subtitle_request_voice_line_pal(key, selection);
                else if (g_subtitle_history[selection].time < ((int)g_frame_counter[0] * 5 + 2) / 6)
                    g_subtitle_history[selection].time = ((int)g_frame_counter[0] * 5 + 2) / 6;
                break;
            case 2:
                if (g_subtitle_history[selection].count != 0) {
                    if (((int)g_frame_counter[0] * 5 + 2) / 6 - g_subtitle_history[selection].time > 900 || g_subtitle_history[selection].time == 0)
                        subtitle_request_voice_line_pal(key, selection);
                    else if (g_subtitle_history[selection].time < ((int)g_frame_counter[0] * 5 + 2) / 6)
                        g_subtitle_history[selection].time = ((int)g_frame_counter[0] * 5 + 2) / 6;
                    break;
                }
                g_subtitle_history[selection].count++;
                if (g_subtitle_history[selection].time < ((int)g_frame_counter[0] * 5 + 2) / 6)
                    g_subtitle_history[selection].time = ((int)g_frame_counter[0] * 5 + 2) / 6;
                g_subtitle_history[selection].levels = (g_subtitle_history[selection].levels | (1 << g_current_map_index[0])) | 0x80000000;
                break;
            case 3:
                if (g_subtitle_history[selection].levels >= 0)
                    subtitle_request_voice_line_pal(key, selection);
                break;
            }
        }
    }
}
