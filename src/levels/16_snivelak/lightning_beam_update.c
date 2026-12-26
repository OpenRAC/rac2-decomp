#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakLightningBeamVars {
    /* 0x00 */ u8 pad_00[0x6];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 pad_14[0x610];
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ s32 unk_628;
    /* 0x62C */ s32 unk_62C;
    /* 0x630 */ u8 pad_630[0x30];
    /* 0x660 */ s32 cuboid_index;
    /* 0x664 */ s32 *unk_664;
    /* 0x668 */ s32 *unk_668;
} SnivelakLightningBeamVars;

typedef int HeroQ __attribute__((mode(TI)));

extern char *g_moby_instance_table;

extern char g_sound_state[];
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
    int owner = *((int *)pvars->unk_668);
    int voice;
    char *voice_record;
    if (owner != 0) {
        voice = *((int *)pvars->unk_664);
        if (voice != -1) {
            voice_record = g_sound_state + voice * 112;
            if (*(int *)(voice_record + 136) == owner && *(unsigned char *)(voice_record + 116))
                snd_stop_voice(voice);
        }
        *pvars->unk_664 = -1;
    }
}

/* Advances the object's timed activation states and maintains its linked effect. */
/* Runs the timed states of the lightning beam object and keeps its sound effect linked. */
void lightning_l16_beam_update(Moby *moby)
{
    SnivelakLightningBeamVars *pvars = moby->pvars;
    char *target;
    int voice;
    char *voice_record;
    if (moby->state != 0) {
        if (moby->state == 1) {
            target = g_moby_instance_table + pvars->unk_628 * 256;
            if (target == 0 || *(unsigned char *)(target + 32) == 254 || *(unsigned char *)(target + 32) == 253) {
                if (IsPointInCuboid((&g_hero.motion), pvars->cuboid_index)) {
                    clear_link(pvars);
                    moby->state = 2;
                    goto active;
                }
            }
        } else if (moby_count_group_not_in_state(pvars->unk_62C, -1)) {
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
        pvars->timer = pvars->unk_0C;
        moby->state = 1;
        pvars->unk_624 = 2.5f;
        pvars->unk_08 = 1;
        pvars->unk_0A = 1;
        *pvars->unk_664 = -1;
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
        if (*((int *)pvars->unk_668) == 0 ||
            (voice = *((int *)pvars->unk_664), voice_record = g_sound_state + voice * 112,
             *(int *)(voice_record + 136) != *((int *)pvars->unk_668)) ||
            *(unsigned char *)(voice_record + 116) == 0) {
            *pvars->unk_664 = snd_play_from_class_bank(0, 4, moby, 4347);
            *pvars->unk_668 = moby;
        }
        if (FastDecTimer(&pvars->timer)) {
            if (pvars->unk_06)
                moby->state = 2;
            pvars->timer = 0;
        } else if (pvars->unk_12 == 0) {
            start_vendor_beam_pulse(moby);
        }
        break;
    }
    if (pvars->unk_12) {
        if (g_beam_done_flag == 0)
            streak_effect_update(moby);
        if (g_beam_age_limit < pvars->unk_12 && g_beam_blocked_flag == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, moby);
    }
}
