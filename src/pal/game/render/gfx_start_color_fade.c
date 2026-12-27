#include "common.h"
#include "pal_frames.h"
#include "pvars/decoy.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

/* gfx_start_color_fade_pal and gfx_update_color_fade_pal, the PAL copies of gfx_start_color_fade and gfx_update_color_fade:
 * the same C, where the frame counts at +0xC and +0xE are rescaled to 50 Hz. */


/* Starts a color fade on a moby: sets the timer from the fade length, keeping the progress of a fade already running (PAL: 50 Hz frame counts). */
void gfx_start_color_fade_pal(int owner, char *fade)
{
    char *state = fade;
    short old_timer = *(short *)state;
    int total;
    float limit;
    int new_timer;

    if (old_timer != 0 && *(short *)(state + 2) == 0)
        return;
    total = PAL_FRAMES(*(short *)(state + 0xC));
    *(short *)(state + 2) = 0;
    *(short *)state = total;
    if (old_timer != 0) {
        limit = IntToFloat(PAL_FRAMES(*(short *)(state + 0xE)));
        new_timer = FloatToInt((float)(PAL_FRAMES(*(short *)(state + 0xC))) * ((float)old_timer / limit));
        *(short *)state = (short)new_timer;
        if ((short)new_timer <= 0)
            *(short *)state = 1;
    } else {
        int red, green, blue;
        get_moby_color(owner, (char *)&red, (char *)&green, (char *)&blue);
        *(char *)(state + 4) = (unsigned char)red;
        *(char *)(state + 5) = (unsigned char)green;
        *(char *)(state + 6) = (unsigned char)blue;
    }
}

/* Updates a color fade on a moby each frame and sets its color; the fade goes there and back (PAL: 50 Hz frame counts). */
void gfx_update_color_fade_pal(void *owner, DecoyVars *fade)
{
    int red, green, blue;
    float duration, blend;

    if (fade->unk_00 == 0)
        return;

    if (FastDecTimer(fade) != 0) {
        if (fade->unk_02 != 0) {
            set_moby_color(owner, fade->unk_04, fade->unk_05, fade->unk_06);
            return;
        }
        fade->unk_02 = 1;
        fade->unk_00 = PAL_FRAMES(fade->unk_0E);
    }

    if (fade->unk_02 == 0) {
        duration = IntToFloat(PAL_FRAMES(fade->unk_0C));
        blend = (duration - (float)fade->unk_00) / duration;
        red = fade->unk_07 ? FloatToInt((float)fade->unk_04 + (float)(fade->unk_07 - fade->unk_04) * blend) : fade->unk_04;
        green = fade->unk_08 ? FloatToInt((float)fade->unk_05 + (float)(fade->unk_08 - fade->unk_05) * blend) : fade->unk_05;
        blue = fade->unk_09 ? FloatToInt((float)fade->unk_06 + (float)(fade->unk_09 - fade->unk_06) * blend) : fade->unk_06;
    } else {
        duration = IntToFloat(PAL_FRAMES(fade->unk_0E));
        blend = (duration - (float)fade->unk_00) / duration;
        red = fade->unk_07 ? FloatToInt((float)fade->unk_07 + (float)(fade->unk_04 - fade->unk_07) * blend) : fade->unk_04;
        green = fade->unk_08 ? FloatToInt((float)fade->unk_08 + (float)(fade->unk_05 - fade->unk_08) * blend) : fade->unk_05;
        blue = fade->unk_09 ? FloatToInt((float)fade->unk_09 + (float)(fade->unk_06 - fade->unk_09) * blend) : fade->unk_06;
    }

    set_moby_color(owner, red, green, blue);
}
