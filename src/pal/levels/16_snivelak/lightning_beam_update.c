#include "common.h"
#include "pvars/snivelak_lightning_beam.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern char *g_moby_instance_table;

extern SoundVoices g_sound_state;
extern int g_beam_active_flag __attribute__((sda));
extern int g_beam_done_flag __attribute__((sda));
extern int g_beam_age_limit __attribute__((sda));
extern int g_beam_blocked_flag __attribute__((sda));
extern int IsPointInCuboid(void *, int);
extern void snd_stop_voice(int);
extern int moby_count_group_not_in_state(int, int);
extern void start_vendor_beam_pulse_pal(void *);
extern int FastDecTimer(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void streak_effect_update(void *);
extern void gfx_draw_electric_beam(void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);

static __inline__ void clear_link(SnivelakLightningBeamVars *state)
{
    int owner = *(int *)state->voice_owner;
    int index;
    VoicePoolRow *record;
    if (owner != 0) {
        index = *(int *)state->sound;
        if (index != -1) {
            record = VOICE_ROW(index);
            if ((int)record->voice.moby == owner && record->voice.state)
                snd_stop_voice(index);
        }
        *(int *)state->sound = -1;
    }
}

/* func_PAL_L16_003AD850, the PAL copy of func_L16_003AA108: the same C, with the 50 Hz scale on the two timers. */
/* Advances the object's timed activation states and maintains its linked effect. */
void lightning_l16_beam_update_pal(Moby *object)
{
    SnivelakLightningBeamVars *state = object->pvars;
    char *target;
    int index;
    VoicePoolRow *record;
    if (object->state != 0) {
        if (object->state == 1) {
            target = g_moby_instance_table + state->linked_moby * 256;
            if (target == 0 || *(unsigned char *)(target + 0x20) == 254 || *(unsigned char *)(target + 0x20) == 253) {
                if (IsPointInCuboid((&g_hero.motion), state->cuboid_index)) {
                    clear_link(state);
                    object->state = 2;
                    goto active;
                }
            }
        } else if (moby_count_group_not_in_state(state->watched_group, -1)) {
            goto active;
        }
        clear_link(state);
        return;
    }
active:
    if (g_beam_active_flag)
        return;
    switch (object->state) {
    case 0:
        start_vendor_beam_pulse_pal(object);
        state->timer = (*(int *)&state->off_frames * 5 + 2) / 6;
        object->state = 1;
        state->unk_624 = 2.5f;
        state->unk_008 = 1;
        state->unk_00A = 1;
        *(int *)state->sound = -1;
        break;
    case 1:
        break;
    case 2:
        if (FastDecTimer(&state->timer)) {
            object->state = 3;
            state->timer = 100;
        }
        break;
    case 3:
        if (*(int *)state->voice_owner == 0 ||
            (index = *(int *)state->sound, record = VOICE_ROW(index),
             (int)record->voice.moby != *(int *)state->voice_owner) ||
            record->voice.state == VOICE_FREE) {
            *(int *)state->sound = snd_play_from_class_bank(0, 4, object, 4347);
            *(char **)state->voice_owner = object;
        }
        if (FastDecTimer(&state->timer)) {
            if (state->starts_on)
                object->state = 2;
            state->timer = 0;
        } else if (state->on_frames == 0) {
            start_vendor_beam_pulse_pal(object);
        }
        break;
    }
    if (state->on_frames) {
        if (g_beam_done_flag == 0)
            streak_effect_update(object);
        if (g_beam_age_limit < state->on_frames && g_beam_blocked_flag == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, object);
    }
}
