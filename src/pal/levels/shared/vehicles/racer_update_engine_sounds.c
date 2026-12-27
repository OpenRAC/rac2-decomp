#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
/* racer_update_engine_sounds_pal, the PAL copy of racer_update_engine_sounds: the same C. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hoverbike_racer.h"

/* Updates the bike engine sounds: starts the two engine loops if they are not playing and bends
   their volume and pitch with the bike speed (PAL). */
void racer_update_engine_sounds_pal(Moby *racer, HoverbikeRacerVars *vars)
{
    float elapsed, amount, original;
    if (vars->scrape_sound && fast_dec_word_timer(&vars->scrape_frames)) {
        int handle = vars->scrape_voice;
        if (handle != -1) {
            VoicePoolRow *record = VOICE_ROW(handle);
            if (record->voice.moby == racer && record->voice.state)
                snd_stop_voice(handle);
        }
        vars->scrape_sound = 0;
        vars->scrape_voice = -1;
        vars->scrape_frames = 0;
    }
    elapsed = vars->speed + vars->boost_speed - 0.060000002f;
    if (elapsed < 0.0f) elapsed = 0.0f;
    if (!snd_is_voice_playing_for_owner(racer, vars->sound)) {
        if (racer->state == 3)
            vars->sound = PlayMobySound(20, 5, racer);
        else
            vars->sound = PlayMobySound(0, 5, racer);
    }
    if (!snd_is_voice_playing_for_owner(racer, vars->engine_voice)) {
        if (racer->state == 3)
            vars->engine_voice = PlayMobySound(21, 5, racer);
        else
            vars->engine_voice = PlayMobySound(1, 5, racer);
    }
    if (snd_is_voice_playing_for_owner(racer, vars->sound)) {
        amount = elapsed * 2.4999998f;
        if (amount > 1.0f) amount = 1.0f;
        amount = 1.0f - amount;
        snd_set_slot_field(vars->sound, FloatToInt(IntToFloat(1024) * amount));
        amount = elapsed * 2.4999998f;
        if (amount > 1.0f) amount = 1.0f;
        snd_set_voice_pitch_bend(vars->sound, FloatToInt(amount * 2816.0f));
    }
    if (snd_is_voice_playing_for_owner(racer, vars->engine_voice)) {
        float limit;
        /* Same line on purpose: under -g a line note between the load and the
         * division adds a second nop. */
        amount = elapsed / (limit = PAL_SPEED(0.45f));
        original = amount;
        limit = 0.85f;
        if (amount < limit) {
            amount = amount * 0.9411764f + 0.2f;
        } else {
            amount -= limit;
            amount = (1.0f - amount) * 0.8f + 0.2f;
        }
        snd_set_slot_field(vars->engine_voice, FloatToInt(IntToFloat(1024) * amount));
        amount = (1.0f - original) * -2816.0f;
        snd_set_voice_pitch_bend(vars->engine_voice, FloatToInt(amount));
    }
}
