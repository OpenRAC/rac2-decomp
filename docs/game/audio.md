# Audio: sounds, music, speech

Everything goes through 989snd, the sound library of 989 Studios (`src/core/sound/`), whose driver runs on the second
processor. The game asks for something and the driver answers later, by calling a function (a callback). The commands
have names in [`enum SndIopCommand`](../../include/enums/snd_command.h). The code of the game is in `src/game/audio/`,
and as everywhere a level has its own copy.

The shapes are in [`structs/voice.h`](../../include/structs/voice.h) and
[`structs/music.h`](../../include/structs/music.h). The page follows rac1-decomp's `docs/game/audio.md`; the last
section has what changed. (assumed) marks what the code does not prove.

## Sounds

A sound is a `VoiceDefinition`: a number in a bank, two distances with a volume for each, a range for the pitch, and
whether it loops. [AllocateSoundVoice](../../src/game/audio/allocate_sound_voice.c) takes a free voice of
`g_sound_state.voices` and gives back its index, or -1. It gives -1 when

- no voice is free;
- the sound would be too soft to hear (below 32 of 1024);
- `VOICE_LOOPS` is asked for a sound that does not loop, or a looping one is asked for without it.

The voice is only marked `VOICE_NEW`. Nothing is sent before the next
[update](../../src/game/audio/update_sound_voices.c). Its further states are in `enum VoiceState`: `VOICE_STARTING`
when the command went out, and `VOICE_PLAYING` when the driver answered. `VOICE_STOP` and `VOICE_STOPPING` lead to the
end. `VoiceFlags` says how to play it: from the middle, at full volume everywhere, left where the moby was, at an offset
from the moby, without the Doppler effect.

**Whose sound is it?** A moby keeps the index of its voice in its private data. The voice may belong to another moby by
the next frame, so nearly every object asks first. This is what the many lines like these are:

```c
VoicePoolRow *sound = VOICE_ROW(vars->sound);
if (sound->voice.moby != moby || sound->voice.state == VOICE_FREE)
    vars->sound = -1;
```

### Each frame

1. The echo and the volume of each group are sent. In a cutscene the music is silent and the other sounds go to half.
   Under water the music goes to 3/5.
2. It works out how fast the camera moves, from its last four places.
3. For each voice: stops it if it loops and its moby is gone or it is too soft. Otherwise it finds the volume for the
   distance and the speed towards the camera. With the camera under water, a sound from above it has half the volume,
   and all have a lower pitch (by 1524), unless the definition says otherwise.
4. Walls: a voice keeps the results of its last 36 tests. A test is a line from a point near the camera towards the
   sound. Up to 18 blocked tests change nothing, above that it gets softer, and with 36 it is silent. A new sound is
   tested against six points at once, each counted six times. After that a looping voice is tested every second frame
   and the others every fourth.
5. Sends start, change or stop to the driver, then looks after the music, and lets the commands go.

## Volumes and banks

The player sets two volumes, music and sound. The groups take a part of them
([code](../../src/game/audio/snd_set_default_group_volumes.c)):

| Group | Volume |
|---|---|
| 0, the sounds | 70% of the sound volume |
| 1, the music | the music volume |
| 2, the speech | the sound volume |
| 3 | 60% of the sound volume |
| 4 | always 614 of 1024 |
| 5 | 78% of the sound volume |

`g_sound_state.banks` has the handles of up to six banks of sounds. The first is the game's own; the others come with
the level. `VoiceDefinition.bank` says which one a sound is in.

**Sound boxes.** A level can also have boxes that do something by themselves (`SoundUpdater`): a sound, an echo or a
change of the music. `g_sound_state.updaters` has them.

## Music

A track has two streams on the disc: a start, and a main part that repeats. Three channels are in `g_music_state`:

| Channel | Field | Plays |
|---|---|---|
| music | `primary` | the start of a track, then its main part |
| speech | `secondary` | one line of speech |
| bridge | `transition` | the piece between two tracks |

`requested_track` and `requested_transition_track` ask for another track and the bridge to it, -1 as the bridge means
none. [snd_update_music_system](../../src/game/audio/snd_update_music_system.c) then does the change, one step after
the other:

| `crossfade_state` | What happens |
|---|---|
| `CROSSFADE_BRIDGE_STARTS` | the bridge starts to play; the driver's answer says how long it is |
| `CROSSFADE_FADE_OUT` | the old track fades out |
| `CROSSFADE_FADE_ALONE` | the same without a bridge, in 15 frames |
| `CROSSFADE_LOAD` | the old track is stopped, the new one loads |
| `CROSSFADE_WAIT` | the new one is ready, and starts near the end of the bridge |
| `CROSSFADE_END` | until the bridge is over |

After a change no other one starts for 5 seconds, or 7 with a bridge (`retry_timer`).

## Speech

`queued_secondary_track` asks for a line of speech. When the channel is free,
[snd_play_stream_by_id](../../src/game/audio/snd_play_stream_by_id.c) loads it by number. The range says which table on
the disc it is in:

| Number | Table |
|---|---|
| 0 and up | a left and a right stream for each language |
| 1000 and up | one stream, by language |
| 2000 and up | one stream, by language |
| 3000 and up | one stream, the same for all languages |
| 4000 and up | a left and a right stream for each language |
| 5000 and up | one stream, the same for all languages |
| 6000 and up | one stream, by language |

That two streams are left and right is (assumed). Lines of the levels are in the range of 2000: that is why the levels
have `(line & 0x3FFF) + 0x7D0`.

A line can belong to a moby (`MusicStreamChannel.object`). It then also takes a voice, in the state `VOICE_OF_STREAM`,
only to get the place, the distance and the walls right.

## What changed since the first game

| | First game | This game |
|---|---|---|
| Voices | 30 | 52 |
| Banks of sounds | a few single handles | six in a row |
| Change of music without a bridge | at once | the old track fades out in 15 frames |
| Speech | from nowhere | from a place in the level, if it belongs to a moby |
| All sounds softer for a time | no | `fade_state`: to a quarter in half a second, and back |

The code of one channel, [snd_update_music_channel](../../src/game/audio/snd_update_music_channel.c), and nearly all of
989snd is the same in both games, line by line.
