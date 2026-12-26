#ifndef GAME_AUDIO_H
#define GAME_AUDIO_H

/* Sounds, music and voices. See docs/game/audio.md. */

#include "common.h"

struct Moby;

extern int PlayMobySound(int index, int flags, struct Moby *moby);
extern int UpdateSoundVoices(void);
extern void music_Pause(int);
extern void music_Unpause(void);
extern int snd_CheckLoadInProgress(int mode);
extern void snd_ContinueAllSoundsInGroup(int groups);
extern void snd_PauseAllSoundsInGroup(int groups);
extern int snd_Pump(void);
extern void snd_ResolveBankXREFS(void);
extern void snd_SetPlaybackMode(int mode);
extern void snd_clear_all_voices(void);
extern void snd_hold_command_batches(void);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int snd_play_from_class_bank(int index, int value, void *object, int kind);
extern int snd_play_from_global_bank(int index, int value, void *object);
extern void snd_play_indexed(int index);
extern void snd_play_menu_sound_if_enabled(int sound_id, int sound_param);
extern s16 snd_pump_music_and_disc_read(int wait_until_idle);
extern void snd_release_command_batches(void);
extern int snd_resume_music_stream(void);
extern void snd_set_default_group_volumes(void);
extern int snd_set_slot_field(int index, int value);
extern int snd_set_voice_pitch_bend(int index, int pitch_bend);
extern int snd_start_from_table_entry(int, int, void *, int);
extern int snd_start_in_slot(int index, int flags, int moby);
extern void snd_stop_voice(int voice_index);
extern void snd_update_slot_object(int index, int wanted, int handle);
extern void snd_wait_for_music_idle(void);

#endif /* GAME_AUDIO_H */
