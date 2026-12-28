#include "common.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/usage_stat.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"
#include "structs/disc_table.h"

extern SubtitleState g_subtitle_state;
extern SubtitleEntry *g_subtitle_entries[] __attribute__((sda));
extern UsageStat g_subtitle_history[];
extern DiscTable g_disc_table;
extern unsigned short g_subtitles_option MACRO_ADDR;
extern int g_current_map_index[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));

extern void subtitle_init_state_kr(void);
extern void text_mark_entry_recent(int);
extern int Help_FindIndex(int);

#define SUBTITLES_OPTION (*(unsigned char *)&g_subtitles_option)
#define SUBTITLE_VOICE_ID (g_subtitle_entries[0][g_subtitle_state.entry].voice_id)
#define HAS_AUDIO(id) (g_disc_table.help_speech[0][id])
#define RECORD_SUBTITLE_TIME() { \
    if (g_subtitle_history[g_subtitle_state.selection].count < 65535) \
        g_subtitle_history[g_subtitle_state.selection].count++; \
    if (g_subtitle_history[g_subtitle_state.selection].last_time < g_frame_counter[0]) \
        g_subtitle_history[g_subtitle_state.selection].last_time = g_frame_counter[0]; \
}
#define RECORD_SUBTITLE_LEVEL() \
    (g_subtitle_history[g_subtitle_state.selection].level_mask = \
        (g_subtitle_history[g_subtitle_state.selection].level_mask | (1 << g_current_map_index[0])) | 0x80000000)

