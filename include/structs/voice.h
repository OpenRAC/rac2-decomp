#ifndef STRUCTS_VOICE_H
#define STRUCTS_VOICE_H

/* The sounds that play: 52 voices, the volume groups, the echo and the boxes of the level that make a sound.
 *
 * rac1-decomp's include/structs/voice.h with the changes of RAC2: more voices, more banks of sounds and a fade. */

#include "common.h"
#include "structs/cuboid.h"
#include "structs/vector.h"

struct Moby;

/* A sound of a moby class, of the level or of the game. */
typedef struct VoiceDefinition {
    f32 near; /* 0x00 how near the camera must be for near_volume */
    f32 far; /* 0x04 from here on it has far_volume */
    s32 far_volume; /* 0x08 1024 is the largest */
    s32 near_volume; /* 0x0C */
    s32 pitch_bend_min; /* 0x10 a random value between the two */
    s32 pitch_bend_max; /* 0x14 */
    u8 loops; /* 0x18 */
    u8 sound_flags; /* 0x19 enum SoundFlags */
    s16 number; /* 0x1A in the bank */
    s32 bank; /* 0x1C */
} VoiceDefinition;

/* VoiceDefinition.sound_flags */
enum SoundFlags {
    SOUND_SQUARE_FALLOFF = 1, /* the volume falls with the square of what is left to `far`, else in a line */
    SOUND_THROUGH_WALLS = 2,
    SOUND_SAME_FROM_WATER = 4, /* not softer above the water when the camera is in it */
    SOUND_SAME_PITCH_IN_WATER = 8
};

/* SoundVoice.flags: how a sound is played. */
enum VoiceFlags {
    VOICE_NO_PAN = 0x1, /* comes from the middle, without the Doppler effect */
    VOICE_LOOPS = 0x4, /* only for a definition that loops */
    VOICE_STAYS = 0x8, /* at the place where the moby was */
    VOICE_FULL_VOLUME = 0x10, /* at every distance */
    VOICE_NO_DOPPLER = 0x20,
    VOICE_AT_OFFSET = 0x40 /* at position_offset from the moby, turned with it */
};

/* SoundVoice.state */
enum VoiceState {
    VOICE_FREE = 0,
    VOICE_STARTING = 1, /* the sound driver has not answered */
    VOICE_PLAYING = 2,
    VOICE_STOP = 4,
    VOICE_STOPPING = 6,
    VOICE_NEW = 7, /* update_sound_voices starts it */
    VOICE_OF_STREAM = 8 /* it only holds the place of a line of speech, see MusicStreamChannel.slot */
};

/* SoundVoice.handle while the sound driver has not answered. */
#define VOICE_PENDING 0xFFFFFFFF

#define VOICE_MAX_VOLUME 1024
#define VOICE_COUNT 52
#define OCCLUSION_TESTS 36

/* One sound that plays. */
typedef struct SoundVoice {
    u32 handle; /* 0x00 the number that the sound driver gave it */
    u8 state; /* 0x04 enum VoiceState */
    u8 flags; /* 0x05 enum VoiceFlags */
    u8 pad06[2];
    struct VoiceDefinition *definition; /* 0x08 */
    u16 number; /* 0x0C: of the sound in the bank; only written */
    s16 sound; /* 0x0E as Moby.loop_sound */
    s16 volume; /* 0x10 */
    u16 occlusion_history_position; /* 0x12 */
    s32 pitch_bend;
    struct Moby *moby; /* 0x18 */
    s32 owner_context; /* 0x1C the sound box that plays it (SoundUpdater *), else 0 */
    Vec4 position; /* 0x20 */
    Vec4 position_offset; /* 0x30 */
    f32 angle; /* 0x40 */
    u8 occlusion_history[OCCLUSION_TESTS]; /* 0x44 1: something stood between the sound and the camera */
    u8 pad68[8];
} SoundVoice;

/* What g_sound_state + i * 0x70 points at: the game takes the address of voice i as one that is 0x70 bytes, the size of
   the state before the voices, in front of it. */
typedef struct VoicePoolRow {
    u8 before_voice[0x70];
    SoundVoice voice;
} VoicePoolRow;

/* The row of g_sound_state for voice N. */
#define VOICE_ROW(n) ((VoicePoolRow *)((char *)&g_sound_state + (n) * sizeof(SoundVoice)))

/* SoundVoices.reverb_commands: what sound_update sends next. */
enum ReverbCommand {
    REVERB_NEW_TYPE = 0x1,
    REVERB_NEW_DELAY = 0x2, /* the delay or the feedback */
    REVERB_SET = REVERB_NEW_TYPE | REVERB_NEW_DELAY, /* either of the two: all the stored values go out */
    REVERB_AUTO = 0x4, /* goes to the depth by itself */
    REVERB_OFF = 0x8,
    REVERB_ON = 0x10 /* with the stored values */
};

/* A box in the level that has a sound, an echo or a change of the music. */
typedef struct SoundUpdater {
    s32 type; /* 0x00 the low half is what it is, the high half its row in sound_box_updates */
    void (*update)(struct SoundUpdater *); /* 0x04 */
    void *vars; /* 0x08 each kind has its own */
    f32 reach; /* 0x0C from the middle of the box: how far away one hears it (about: along the diagonal) */
    Cuboid box; /* 0x10 */
} SoundUpdater;

/* SoundUpdater.vars of a box with an echo (snd_update_reverb_box) */
typedef struct ReverbBoxVars {
    u8 type; /* 0x00 */
    u8 delay; /* 0x01 */
    u8 feedback; /* 0x02 */
    u8 is_on; /* 0x03 the hero is in the box */
    s32 depth; /* 0x04 */
} ReverbBoxVars;

/* The volume groups of the sound driver: index of SoundVoices.group_volume. */
enum VolumeGroup {
    VOLUME_SOUNDS = 0,
    VOLUME_MUSIC = 1,
    VOLUME_SPEECH = 2,
    VOLUME_GROUP_3 = 3,
    VOLUME_GROUP_4 = 4,
    VOLUME_GROUP_5 = 5
};

/* SoundVoices.fade_state: all the sounds get softer, to a quarter. */
enum SoundFade { SOUND_FADE_NONE = 0, SOUND_FADE_DOWN = 1, SOUND_FADE_SOFT = 2, SOUND_FADE_UP = 3 };

/* g_sound_state */
typedef struct SoundVoices {
    Vec4 listener_history[4]; /* 0x0000 */
    s32 listener_history_position; /* 0x0040 */
    s32 bank_loads; /* 0x0044 as in rac1 */
    s32 group_volume[6]; /* 0x0048 enum VolumeGroup */
    struct SoundUpdater *reverb_owner; /* 0x0060 the box that set the reverb */
    s32 reverb_depth; /* 0x0064 */
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_commands; /* 0x006B enum ReverbCommand */
    struct Moby *probe_ignore; /* 0x006C this moby does not dampen sounds */
    SoundVoice voices[VOICE_COUNT]; /* 0x0070 */
    s32 updater_count; /* 0x1730 */
    struct SoundUpdater *updaters; /* 0x1734 the boxes of the level */
    s32 occlusion_frame; /* 0x1738 when occlusion_samples was made */
    s32 pad173C;
    Vec4 occlusion_samples[6]; /* 0x1740 places around the camera */
    s32 banks[6]; /* 0x17A0 the handles of the banks of sounds; 0: none, -1: it loads */
    s16 fade_state; /* 0x17B8 enum SoundFade */
    s16 fade_timer; /* 0x17BA frames */
} SoundVoices;

extern SoundVoices g_sound_state;

#endif /* STRUCTS_VOICE_H */
