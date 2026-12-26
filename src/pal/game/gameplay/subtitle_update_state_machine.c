#include "common.h"
#include "pal_frames.h"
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
/* The settings block save_load_game_data_reset_menu copies. Retail reads its subtitle halfword and byte at +4
 * at an offset from the block (lui and a tied %lo load, never moved into a delay slot). */
extern unsigned char g_is_pal_video[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));

extern void subtitle_init_state(void);
extern void text_mark_entry_recent(int);
extern int Help_FindIndex(int);

#define RECORD_SUBTITLE_TIME() { \
    if (g_subtitle_history[g_subtitle_state.selection].count < 65535) \
        g_subtitle_history[g_subtitle_state.selection].count++; \
    if (PAL_FRAMES(g_frame_counter[0]) > g_subtitle_history[g_subtitle_state.selection].last_time) \
        g_subtitle_history[g_subtitle_state.selection].last_time = PAL_FRAMES(g_frame_counter[0]); \
}
#define RECORD_SUBTITLE_LEVEL() \
    (g_subtitle_history[g_subtitle_state.selection].level_mask = \
        (g_subtitle_history[g_subtitle_state.selection].level_mask | (1u << g_current_map_index[0])) | 0x80000000u)

/* Runs the subtitle state machine each frame: opens, shows and closes subtitle boxes and records how long each was seen. */
void subtitle_update_state_machine_pal(void)
{
    if (!g_subtitle_state.enabled) {
        if (g_current_map_index[0] >= 0) {
            g_subtitle_state.enabled = 1;
            g_subtitle_state.wait = 100;
        } else {
            if (!g_subtitle_state.wait && (g_pad_state.held & PAD_DIRECTIONS))
                g_subtitle_state.wait = 1;
            if (g_subtitle_state.wait) {
                g_subtitle_state.wait++;
                if (g_subtitle_state.wait >= 100)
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
    if (!g_is_pal_video[4]) {
        if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id == g_music_state.secondary.track - 6000 &&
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
                subtitle_init_state();
                g_subtitle_state.flag3_a++;
                return;
            }
            if (g_subtitle_history[g_subtitle_state.selection].count < 65535)
                g_subtitle_history[g_subtitle_state.selection].count++;
        }
        if (PAL_FRAMES(g_frame_counter[0]) > g_subtitle_history[g_subtitle_state.selection].last_time)
            g_subtitle_history[g_subtitle_state.selection].last_time = PAL_FRAMES(g_frame_counter[0]);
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
            subtitle_init_state();
        break;
    case 1:
    case 2:
        if (g_is_pal_video[4]) {
            if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id != -1 && g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] &&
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
            g_subtitle_entries[0][g_subtitle_state.entry].voice_id == -1 || !g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] ||
            g_subtitle_entries[0][g_subtitle_state.entry].voice_id != g_music_state.secondary.track - 6000) {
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
        subtitles = g_is_pal_video[4];
        if (!(g_subtitle_entries[0][g_subtitle_state.entry].voice_id != -1 && g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] &&
            g_subtitle_entries[0][g_subtitle_state.entry].voice_id != g_music_state.secondary.track - 6000 && subtitles)) {
            if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id != -1 && g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] &&
                (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track < 6000) && subtitles)
                return;
            if (subtitles && g_subtitle_entries[0][g_subtitle_state.entry].voice_id == g_music_state.secondary.track - 6000)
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
        if (g_subtitle_state.timer >= PAL_FRAMES(g_subtitle_state.duration)) {
            if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id == -1 || !g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] ||
                !g_is_pal_video[4])
                goto close;
        }
        if (g_is_pal_video[4]) {
            if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id != -1 && g_disc_table.help_speech[0][g_subtitle_entries[0][g_subtitle_state.entry].voice_id] &&
                g_subtitle_entries[0][g_subtitle_state.entry].voice_id != g_music_state.secondary.track - 6000)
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
        if (*(unsigned short *)&g_is_pal_video[4] && g_subtitle_state.timer < 4 && !(g_pad_state.pressed & PAD_TRIANGLE))
            return;
        g_subtitle_state.state = 7;
        g_subtitle_state.timer = 0;
        break;
    case 7:
        ForceClaimNotice(5, 0, 1);
        if (g_subtitle_entries[0][g_subtitle_state.entry].voice_id == g_music_state.secondary.track - 6000 &&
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
