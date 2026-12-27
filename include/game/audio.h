#ifndef GAME_AUDIO_H
#define GAME_AUDIO_H

/* Sounds, music and voices. See docs/game/audio.md. */

#include "common.h"

struct Moby;
struct UiSoundScreen;
struct VoiceDefinition;
struct SoundVoice;

extern int AllocateSoundVoice(struct VoiceDefinition *definition, int flags, struct Moby *moby, void *position, int volume);
extern int PlayMobySound(int index, int flags, struct Moby *moby);
extern int UpdateSoundVoices(void);
extern void music_Pause(int);
extern void music_Unpause(void);
extern int snd_CheckLoadInProgress(int mode);
extern void snd_ContinueAllSoundsInGroup(int groups);
extern void snd_ContinueVAGStream(int stream);
extern void snd_PauseAllSoundsInGroup(int groups);
extern void snd_PrepareReturnBuffer(void *buffer, int count);
extern int snd_Pump(void);
extern void snd_ResolveBankXREFS(void);
extern int snd_SendCommandSync(int cmd, int size, void *);
extern void snd_SendIOPCommandNoWait(s32 a, s32 b, void *, s32 c, s32 d);
extern void snd_SetMasterVolume(int group, int volume);
extern void snd_SetPlaybackMode(int mode);
extern void snd_UnloadBank(int bank);
extern void snd_clear_all_voices(void);
extern void snd_hold_command_batches(void);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int snd_play_from_class_bank(int index, int value, void *object, int kind);
extern int snd_play_from_global_bank(int index, int value, void *object);
extern void snd_play_indexed(int index);
extern void snd_play_menu_sound_if_enabled(int sound_id, int sound_param);
extern void snd_play_unplayed_voice_line(struct Moby *moby, int start, int end);
extern s16 snd_pump_music_and_disc_read(int wait_until_idle);
extern void snd_release_command_batches(void);
extern int snd_resume_music_stream(void);
extern void snd_run_callbacks(void);
extern void snd_set_default_group_volumes(void);
extern void snd_set_reverb_ex(int core, int type, int depth, int delay, int feedback);
extern int snd_set_slot_field(int index, int value);
extern int snd_set_voice_pitch_bend(int index, int pitch_bend);
extern int snd_start_from_table_entry(int, int, void *, int);
extern int snd_start_in_slot(int index, int flags, void *moby);
extern void snd_start_mode_sound(int);
extern void snd_start_music_stream_no_loop(int index, int mode, int volume);
extern void snd_stop_voice(int voice_index);
extern void snd_update_slot_object(int index, struct Moby *wanted, int handle);
extern void snd_wait_for_music_idle(void);
extern int sound_screen_update(struct UiSoundScreen *object, int flags);
extern void ResetSoundState(void);
extern void snd_clamp_copy_volumes(void);
extern int snd_fade_looping_by_distance(struct Moby *owner, unsigned char *state, int low, int high, float distance);
extern void snd_load_bank_entry(int index);
extern void snd_load_first_bank(void);
extern void snd_play_stream_by_id(int id, int mode, void *object, int volume);
extern int snd_set_voice_offset(int voiceIndex, char *offsetVector);
extern int snd_test_occlusion(struct SoundVoice *voice, void *ear);
extern void snd_update_music_system(void);
extern void volume_camera_swing(char *arg);

#endif /* GAME_AUDIO_H */
