#include "names.h"
/* func_0034F048, RAC1's read_mpeg_pal. In its own unit because it is in the boot and the 27 levels,
 * and func_0034F3D8 and func_0034F7A8 (defined in 0034CEA0.c) are only in the boot's catalogue. */
#include "common.h"
#include "structs/voice.h"
#include "structs/pad.h"

extern char *g_movie_player_state[] __attribute__((sda));
extern int g_loader_state_word[] __attribute__((sda));
extern int g_player_stats[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern PadState g_pad_state;
extern SoundVoices g_sound_state;
extern void FlushCache(s32);
extern int sceGsSyncV(int);
extern void pad_poll_ports_pal(void);
extern void mpeg_dec_set_state_running(char *);
extern s32 readBufBeginPut(u8 *, u8 **);
extern int mpeg_read_disc_sectors(int *, u8 *, int, int);
extern void readBufEndPut(char *, int);
extern void proceedAudio(void);
extern void mpeg_start_decoder_dma(void);
extern s32 readBufBeginGet(u8 *, s32 *);
extern int sceMpegDemuxPssRing(char *, int, int, char *, int);
extern s32 readBufEndGet(u8 *, s32);
extern int voBufIsFull(char *);
extern void mpeg_wait_for_field_start(int);
extern void mpeg_start_audio_playback(u8 *);
extern int videoDecGetState(char *);
extern int mpeg_dec_send_packet(char *);
extern int mpeg_is_decoder_drained(char *);
extern void mpeg_clear_flag(void);
extern void mpeg_stop_audio_playback(u8 *);
extern void snd_SetMasterVolume(int, int);
extern int snd_Pump(void);
extern int mpeg_is_audio_buffer_full(void);
extern int mpeg_vobuf_is_empty(char *);

/* Plays the movie stream: reads data, feeds the decoder, and stops early if the player presses the skip buttons. Returns 1 if skipped. */
int read_mpeg_pal(char *vd, char *rb, int *file) {
    int armed = 0;
    int aborted = 0;
    int started = 0;
    int left = *file;
    int toread;
    int n;
    int got;
    int avail;
    int used;
    u8 *put;
    s32 get;

    FlushCache(0);
    toread = left;
    FlushCache(2);
    sceGsSyncV(0);

    while (left >= 5 && videoDecGetState(vd) != 3) {
        int hit = 0;

        pad_poll_ports_pal();
        if (g_pad_state.held == 0) armed = 1;
        if (armed && (n = g_loader_state_word[0]) != 3) {
            if (n == 2 && g_pad_state.held != 0 &&
                g_pad_state.pressed == 0) {
                hit = 1;
            } else if (((g_player_stats[2] & 0xffff0000) || g_loader_state_word[0] != 0 ||
                        g_current_map_index[0] <= 0) && (g_pad_state.pressed & PAD_START)) {
                hit = 1;
            } else if ((((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & 0x8000000000FULL) == 0x8000000000FULL) {
                hit = 1;
            } else {
                hit = 0;
            }
        }
        if (hit && !aborted) {
            aborted = 1;
            mpeg_dec_set_state_running(g_movie_player_state[0] + 0xD9048);
        }
        n = readBufBeginPut((u8 *)rb, &put);
        if (toread > 0 && n > 0xFFFF) {
            got = mpeg_read_disc_sectors(file, put, 0x10000, 0);
            readBufEndPut(rb, got);
            toread -= got;
        }
        proceedAudio();
        mpeg_start_decoder_dma();
        avail = readBufBeginGet((u8 *)rb, &get);
        if (avail > 0) {
            int size = *(int *)(rb + 0x50008);

            used = sceMpegDemuxPssRing(vd, get, avail, rb, size);
            readBufEndGet((u8 *)rb, used);
            left -= used;
        }
        proceedAudio();
        if (!started && voBufIsFull(g_movie_player_state[0] + 0xD9168) && mpeg_is_audio_buffer_full()) {
            started = 1;
            mpeg_wait_for_field_start(1);
            mpeg_start_audio_playback((u8 *)(g_movie_player_state[0] + 0xD9100));
        }
    }

    snd_SetMasterVolume(5, 0);
    snd_Pump();
    while (!mpeg_dec_send_packet(vd)) {
        proceedAudio();
        mpeg_start_decoder_dma();
    }
    while (!mpeg_is_decoder_drained(vd) && videoDecGetState(vd) != 3 && !mpeg_vobuf_is_empty(g_movie_player_state[0] + 0xD9168)) {
        mpeg_start_decoder_dma();
    }
    mpeg_clear_flag();
    mpeg_stop_audio_playback((u8 *)(g_movie_player_state[0] + 0xD9100));
    snd_SetMasterVolume(5, g_sound_state.group_volume[5]);
    snd_Pump();
    return aborted;
}
