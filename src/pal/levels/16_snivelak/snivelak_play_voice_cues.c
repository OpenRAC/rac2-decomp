#include "common.h"
#include "pvars/snivelak_activation.h"
#include "pvars/snivelak.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern s32 g_snivelak_voice_cue_count __attribute__((sda));

extern char g_hero_l16_moby[] __attribute__((nosda));


extern char g_snivelak_voice_cues[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_a[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_b[] __attribute__((nosda));

extern void STUB_printf(void *);

extern s32 snd_resume_music_stream(void);

extern int fast_dec_word_timer(void *);

extern void snd_play_unplayed_voice_line(void *, s32, s32);


/* Raises the handle's measured flag, rebuilds the motion record from the level's
   pair of measured vectors and submits both halves of the sub-object. */
/* Raises the level's one-shot flag while the counter is low, then hands the sub-object
   its tail record. */
/* Plays voice lines and a sound when the hero reaches certain moments of the fight. */
void snivelak_play_voice_cues_pal(Moby *moby)
{
    SnivelakVars *vars;
    u8 *hero;
    u8 *voice;

    vars = moby->pvars;
    hero = g_hero_l16_moby;
    if (*(s32 *)(hero + 0x2294) == 0x39) {
        if (*(s32 *)(hero + 0x1B8) == 0) {
            STUB_printf(g_str_snivelak_voice_debug_a);
            snd_play_unplayed_voice_line(moby, 0x1C, 0x20);
            g_snivelak_voice_cue_count++;
        }
    }
    voice = g_snivelak_voice_cues;
    if (*(s16 *)(voice + 0x72) == 3 && *(s16 *)(voice + 0x6C) < 0x1770) {
        STUB_printf(g_str_snivelak_voice_debug_b);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(&vars->voice_delay);
}

/* func_L16_00413EC8 is defined in L16_00403900.c (this unit has no $gp access for it). */

/* Two timed transitions of the same handle: the first drops the swung state once the
   measured clock passes the level's threshold, the second raises it below the other. */
/* func_L16_0040DAE0 is defined in L16_00403900.c (this unit has no $gp access for it). */


