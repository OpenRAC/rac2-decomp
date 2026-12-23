#include "names.h"
typedef int HeroQ __attribute__((mode(TI)));
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; HeroQ q[0x260]; } Hero;
extern unsigned char g_hero_state[];
#define H ((Hero *)D_00189E20)

#include "include_asm.h"
#include "names.h"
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
static __inline__ void clear_link(char *pvars)
{
    int owner = **(int **)(pvars + 1640);
    int voice;
    char *voice_record;
    if (owner != 0) {
        voice = **(int **)(pvars + 1636);
        if (voice != -1) {
            voice_record = g_sound_state + voice * 112;
            if (*(int *)(voice_record + 136) == owner && *(unsigned char *)(voice_record + 116))
                snd_stop_voice(voice);
        }
        **(int **)(pvars + 1636) = -1;
    }
}

/* Advances the object's timed activation states and maintains its linked effect. */
/* Runs the timed states of the lightning beam object and keeps its sound effect linked. */
void lightning_l16_beam_update(char *moby)
{
    char *pvars = *(char **)(moby + 104);
    char *target;
    int voice;
    char *voice_record;
    if (*(unsigned char *)(moby + 32) != 0) {
        if (*(unsigned char *)(moby + 32) == 1) {
            target = g_moby_instance_table + *(int *)(pvars + 1576) * 256;
            if (target == 0 || *(unsigned char *)(target + 32) == 254 || *(unsigned char *)(target + 32) == 253) {
                if (IsPointInCuboid((&H->c[128]), *(int *)(pvars + 1632))) {
                    clear_link(pvars);
                    *(unsigned char *)(moby + 32) = 2;
                    goto active;
                }
            }
        } else if (moby_count_group_not_in_state(*(int *)(pvars + 1580), -1)) {
            goto active;
        }
        clear_link(pvars);
        return;
    }
active:
    if (g_beam_active_flag)
        return;
    switch (*(unsigned char *)(moby + 32)) {
    case 0:
        start_vendor_beam_pulse(moby);
        *(unsigned short *)(pvars + 16) = *(unsigned short *)(pvars + 12);
        *(unsigned char *)(moby + 32) = 1;
        *(float *)(pvars + 1572) = 2.5f;
        *(short *)(pvars + 8) = 1;
        *(short *)(pvars + 10) = 1;
        **(int **)(pvars + 1636) = -1;
        break;
    case 1:
        break;
    case 2:
        if (FastDecTimer(pvars + 16)) {
            *(unsigned char *)(moby + 32) = 3;
            *(short *)(pvars + 16) = 120;
        }
        break;
    case 3:
        if (**(int **)(pvars + 1640) == 0 ||
            (voice = **(int **)(pvars + 1636), voice_record = g_sound_state + voice * 112,
             *(int *)(voice_record + 136) != **(int **)(pvars + 1640)) ||
            *(unsigned char *)(voice_record + 116) == 0) {
            **(int **)(pvars + 1636) = snd_play_from_class_bank(0, 4, moby, 4347);
            **(char ***)(pvars + 1640) = moby;
        }
        if (FastDecTimer(pvars + 16)) {
            if (*(short *)(pvars + 6))
                *(unsigned char *)(moby + 32) = 2;
            *(short *)(pvars + 16) = 0;
        } else if (*(short *)(pvars + 18) == 0) {
            start_vendor_beam_pulse(moby);
        }
        break;
    }
    if (*(short *)(pvars + 18)) {
        if (g_beam_done_flag == 0)
            streak_effect_update(moby);
        if (g_beam_age_limit < *(short *)(pvars + 18) && g_beam_blocked_flag == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, moby);
    }
}
