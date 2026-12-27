#include "common.h"
#include "pal_frames.h"
#include "pvars/snivelak_lightning_beam.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/particles.h"

extern Moby *g_moby_pool_start_l16;

extern int g_beam_active_flag __attribute__((sda));
extern int g_beam_done_flag __attribute__((sda));
extern int g_streak_fade_end_l16 __attribute__((sda));
extern int g_beam_blocked_flag __attribute__((sda));
extern void start_vendor_beam_pulse_pal(void *);
extern void gfx_draw_electric_beam(void *);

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

/* lightning_beam_update_l16_pal, the PAL copy of lightning_beam_update_l16: the same C, with the 50 Hz scale on the two timers. */
/* Advances the object's timed activation states and maintains its linked effect. */
void lightning_beam_update_l16_pal(Moby *object)
{
    SnivelakLightningBeamVars *state = object->pvars;
    Moby *target;
    int index;
    VoicePoolRow *voice_record;
    if (object->state != 0) {
        if (object->state == 1) {
            target = &g_moby_pool_start_l16[state->linked_moby];
            if (target == 0 || target->state == MOBY_FREE || target->state == MOBY_DELETED) {
                if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index)) {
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
        state->timer = PAL_FRAMES(*(int *)&state->off_frames);
        object->state = 1;
        state->radius = 2.5f;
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
            (index = *(int *)state->sound, voice_record = VOICE_ROW(index),
             (int)voice_record->voice.moby != *(int *)state->voice_owner) ||
            voice_record->voice.state == VOICE_FREE) {
            *(int *)state->sound = snd_play_from_class_bank(0, 4, object, 4347);
            *(char **)state->voice_owner = object;
        }
        if (FastDecTimer(&state->timer)) {
            if (state->starts_on)
                object->state = 2;
            state->timer = 0;
        } else if (state->fade_frames == 0) {
            start_vendor_beam_pulse_pal(object);
        }
        break;
    }
    if (state->fade_frames) {
        if (g_beam_done_flag == 0)
            streak_effect_update(object);
        if (g_streak_fade_end_l16 < state->fade_frames && g_beam_blocked_flag == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, object);
    }
}
