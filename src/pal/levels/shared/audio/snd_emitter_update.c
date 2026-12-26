#include "include_asm.h"

#include "common.h"
#include "pvars/snd_emitter.h"
#include "structs/voice.h"
#include "structs/moby.h"
extern void moby_set_state(void *, int, int);
extern SoundVoices g_sound_state;
extern int g_snd_emitter_cooldown __attribute__((sda));
extern void platform_init(void *);
extern void part_spawn_puff_at_moby(void *);
extern void moby_push_nearby_sideways(void *);
extern void moby_update_attached_transforms(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void copy_matrix_rotation(void *, void *);
extern void mat_get_euler_angles(float *, float *);
extern int PlayMobySound(int, int, char *);
extern int snd_is_voice_playing_for_owner(int, int);
extern void snd_stop_voice(int);
extern int fast_dec_word_timer(void *);

/* The level's own sound-emitter update: the kind byte at +0x20 of the object picks the
   work, the shared emitter table at D_00188660 holds the listeners. */
void snd_emitter_update_pal(char *moby)
{
    Moby *moby_ref = moby;
    SndEmitterVars *vars;
    unsigned char matrix_buf[0x40];

    vars = moby_ref->pvars;
    platform_init(moby);

    switch (moby_ref->state) {
    case 2:
        if (vars->is_silent == 0)
            return;
        moby_set_state(moby_ref, 3, -1);
        vars->cooldown = g_snd_emitter_cooldown;
        break;
    case 1:
        moby_push_nearby_sideways(moby_ref);
        if (moby_ref->in_view != 0)
            part_spawn_puff_at_moby(moby_ref);
        if (vars->is_silent != 0)
            return;
        moby_set_state(moby_ref, 4, -1);
        vars->cooldown = g_snd_emitter_cooldown;
        break;
    case 3:
        multiply_matrix3x3(moby_ref->rot_rows, vars->local_rotation, moby_ref->rot_rows);
        if (vars->cooldown == g_snd_emitter_cooldown)
            PlayMobySound(1, 0, moby_ref);
        copy_matrix_rotation(matrix_buf, moby_ref->rot_rows);
        mat_get_euler_angles((float *)matrix_buf, moby_ref->rot);
        moby_update_attached_transforms(moby_ref, (char *)vars + 0x30);
        moby_push_nearby_sideways(moby_ref);
        fast_dec_word_timer(&vars->cooldown);
        if (vars->cooldown == 0)
            moby_set_state(moby_ref, 1, -1);
        if (snd_is_voice_playing_for_owner((int)moby_ref, vars->voice_index) != 0)
            return;
        vars->voice_index = PlayMobySound(0, 4, moby_ref);
        break;
    case 4:
        multiply_matrix3x3(moby_ref->rot_rows, vars->local_rotation, moby_ref->rot_rows);
        copy_matrix_rotation(matrix_buf, moby_ref->rot_rows);
        mat_get_euler_angles((float *)matrix_buf, moby_ref->rot);
        moby_update_attached_transforms(moby_ref, (char *)vars + 0x30);
        moby_push_nearby_sideways(moby_ref);
        fast_dec_word_timer(&vars->cooldown);
        if (vars->cooldown != 0)
            return;
        if (vars->voice_index != -1) {
            VoicePoolRow *voice = VOICE_ROW(vars->voice_index);

            if ((int)voice->voice.moby == (int)moby_ref && voice->voice.state != VOICE_FREE)
                snd_stop_voice(vars->voice_index);
        }
        vars->voice_index = -1;
        moby_set_state(moby_ref, 2, -1);
        break;
    }
}

