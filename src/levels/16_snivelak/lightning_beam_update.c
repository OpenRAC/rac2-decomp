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
extern void start_vendor_beam_pulse(void *);
extern int FastDecTimer(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void streak_effect_update(void *);
extern void gfx_draw_electric_beam(void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);

/* Stops the beam's sound if its voice slot still belongs to the recorded owner and is in use,
   then marks the slot index empty. Does nothing when there is no owner. */
static __inline__ void clear_link(SnivelakLightningBeamVars *pvars)
{
    int owner = *((int *)pvars->voice_owner);
    int voice;
    VoicePoolRow *voice_record;
    if (owner != 0) {
        voice = *((int *)pvars->sound);
        if (voice != -1) {
            voice_record = VOICE_ROW(voice);
            if ((int)voice_record->voice.moby == owner && voice_record->voice.state)
                snd_stop_voice(voice);
        }
        *(s32 *)pvars->sound = -1;
    }
}

/* Advances the object's timed activation states and maintains its linked effect. */
/* Runs the timed states of the lightning beam object and keeps its sound effect linked. */
void lightning_l16_beam_update(Moby *moby)
{
    SnivelakLightningBeamVars *pvars = moby->pvars;
    char *target;
    int voice;
    VoicePoolRow *voice_record;
    if (moby->state != 0) {
        if (moby->state == 1) {
            target = g_moby_instance_table + pvars->linked_moby * 256;
            if (target == 0 || *(unsigned char *)(target + 0x20) == 254 || *(unsigned char *)(target + 0x20) == 253) {
                if (IsPointInCuboid((&g_hero.motion), pvars->cuboid_index)) {
                    clear_link(pvars);
                    moby->state = 2;
                    goto active;
                }
            }
        } else if (moby_count_group_not_in_state(pvars->watched_group, -1)) {
            goto active;
        }
        clear_link(pvars);
        return;
    }
active:
    if (g_beam_active_flag)
        return;
    switch (moby->state) {
    case 0:
        start_vendor_beam_pulse(moby);
        pvars->timer = pvars->off_frames;
        moby->state = 1;
        pvars->unk_624 = 2.5f;
        pvars->unk_008 = 1;
        pvars->unk_00A = 1;
        *(s32 *)pvars->sound = -1;
        break;
    case 1:
        break;
    case 2:
        if (FastDecTimer(&pvars->timer)) {
            moby->state = 3;
            pvars->timer = 120;
        }
        break;
    case 3:
        if (*((int *)pvars->voice_owner) == 0 ||
            (voice = *((int *)pvars->sound), voice_record = VOICE_ROW(voice),
             (int)voice_record->voice.moby != *((int *)pvars->voice_owner)) ||
            voice_record->voice.state == VOICE_FREE) {
            *(s32 *)pvars->sound = snd_play_from_class_bank(0, 4, moby, 4347);
            *(s32 *)pvars->voice_owner = moby;
        }
        if (FastDecTimer(&pvars->timer)) {
            if (pvars->starts_on)
                moby->state = 2;
            pvars->timer = 0;
        } else if (pvars->on_frames == 0) {
            start_vendor_beam_pulse(moby);
        }
        break;
    }
    if (pvars->on_frames) {
        if (g_beam_done_flag == 0)
            streak_effect_update(moby);
        if (g_beam_age_limit < pvars->on_frames && g_beam_blocked_flag == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, moby);
    }
}
