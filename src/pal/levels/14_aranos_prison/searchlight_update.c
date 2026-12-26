/* searchlight_update_pal, the PAL copy of searchlight_update: the same C, where the two sound names become
   text lookups (GetLocalizedString(0xFE0)/(0xFE1)), 240 becomes 200, 181 becomes 151, the 1/60 step becomes
   0.020000001f, the period is scaled by 5/6 and read before the tick counter, and the callee is PAL's own. */

#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/render.h"

/* The light object: state byte, an update flag, the visibility flags, its state block,
   a frame counter and a word cleared when it shuts down. */
typedef struct PrisonLight {
    u8 pad00[0x20];
    u8 state;            /* 0x20 */
    u8 pad21[0x10];
    u8 update;           /* 0x31 */
    u8 pad32[2];
    u16 flags;           /* 0x34 */
    u8 pad36[0x32];
    struct PrisonLightState *vars; /* 0x68 */
    u8 pad6C[0x2A];
    u16 frames;          /* 0x96 */
    u32 pending;         /* 0x98 */
} PrisonLight;

/* Its state block: the beam level, the done flag and the sound slot. */
typedef struct PrisonLightState {
    float level;         /* 0x0 */
    int done;            /* 0x4 */
    int sound;           /* 0x8 */
} PrisonLightState;

extern int g_frame_tick_counter;
extern int g_searchlight_period SDATA(D_L14_001B17C0);
extern float g_searchlight_level_scale SDATA(D_L14_001B17C4);
extern float g_searchlight_level_offset SDATA(D_L14_001B17C8);
extern float g_searchlight_approach_rate SDATA(D_L14_001B17D0);
extern float g_searchlight_decay_rate MACRO_ADDR;

extern void level_l00_call_module_handler_with_arg_9_pal(char *, int);
extern void part_spawn_spark_side_pal(void *);
extern void searchlight_draw_glow(char *a0);

/* A prison searchlight: waits for the alarm, sweeps while it lasts, then fades out. */
void searchlight_update_pal(PrisonLight *moby)
{
    PrisonLightState *state = moby->vars;
    float angle, denominator;
    int period, ticks;
    unsigned int counter, previous;
    unsigned short flags;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        state->sound = -1;
        break;
    case 1:
        if (g_hero.vehicle_mode != HERO_AS_CLANK)
            break;
        if (moby->update)
            part_spawn_spark_side_pal(moby);
        if (moby_get_hit(moby, 0x10000, 0) || flag_is_third_pending_set(moby)) {
            level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0xFE0), 200);
            moby_set_state(moby, 2, -1);
        }
        if ((void *)g_sound_state.voices[state->sound].moby != moby || !g_sound_state.voices[state->sound].state)
            state->sound = PlayMobySound(0, 4, moby);
        break;
    case 2:
        period = PAL_FRAMES(g_searchlight_period);
        ticks = g_frame_tick_counter;
        angle = IntToFloat(ticks % period);
        denominator = IntToFloat(period);
        angle *= (2 * PI);
        angle /= denominator;
        angle = FastSin(angle - PI);
        ApproachValue(&state->level, g_searchlight_level_scale * angle + g_searchlight_level_offset, g_searchlight_approach_rate * PAL_SPEED(PER_SEC(1)));
        gfx_add_draw_callback_first((void *)searchlight_draw_glow, moby);
        counter = moby->frames;
        previous = counter++;
        moby->frames = counter;
        if (previous >= 151)
            state->done = 1;
        if (state->sound != -1 && (void *)g_sound_state.voices[state->sound].moby == moby && g_sound_state.voices[state->sound].state)
            snd_stop_voice(state->sound);
        state->sound = -1;
        if (!g_hero.vehicle_mode) {
            level_l00_call_module_handler_with_arg_9_pal(GetLocalizedString(0xFE1), 200);
            flags = moby->flags;
            moby->pending = 0;
            flags |= 0x41;
            flags &= 0xefff;
            moby->flags = flags;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        gfx_add_draw_callback_first((void *)searchlight_draw_glow, moby);
        ApproachValue(&state->level, 0.0f, g_searchlight_decay_rate * PAL_SPEED(PER_SEC(1)));
        if (state->level == 0.0f)
            DeleteMoby(moby);
        break;
    }
}
