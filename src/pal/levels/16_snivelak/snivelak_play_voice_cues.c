#include "common.h"
#include "structs/music.h"
#include "structs/hero.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/math.h"

extern s32 g_snivelak_voice_cue_count __attribute__((sda));

extern char g_str_snivelak_voice_debug_a[] __attribute__((nosda));

extern char g_str_snivelak_voice_debug_b[] __attribute__((nosda));

extern void STUB_printf(void *);

/* Plays voice lines and a sound when the hero reaches certain moments of the fight. */
void snivelak_play_voice_cues_pal(Moby *moby)
{
    SnivelakVars *vars;
    Hero *hero;
    MusicStreamState *voice;

    vars = moby->pvars;
    hero = &g_hero;
    if (hero->state.current == HERO_STATE_DYING) {
        if (hero->state_timer == 0) {
            STUB_printf(g_str_snivelak_voice_debug_a);
            snd_play_unplayed_voice_line(moby, 0x1C, 0x20);
            g_snivelak_voice_cue_count++;
        }
    }
    voice = &g_music_state;
    if (voice->secondary.state == 3 && voice->secondary.track < 0x1770) {
        STUB_printf(g_str_snivelak_voice_debug_b);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(&vars->voice_delay);
}
