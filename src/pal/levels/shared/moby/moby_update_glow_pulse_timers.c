#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Moby3Vars {
    /* 0x00 */ u8 pad_00[0x370];
    /* 0x370 */ void *unk_370;
    /* 0x374 */ u8 pad_374[0x12];
    /* 0x386 */ s16 timer;
    /* 0x388 */ f32 phase;
    /* 0x38C */ f32 unk_38C;
} Moby3Vars;

extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);
extern int PulseColor(int, int, float);
extern int FastDecTimer(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);
extern float g_glow_pulse_rate_b __attribute__((sda));
extern float g_glow_pulse_rate_a __attribute__((sda));
extern int g_glow_tween_colors[] __attribute__((sda));
extern int g_glow_pulse_colors[] __attribute__((sda));
extern int g_arena_state_words[] __attribute__((sda));

/* Pulses the object's glow colours, counts down its timers and eases its two joint nodes. */
void moby_update_glow_pulse_timers_pal(Moby *object)
{
    Moby3Vars *state = object->pvars;
    float phase;
    if (object->in_view) {
        state->unk_38C = FastAddRotations(state->unk_38C, g_glow_pulse_rate_b * 0.0003490659f);
        phase = FastSin(state->unk_38C) * 4.0f + 4.0f;
        if (phase > 1.0f)
            phase = 1.0f;
        else if (phase < 0.0f)
            phase = 0.0f;
        object->glow_color = FastTweenColor(g_glow_tween_colors[0], g_glow_tween_colors[1], phase);
        if (state->unk_370) {
            state->phase = FastAddRotations(state->phase, g_glow_pulse_rate_a * 0.0003490659f);
            *(int *)(((char *)state->unk_370) + 0x78) = PulseColor(g_glow_pulse_colors[0], g_glow_pulse_colors[1], state->phase);
        }
    }
    FastDecTimer(&state->timer);
    FastDecTimer((char *)state + 0x374);
    FastDecTimer((char *)state + 0x376);
    FastDecTimer((char *)state + 0x378);
    if (object->state_time < 65535)
        ++object->state_time;
    if (g_arena_state_words[0] != 2 || g_hero.state.current == HERO_STATE_STAND_STILL)
        state->timer = 0;
    moby_update_eased_node(object, (char *)state + 0x210, 1, 0.0432f, 0.43200004f);
    moby_update_eased_node(object, (char *)state + 0x290, 2, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(object, (float *)((char *)state + 0x290), 2.5f, 2, 1);
}
