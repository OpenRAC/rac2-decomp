#include "common.h"
#include "enums/text_id.h"
#include "units.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/render.h"
#include "game/particles.h"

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

typedef struct PrisonLightState {
    float level;         /* 0x0 */
    int done;            /* 0x4 */
    int sound;           /* 0x8 */
} PrisonLightState;

/* searchlight_update_us2, the USA v2.00 copy of searchlight_update: the same C, where both messages
 * are looked up by id (GetLocalizedString) and ui_show_help_short_l00 becomes ui_show_help_short_l00_us2. */

extern void searchlight_draw_glow(char *);

/* Its state block: the beam level, the done flag and the sound slot. */

extern int g_level_frame_count_l14;
extern int g_searchlight_period SDATA(D_L14_001B17C0);
extern float g_searchlight_level_scale SDATA(D_L14_001B17C4);
extern float g_searchlight_level_offset SDATA(D_L14_001B17C8);
extern float g_searchlight_approach_rate SDATA(D_L14_001B17D0);
extern float g_searchlight_decay_rate MACRO_ADDR;

extern void ui_show_help_short_l00_us2(void *, int);

/* Searchlight (USA v2.00): once triggered it plays its sound and pulses the beam level, then
   fades out and removes itself. */
void searchlight_update_us2(PrisonLight *object)
{
    PrisonLightState *state = object->vars;
    float angle, denominator;
    int period, ticks;
    unsigned int counter, previous;
    unsigned short flags;

    switch (object->state) {
    case 0:
        moby_set_state(object, 1, -1);
        state->sound = -1;
        break;
    case 1:
        if (g_hero.vehicle_mode != HERO_AS_CLANK)
            break;
        if (object->update)
            part_spawn_spark_side(object);
        if (moby_get_hit(object, 0x10000, 0) || moby_is_switched_on(object)) {
            ui_show_help_short_l00_us2(GetLocalizedString(TEXT_MORE_TRASH_DETECTED), 240);
            moby_set_state(object, 2, -1);
        }
        if ((void *)g_sound_state.voices[state->sound].moby != object || !g_sound_state.voices[state->sound].state)
            state->sound = PlayMobySound(0, 4, object);
        break;
    case 2:
        ticks = g_level_frame_count_l14;
        period = g_searchlight_period;
        angle = IntToFloat(ticks % period);
        denominator = IntToFloat(period);
        angle *= 2 * PI;
        angle /= denominator;
        angle = FastSin(angle - PI);
        ApproachValue(&state->level, g_searchlight_level_scale * angle + g_searchlight_level_offset, g_searchlight_approach_rate * PER_SEC(1));
        gfx_add_draw_callback_first(searchlight_draw_glow, object);
        counter = object->frames;
        previous = counter++;
        object->frames = counter;
        if (previous >= 181)
            state->done = 1;
        if (state->sound != -1 && (void *)g_sound_state.voices[state->sound].moby == object && g_sound_state.voices[state->sound].state)
            snd_stop_voice(state->sound);
        state->sound = -1;
        if (!g_hero.vehicle_mode) {
            ui_show_help_short_l00_us2(GetLocalizedString(TEXT_CRANE_CAM), 240);
            flags = object->flags;
            object->pending = 0;
            flags |= 0x41;
            flags &= 0xefff;
            object->flags = flags;
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        gfx_add_draw_callback_first(searchlight_draw_glow, object);
        ApproachValue(&state->level, 0.0f, g_searchlight_decay_rate * PER_SEC(1));
        if (state->level == 0.0f)
            DeleteMoby(object);
        break;
    }
}