/* Per-frame update of the subtitle box. It steps through waiting, fading in, showing and fading out, and records which lines the player has seen. */
void subtitle_update_state_machine_kr(void)
{
    if (!g_subtitle_state.enabled) {
        if (g_current_map_index[0] >= 0) {
            g_subtitle_state.enabled = 1;
            g_subtitle_state.wait = 120;
        } else {
            if (!g_subtitle_state.wait && (g_pad_state.held & PAD_DIRECTIONS))
                g_subtitle_state.wait = 1;
            if (g_subtitle_state.wait) {
                g_subtitle_state.wait++;
                if (g_subtitle_state.wait >= 120)
                    g_subtitle_state.enabled = 1;
            }
        }
    }
    if ((g_current_game_mode[0] != GAME_MODE_PLAY && g_current_game_mode[0] != GAME_MODE_PUZZLE) || !g_subtitle_state.enabled) {
        g_subtitle_state.pending = -1;
        g_subtitle_state.state = 0;
        g_subtitle_state.timer = 0;
        return;
    }
    g_subtitle_state.timer++;
    if (!SUBTITLES_OPTION) {
        if (SUBTITLE_VOICE_ID == g_music_state.secondary.track - 6000 &&
            (unsigned short)(g_music_state.secondary.state - 6) > 1)
            g_music_state.secondary.state = STREAM_STOP;
    }
    switch (g_subtitle_state.state) {
    case 8:
        if (g_subtitle_state.unk_038)
            return;
        if (g_subtitle_state.entry >= 0) {
            if (!g_subtitle_state.flag3_a) {
                if (!fast_dec_word_timer(&g_subtitle_state.countdown))
                    return;
                subtitle_init_state_kr();
                g_subtitle_state.flag3_a++;
                return;
            }
            if (g_subtitle_history[g_subtitle_state.selection].count < 65535)
                g_subtitle_history[g_subtitle_state.selection].count++;
        }
        if (g_subtitle_history[g_subtitle_state.selection].last_time < g_frame_counter[0])
            g_subtitle_history[g_subtitle_state.selection].last_time = g_frame_counter[0];
        g_subtitle_state.entry = -1;
        g_subtitle_state.state = 0;
        g_subtitle_state.flag3_a = 0;
        RECORD_SUBTITLE_LEVEL();
        break;
    case 0:
        if (g_subtitle_state.pending < 0)
            return;
        g_subtitle_state.entry = Help_FindIndex(g_subtitle_state.pending);
        text_mark_entry_recent(g_subtitle_state.pending);
        g_subtitle_state.pending = -1;
        if (g_subtitle_state.entry >= 0)
            subtitle_init_state_kr();
        break;
    case 1:
    case 2:
        if (SUBTITLES_OPTION) {
            if (SUBTITLE_VOICE_ID != -1 && HAS_AUDIO(SUBTITLE_VOICE_ID) &&
                !(int)g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1) {
                g_music_state.queued_volume = 0;
                g_music_state.queued_secondary_track = g_subtitle_state.selection + 6000;
            }
        }
        if (g_pad_state.pressed & PAD_TRIANGLE) {
            RECORD_SUBTITLE_TIME();
            g_subtitle_state.state = 7;
            g_subtitle_state.timer = 0;
            RECORD_SUBTITLE_LEVEL();
            return;
        }
        if (g_subtitle_state.timer <= 0)
            return;
        if ((g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track >= 6000) ||
            SUBTITLE_VOICE_ID == -1 || !HAS_AUDIO(SUBTITLE_VOICE_ID) ||
            SUBTITLE_VOICE_ID != g_music_state.secondary.track - 6000) {
            g_subtitle_state.state = 3;
            g_subtitle_state.timer = 0;
        }
        break;
    case 3:
        ForceClaimNotice(5, 0, 1);
        if (g_pad_state.pressed & PAD_TRIANGLE) {
            RECORD_SUBTITLE_TIME();
            g_subtitle_state.state = 7;
            g_subtitle_state.timer = 0;
            RECORD_SUBTITLE_LEVEL();
            return;
        }
        if (g_subtitle_state.timer >= 8) {
            g_subtitle_state.timer = 0;
            g_subtitle_state.state = 4;
        }
        break;
    case 4: {
        int subtitles;
        ForceClaimNotice(5, 0, 1);
        if (g_pad_state.pressed & PAD_TRIANGLE) {
            RECORD_SUBTITLE_TIME();
            RECORD_SUBTITLE_LEVEL();
            g_subtitle_state.state = 6;
            g_subtitle_state.timer = 4 - g_subtitle_state.timer;
            return;
        }
        if (g_subtitle_state.timer < 4)
            return;
        subtitles = SUBTITLES_OPTION;
        if (!(SUBTITLE_VOICE_ID != -1 && HAS_AUDIO(SUBTITLE_VOICE_ID) &&
            SUBTITLE_VOICE_ID != g_music_state.secondary.track - 6000 && subtitles)) {
            if (SUBTITLE_VOICE_ID != -1 && HAS_AUDIO(SUBTITLE_VOICE_ID) &&
                (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track < 6000) && subtitles)
                return;
            if (subtitles && SUBTITLE_VOICE_ID == g_music_state.secondary.track - 6000)
                snd_resume_music_stream();
            g_subtitle_state.state = 5;
            g_subtitle_state.timer = 0;
            break;
        }
        g_subtitle_state.timer = 0;
        g_subtitle_state.state = 5;
        break;
    }
    case 5:
        ForceClaimNotice(5, 0, 1);
        if (g_subtitle_state.timer >= g_subtitle_state.duration) {
            /* Retail reloads this option again below, without an intervening store. */
            if (SUBTITLE_VOICE_ID == -1 || !HAS_AUDIO(SUBTITLE_VOICE_ID) ||
                !*(volatile unsigned char *)&g_subtitles_option)
                goto close;
        }
        if (*(volatile unsigned char *)&g_subtitles_option) {
            if (SUBTITLE_VOICE_ID != -1 && HAS_AUDIO(SUBTITLE_VOICE_ID) &&
                SUBTITLE_VOICE_ID != g_music_state.secondary.track - 6000)
                goto close;
        }
        if (!(g_pad_state.pressed & PAD_TRIANGLE))
            return;
    close:
        RECORD_SUBTITLE_TIME();
        g_subtitle_state.state = 6;
        g_subtitle_state.timer = 0;
        RECORD_SUBTITLE_LEVEL();
        break;
    case 6:
        if (g_subtitles_option && g_subtitle_state.timer < 4 && !(g_pad_state.pressed & PAD_TRIANGLE))
            return;
        g_subtitle_state.state = 7;
        g_subtitle_state.timer = 0;
        break;
    case 7:
        ForceClaimNotice(5, 0, 1);
        if (SUBTITLE_VOICE_ID == g_music_state.secondary.track - 6000 &&
            (unsigned short)(g_music_state.secondary.state - 6) > 1)
            g_music_state.secondary.state = STREAM_STOP;
        if (g_subtitle_state.timer < 8)
            return;
        if (g_subtitle_state.unk_038) {
            g_subtitle_state.state = 8;
        } else {
            g_subtitle_state.state = 0;
            g_subtitle_state.entry = -1;
        }
        g_subtitle_state.timer = 0;
        break;
    }
}
