#include "common.h"
#include "globals/sound_options.h"
#include "structs/pad.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/text.h"


/* Four option bytes precede the audio toggle and two volume words.
 * Offset accesses preserve the absolute loads and stores of these settings. */
extern SoundOptions g_subtitles_option __attribute__((sda));
extern float g_sound_screen_offset_a __attribute__((sda));
extern float g_sound_screen_offset_c __attribute__((sda));
extern float g_sound_screen_offset_b, g_sound_screen_offset_d;

/* Handles input for the audio options menu: moves the cursor, changes the two volume levels, and flips the sound mode. */
int sound_screen_update(UiSoundScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *vec;

    prompt_bar_update(p);
    vec = object->position;
    prompt_bar_set_position(p, vec[0], vec[1]);
    vec = object->position;
    widget_set_position(&object->first_bar, vec[0] + g_sound_screen_offset_a,
                 vec[1] + g_sound_screen_offset_b, 0.0f, 0.0f);
    vec = object->position;
    widget_set_position(&object->second_bar, vec[0] + g_sound_screen_offset_c,
                 vec[1] + g_sound_screen_offset_d, 0.0f, 0.0f);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        object->selected = (object->selected + 2) % 3;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        object->selected = (object->selected + 1) % 3;
    } else if (g_pad_state.held_unmasked & PAD_LEFT) {
        switch (object->selected) {
        case 0: {
            int value = g_subtitles_option.effects_volume - 3;
            g_subtitles_option.effects_volume = value < 0 ? 0 : value;
            break;
        }
        case 1: {
            int value = g_subtitles_option.music_volume - 3;
            g_subtitles_option.music_volume = value < 0 ? 0 : value;
            break;
        }
        }
    } else if (g_pad_state.held_unmasked & PAD_RIGHT) {
        switch (object->selected) {
        case 0: {
            int value = g_subtitles_option.effects_volume + 3;
            g_subtitles_option.effects_volume = value > 1024 ? 1024 : value;
            break;
        }
        case 1: {
            int value = g_subtitles_option.music_volume + 3;
            g_subtitles_option.music_volume = value > 1024 ? 1024 : value;
            break;
        }
        }
    } else if (flags & 0x40) {
        if (object->selected == 2) {
            int value;
            snd_play_from_global_bank(4, 0, 0);
            value = g_subtitles_option.is_mono == 0;
            g_subtitles_option.is_mono = value;
            snd_SetPlaybackMode(!value);
        } else {
            snd_play_from_global_bank(5, 0, 0);
        }
    }
    bar_set_value(&object->second_bar, g_subtitles_option.music_volume);
    bar_set_value(&object->first_bar, g_subtitles_option.effects_volume);
    snd_set_default_group_volumes();
    return (flags >> 6) & 1;
}
