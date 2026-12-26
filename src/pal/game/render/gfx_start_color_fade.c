#include "common.h"
#include "pvars/decoy.h"

/* func_PAL_002AC290 and func_PAL_002AC3C0, the PAL copies of func_002AB800 and func_002AB8C0:
 * the same C, where the frame counts at +0xC and +0xE are rescaled to 50 Hz. */


extern float IntToFloat(int index);
extern int FloatToInt(float value);
extern void get_moby_color(int first, char *a, char *b, char *c);
extern int FastDecTimer(char *a0);
extern void set_moby_color(void *a, int b, int c, int d);

/* Starts a color fade on a moby: sets the timer from the fade length, keeping the progress of a fade already running (PAL: 50 Hz frame counts). */
void gfx_start_color_fade_pal(int first, char *object)
{
    char *state = object;
    short old_timer = *(short *)(state + 0);
    int total;
    float limit;
    int result;

    if (old_timer != 0 && *(short *)(state + 2) == 0)
        return;
    total = ((s32)(*(short *)(state + 0xC)) * 5 + 2) / 6;
    *(short *)(state + 2) = 0;
    *(short *)(state + 0) = total;
    if (old_timer != 0) {
        limit = IntToFloat(((s32)(*(short *)(state + 0xE)) * 5 + 2) / 6);
        result = FloatToInt((float)(((s32)(*(short *)(state + 0xC)) * 5 + 2) / 6) * ((float)old_timer / limit));
        *(short *)(state + 0) = (short)result;
        if ((short)result <= 0)
            *(short *)(state + 0) = 1;
    } else {
        int red, green, blue;
        get_moby_color(first, (char *)&red, (char *)&green, (char *)&blue);
        *(char *)(state + 4) = (unsigned char)red;
        *(char *)(state + 5) = (unsigned char)green;
        *(char *)(state + 6) = (unsigned char)blue;
    }
}

/* Updates a color fade on a moby each frame and sets its color; the fade goes there and back (PAL: 50 Hz frame counts). */
void gfx_update_color_fade_pal(void *owner, DecoyVars *obj)
{
    int r, g, green;
    float limit, f;

    if (obj->unk_00 == 0)
        return;

    if (FastDecTimer((char *)obj) != 0) {
        if (obj->unk_02 != 0) {
            set_moby_color(owner, obj->unk_04, obj->unk_05, obj->unk_06);
            return;
        }
        obj->unk_02 = 1;
        obj->unk_00 = ((s32)(obj->unk_0E) * 5 + 2) / 6;
    }

    if (obj->unk_02 == 0) {
        limit = IntToFloat(((s32)(obj->unk_0C) * 5 + 2) / 6);
        f = (limit - (float)obj->unk_00) / limit;
        r = obj->unk_07 ? FloatToInt((float)obj->unk_04 + (float)(obj->unk_07 - obj->unk_04) * f) : obj->unk_04;
        g = obj->unk_08 ? FloatToInt((float)obj->unk_05 + (float)(obj->unk_08 - obj->unk_05) * f) : obj->unk_05;
        green = obj->unk_09 ? FloatToInt((float)obj->unk_06 + (float)(obj->unk_09 - obj->unk_06) * f) : obj->unk_06;
    } else {
        limit = IntToFloat(((s32)(obj->unk_0E) * 5 + 2) / 6);
        f = (limit - (float)obj->unk_00) / limit;
        r = obj->unk_07 ? FloatToInt((float)obj->unk_07 + (float)(obj->unk_04 - obj->unk_07) * f) : obj->unk_04;
        g = obj->unk_08 ? FloatToInt((float)obj->unk_08 + (float)(obj->unk_05 - obj->unk_08) * f) : obj->unk_05;
        green = obj->unk_09 ? FloatToInt((float)obj->unk_09 + (float)(obj->unk_06 - obj->unk_09) * f) : obj->unk_06;
    }

    set_moby_color(owner, r, g, green);
}
